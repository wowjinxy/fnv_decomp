"""Exercise the PC pixel texture factory, including null names and failed preload."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_face_texture import FACE, START


def run():
    face = source(FACE)
    assert 'bool DAT_011a9594 = true;' in source(START)
    for part in ('Base', 'Detail'):
        assert (f'm_sp{part}Texture = NiSourceTexture::Create(p{part.lower()}pixeldata, '
                f'static_cast<const char*>(NiFixedString("Default{part}ModFaceGenTexture")), ::DAT_011a9598);') in face
    code = source('tools/x64/fnv_native_nisourcetexture.inl')
    check('face_texture', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <memory>
#include <utility>
static int live, temporaries, paths, attempts, discards;
static bool DAT_011a9594, DAT_011f4448, succeed, gpu, changeFlag;
struct NiFile {};
struct NiPixelData { int refs{1}; };
struct NiFixedString {
    const char* text;
    explicit NiFixedString(const char* name) : text(name) { assert(text); ++temporaries; }
    ~NiFixedString() { --temporaries; }
};
struct NiSourceTexture {
    struct TextureFormatPreferences { int pixel, alpha, mip; } m_kFormatPrefs{};
    NiPixelData* data{};
    NiFile* m_pFile{};
    void* m_pkRendererData{};
    bool m_bStatic{true};
    const char* path{};
    NiSourceTexture() { ++live; }
    ~NiSourceTexture() { SetAppPixelData(nullptr); --live; }
    void SetAppPixelData(NiPixelData* p) {
        if (data) --data->refs;
        if (p) ++p->refs;
        data=p;
    }
    void DestroyAppPixelData() { ++discards; SetAppPixelData(nullptr); }
    bool CreateRendererData();
    static NiSourceTexture* Create(NiPixelData*, const char*, const TextureFormatPreferences&);
};
static void SetTexturePath(NiSourceTexture& t, const NiFixedString& s) {
    assert(temporaries==1 && t.data && t.data->refs==2);
    assert(t.m_kFormatPrefs.pixel==6 && t.m_kFormatPrefs.alpha==3 && t.m_kFormatPrefs.mip==2);
    t.path=s.text;
    ++paths;
    if (changeFlag) DAT_011a9594 = !DAT_011a9594;
}
namespace FnvStartup {
bool UploadSourceTextureOnCurrentRenderer(NiSourceTexture& t) {
    assert(!temporaries && t.data->refs==2);
    ++attempts;
    if (gpu) t.m_pkRendererData=&t;
    return succeed;
}
}
''', method(code, 'bool NiSourceTexture::CreateRendererData()'),
        method(code, 'NiSourceTexture* NiSourceTexture::Create(NiPixelData* pixels, const char* name,'),
        r'''
int main() {
    NiPixelData pixels;
    const char* names[]={nullptr, "", "DefaultBaseModFaceGenTexture", "DefaultDetailModFaceGenTexture"};
    for (auto name : names) for (int flags=0;flags<32;++flags) {
        DAT_011a9594=flags&1; changeFlag=flags&2;
        succeed=flags&4; gpu=flags&8; DAT_011f4448=flags&16;
        const bool preload=DAT_011a9594 != (name && changeFlag);
        attempts=paths=discards=0;
        auto t=NiSourceTexture::Create(&pixels,name,{6,3,2});
        assert(attempts==preload && paths==(name!=nullptr));
        assert((t!=nullptr)==(!preload || succeed));
        const bool discarded=preload && succeed && gpu && DAT_011f4448;
        assert(discards==discarded && pixels.refs==1+(t && !discarded));
        if (t) {
            assert(t->path==name && t->data==(discarded ? nullptr : &pixels));
            delete t;
        }
        assert(!live && !temporaries && pixels.refs==1);
    }
}
''']))


if __name__ == '__main__':
    run()
