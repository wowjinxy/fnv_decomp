"""Win32 menu texture ownership, map streaming and transform cache tests."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_texture_maps import MAIN


def section(text, start, end):
    i = text.index(start)
    return text[i:text.index(end, i + len(start))]


def run():
    maps = source(MAIN + 'nitexturingproperty.cpp')
    setters = source(MAIN + 'nitexturingproperty_h_unit.cpp')
    startup = source('src/fallout/misc/main.cpp')
    constructor = source('src/fallout_shared/tesscriptfunctions_o2_variant.cpp')
    texture = source('include/NiTexturingProperty.h')
    point = source(MAIN + 'nipoint2.cpp')
    transform = source(MAIN + 'nitexturetransform.cpp')
    controller = source('src/gamebryo2.2/corelibs/nianimation/nitexturetransformcontroller.cpp')
    staging = source('src/staging/blk_00a80000_o2.cpp')
    shader = source('src/bsshader/bsshadernolighting.cpp')
    constants = source('src/gamebryo2.2/corelibs/niconsolerenderer/nid3dshaderconstantmap.cpp')
    # The strict objects check the real vtables. Here instrument the owners
    # and stream callbacks so that ordering and the exact bytes are observable.
    code = [r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include "fnv_win32_map_transform.h"
#include "NiTMallocInterface.h"
#include "NiTPrimitiveArray.h"
struct NiRTTI {} NiTexturingProperty_ms_RTTI;
class NiFixedString;
class NiPixelData;
struct TextureFormatPreferences;
template<class T> class NiPointer;
struct NiProperty {
    enum Type {TEXTURING = 5};
    virtual ~NiProperty() = default;
    virtual const NiRTTI* GetRTTI() const = 0;
    virtual Type GetType() const = 0;
    char rest[20];
};
struct NiTexture {
    int refs=0;
    int operations=0;
    NiTexture** slot=nullptr;
    void IncRefCount() {assert(!slot || *slot==this); ++refs; ++operations;}
    void DecRefCount() {assert(!slot || *slot==this); assert(refs>0); --refs; ++operations;}
};
static std::vector<void*> owners, arrays;
void* allocate(std::vector<void*>& set, size_t n) {
    auto* p = malloc(n);
    assert(p);
    memset(p, 0xcd, n);
    set.push_back(p);
    return p;
}
void release(std::vector<void*>& set, void* p) {
    if (!p) return;
    auto it=std::find(set.begin(),set.end(),p);
    assert(it!=set.end());
    set.erase(it);
    free(p);
}
struct MemoryManager {
    void* Allocate(size_t size) { return allocate(owners,size); }
    void Deallocate(void* p) { release(owners,p); }
} g_memoryManager;
void* _NiMalloc(unsigned size) { return allocate(arrays,size); }
void _NiFree(void* storage) { release(arrays,storage); }
struct NiBinaryStream {
    unsigned char data[128]={};
    unsigned used=0, cursor=0;
    unsigned BinaryWrite(const void* p,unsigned n,unsigned* width,unsigned count) {
        assert(*width==n && count==1 && used+n<=sizeof(data));
        memcpy(data+used,p,n); used+=n; return n;
    }
    unsigned Read(void* p, unsigned n) {
        assert(cursor+n<=used); memcpy(p,data+cursor,n); cursor+=n; return n;
    }
    void ReadFloat(float& f) { Read(&f,4); }
    void Write(float* f) { unsigned n=4; BinaryWrite(f,4,&n,1); }
};
struct NiStream {
    NiBinaryStream bytes;
    NiBinaryStream *m_pkOstr=&bytes, *m_pkIstr=&bytes;
    unsigned links=0,reads=0;
    NiTexture* expected=nullptr;
    void SaveLinkID(NiTexture* p) { assert(!bytes.used && expected==p); ++links; }
    void ReadLinkID() { assert(!bytes.cursor); ++reads; }
    unsigned GetFileVersion() { return 0x14020007; }
    NiBinaryStream* GetBinaryStream() { return m_pkIstr; }
};
NiBinaryStream* TexturingOutputStream(NiStream& stream) { return stream.m_pkOstr; }
float DAT_011f52e0[512], DAT_011f4ae0[512];
NiPoint2 DAT_011f4980;
''',
        section(texture, 'class NiTexturingProperty :', '// ParallaxMap'),
        'void NiTexturingProperty::LoadBinary(NiStream&) { assert(false); }',
        'bool NiTexturingProperty::RegisterStreamables(NiStream&) { assert(false); return false; }',
        section(constructor, '// Keep the array construction', '// the out-of-line NiTArray'),
        section(maps, 'template <class T, class TAlloc> inline void* NiTArray', '#include "fnv_win32_map_transform.h"'),
        section(maps, 'inline NiTexturingProperty::Map::TexturePtr::TexturePtr', 'inline void NiTexturingProperty::SetMultiTexture'),
        method(maps, 'template <class T> inline void ReadBinaryValue'),
        section(maps, 'inline unsigned int NiBinaryWrite(', 'struct NiPropertySaveStub'),
        '#include "fnv_win32_texture_maps.inl"',
        method(constructor, 'NiTexturingProperty::NiTexturingProperty()'),
        method(setters, 'void NiTexturingProperty::SetBaseMapFilterMode('),
        method(setters, 'void NiTexturingProperty::SetBaseMapClampMode('),
        section(maps, 'NiTexturingProperty::BumpMap::BumpMap()', 'struct TexturingStreamableBase'),
        section(maps, 'NiTexturingProperty::ParallaxMap::ParallaxMap()', '// Reads texture maps and shader maps'),
        method(maps, 'void NiTexturingProperty::Map::LoadBinary('),
        method(maps, 'void NiTexturingProperty::BumpMap::LoadBinary('),
        method(point, 'void NiPoint2::LoadBinary(NiStream&'),
        method(point, 'void NiPoint2::SaveBinary(NiStream*'),
        method(transform, 'template <class T> inline unsigned int WriteBinaryValue'),
        transform[transform.index('void* TextureMapTransform::operator new'):],
        section(staging, 'static constexpr float g_fRadiansPerRevolution', 'extern int DAT_0109f23c;'),
        method(controller, 'TextureMapTransform::TextureMapTransform('),
        method(controller, 'void TextureMapTransform::SetValue('),
        method(controller, 'void TextureMapTransform::UpdateFromPair('),
        method(controller, 'void TextureMapTransform::NiTextureTransform_SetScale('),
        method(constants, 'char* __fastcall NiTextureTransform_GetMatrix('),
        section(shader, 'extern float DAT_01201fe0;', 'using Mat3x3_00bc8e00').replace('extern float ', 'float '),
        'using Mat3x3_00bc8e00 = TextureMapTransform::Matrix;',
        method(shader, 'void __stdcall UpdateGlobalMatrix('),
        'namespace FnvStartup { NiTexture* bg; NiTexture* GetMenuBGTexture() { return bg; } }',
        'NiTexturingProperty* menu() {',
        section(startup, '        auto* h = new ::NiTexturingProperty;', '        g_011dec94.m_pObject->NiAVObject::NiAVObject_AttachProperty(h);'),
        'return h; }', TEST]
    check('texture_maps', '\n'.join(code), headers=('include/NiPoint2.h', 'include/NiTArray.h',
                                                  'include/NiTPrimitiveArray.h', 'include/NiTMallocInterface.h'))


TEST = r'''
using P=NiTexturingProperty;
using Map=P::Map;

void ownership() {
    NiTexture a,b;
    P* p=menu();
    NiProperty* base=p;
    assert(base->GetType()==NiProperty::TEXTURING && base->GetRTTI()==&NiTexturingProperty_ms_RTTI);
    auto& maps=p->m_kMaps;
    assert(p->m_uFlags==4 && !p->m_pkShaderMaps && maps.m_usGrowBy==1);
    assert(maps.m_usSize==9 && maps.m_usMaxSize==9 && maps.m_usESize==1);
    auto* m=maps.GetAt(0);
    assert(m && !m->m_uFlags && !m->m_spTexture.m_pObject && !m->m_pkTextureTransform);
    for(int i=1;i<9;++i)assert(!maps.GetAt(i));
    a.slot=b.slot=&m->m_spTexture.m_pObject;
    p->SetBaseTexture(&a); p->SetBaseTexture(&a);
    assert(a.refs==1 && a.operations==1 && m==maps.GetAt(0));
    p->SetBaseTexture(&b);
    assert(!a.refs && a.operations==2 && b.refs==1 && b.operations==1);
    p->SetBaseTexture(nullptr);
    assert(!b.refs && b.operations==2 && m==maps.GetAt(0));
    p->SetBaseTexture(&a);
    m->m_uFlags=0xffff;
    p->SetBaseMapFilterMode(P::FILTER_NEAREST);
    assert(m->m_uFlags==0xf0ff);
    p->SetBaseMapClampMode(P::CLAMP_S_CLAMP_T);
    assert(m->m_uFlags==0xc0ff);
    p->m_uFlags=0xfffb;
    p->SetApplyMode(P::APPLY_MODULATE);
    assert(p->m_uFlags==0xfff5);
    b.slot=nullptr;
    maps.SetAt(8,new Map);
    maps.GetAt(8)->SetTexture(&b);
    assert(maps.m_usESize==2);
    p->m_pkShaderMaps=new NiTPrimitiveArray<P::ShaderMap*>(3,1);
    auto& extra=*p->m_pkShaderMaps;
    extra.SetAt(0,nullptr); extra.SetAt(1,nullptr); extra.SetAt(2,new P::ShaderMap(12));
    extra.GetAt(2)->SetTexture(&b);
    assert(b.refs==2);
    delete base;
    assert(!a.refs && !b.refs && a.operations==4 && b.operations==6);
    assert(owners.empty() && arrays.empty());
    FnvStartup::bg=&b;
    delete menu();
    assert(!b.refs && b.operations==8);
    P x,y;
    x.SetBaseMapClampMode(P::CLAMP_S_CLAMP_T);
    y.SetBaseMapFilterMode(P::FILTER_NEAREST);
    assert(x.m_kMaps.GetAt(0)->m_uFlags==0x100 && y.m_kMaps.GetAt(0)->m_uFlags==0x3000);
}

void streams() {
    P::BumpMap bump;
    P::ParallaxMap parallax;
    P::ShaderMap shader(0xf1234567u);
    Map plain;
    Map* maps[]={&plain,&bump,&parallax,&shader};
    const float values[]={1,-2,3,-4,5,-6};
    bump.m_fLumaScale=1; bump.m_fLumaOffset=-2;
    bump.m_fBumpMat00=3; bump.m_fBumpMat01=-4;
    bump.m_fBumpMat10=5; bump.m_fBumpMat11=-6;
    parallax.m_fOffset=-.75f;
    const unsigned sizes[]={0,24,4,4};
    const void* payload[]={nullptr,values,&parallax.m_fOffset,&shader.m_uiID};
    for(unsigned i=0;i<4;++i){
        auto* m=maps[i];assert(m->GetClassID()==i && m->m_uFlags==0x3100);
        m->m_uFlags=0x23ab;
        NiStream s;
        m->SaveBinary(s);
        assert(s.links==1 && s.bytes.used==3+sizes[i] && !memcmp(s.bytes.data,"\xab\x23\0",3));
        if(i)assert(!memcmp(s.bytes.data+3,payload[i],sizes[i]));
        P::BumpMap b; P::ShaderMap sh; P::ParallaxMap pa; Map pl;
        Map* targets[]={&pl,&b,&pa,&sh};
        targets[i]->LoadBinary(s);
        assert(s.reads==1 && s.bytes.cursor==s.bytes.used && targets[i]->m_uFlags==0x23ab);
        NiStream round;
        targets[i]->SaveBinary(round);
        assert(round.bytes.used==s.bytes.used && !memcmp(round.bytes.data,s.bytes.data,s.bytes.used));
    }
    NiTexture tex;
    plain.SetTexture(&tex);
    auto* tr=plain.m_pkTextureTransform=new TextureMapTransform;
    assert(tr->dirty && tr->method==2 && tr->center.x==.5f && tr->scale.y==1);
    tr->translate.x=2;tr->translate.y=3;tr->rotate=6;tr->scale.x=4;tr->scale.y=5;
    tr->center.x=7;tr->center.y=8;
    NiStream io;
    io.expected=&tex;
    plain.SaveBinary(io);
    float fields[]={2,3,4,5,6};
    float last[]={7,8};
    assert(io.bytes.used==35 && io.bytes.data[2]==1);
    assert(!memcmp(io.bytes.data+3,fields,20) && !memcmp(io.bytes.data+23,"\2\0\0\0",4));
    assert(!memcmp(io.bytes.data+27,last,8));
    Map loaded;
    loaded.LoadBinary(io);
    assert(io.bytes.cursor==35 && io.reads==1 && loaded.m_pkTextureTransform->dirty);
    assert(loaded.m_pkTextureTransform->rotate==6 && loaded.m_pkTextureTransform->center.y==8);
    plain.SetTexture(nullptr);
    assert(!tex.refs);
}

void matrices() {
    DAT_011f4ae0[0]=1;
    DAT_011f52e0[128]=1;
    DAT_011f52e0[129]=.75f; // distinguish truncation of -383.75 from floor
    DAT_011f52e0[384]=-1;
    // The PC truncates the scaled angle, then masks the signed index.
    // Use an interior point: the nominal quarter turn can scale to
    // 127.99999999999999 at double precision, depending on FPU mode.
    const float angle = 128.25f * (g_fRadiansPerRevolution / 512);
    for (int turn : {0, 1, -1}) {
        float sinValue, cosValue;
        TexXformSinCos(angle + turn * g_fRadiansPerRevolution, sinValue, cosValue);
        assert(sinValue == (turn < 0 ? .75f : 1) && cosValue == 0);
    }
    NiPoint2 t,s,c;
    t.x=3;t.y=4;s.x=2;s.y=5;c.x=1;c.y=2;
    const float expected[][9]={{0,-5,-1,2,0,4,0,0,1},
                               {0,2,5,-5,0,22,0,0,1},
                               {0,-5,-4,-2,0,0,0,0,1}};
    for(int i=0;i<3;++i) {
        TextureMapTransform tr(t,angle,s,c,i);
        assert(!tr.dirty);
        for(int j=0;j<9;++j)assert(tr.matrix.m[j/3][j%3]==expected[i][j]);
        tr.UpdateFromPair(t); tr.SetValue(tr.rotate); tr.NiTextureTransform_SetScale(s);
        assert(!tr.dirty);
        tr.matrix.m[0][0]=90;
        auto* data=NiTextureTransform_GetMatrix(reinterpret_cast<char*>(&tr));
        assert(data==reinterpret_cast<char*>(&tr.matrix) && tr.matrix.m[0][0]==90);
        tr.SetValue(-angle); tr.UpdateFromPair(t);
        assert(tr.dirty);
        NiTextureTransform_GetMatrix(reinterpret_cast<char*>(&tr));
        assert(!tr.dirty && tr.matrix.m[0][1]==-expected[i][1]);
        ++t.x; tr.UpdateFromPair(t); --t.x;
        assert(tr.dirty); tr.GetMatrix(); assert(!tr.dirty);
        ++s.y; tr.NiTextureTransform_SetScale(s); --s.y;
        assert(tr.dirty); tr.GetMatrix(); assert(!tr.dirty);
        tr.method=9;tr.dirty=true;
        auto prev=tr.matrix;
        tr.UpdateMatrix();
        assert(!tr.dirty && !memcmp(&tr.matrix,&prev,36));
    }
    struct Root {char pad[0x14];P* property;} root{};
    UpdateGlobalMatrix(&root);
    assert(DAT_01201fe0==1 && DAT_01201ff4==1 && DAT_01202008==1 && !DAT_01201fe4);
    P p; root.property=&p;
    UpdateGlobalMatrix(&root);
    p.SetBaseTexture(nullptr);
    Map* map=p.m_kMaps.GetAt(0);
    UpdateGlobalMatrix(&root);
    assert(DAT_01201fe0==1 && DAT_01201ff4==1);
    auto* tr=map->m_pkTextureTransform=new TextureMapTransform(t,0,s,c,2);
    tr->SetValue(angle);
    UpdateGlobalMatrix(&root);
    assert(!tr->dirty);
    float globals[]={DAT_01201fe0,DAT_01201fe4,DAT_01201fe8,DAT_01201ff0,DAT_01201ff4,
                     DAT_01201ff8,DAT_01202000,DAT_01202004,DAT_01202008};
    for(int j=0;j<9;++j)assert(globals[j]==expected[2][j]);
}
int main() {
    ownership(); streams(); matrices();
    assert(owners.empty() && arrays.empty());
}
'''


if __name__ == '__main__':
    run()
