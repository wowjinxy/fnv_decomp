"""Exercise the Win32 texture viewer chain with controlled names, state and allocation."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_rtti_owners import MAIN


def run():
    obj = source('tools/x64/fnv_native_niobject.inl')
    viewer = source(MAIN + 'niviewerstrings.cpp')
    texture = source('tools/x64/fnv_native_nitexture.inl')
    image = source('tools/x64/fnv_native_nisourcetexture.inl')
    check('texture_viewers', '\n'.join([r'''
#include <cassert>
#include <cstdlib>
#include "fnv_native_nirtti.inl"
#include "fnv_native_viewer_strings.inl"
static int live;
void* _NiMalloc_00aa1070(unsigned n) {
    void* p = malloc(n);
    if (p) ++live;
    return p;
}
void _NiFree_00aa10f0(void* p) { if (p) --live; free(p); }
struct NiViewerStringsArray {
    const char** m_pBase{};
    unsigned short m_usMaxSize{}, m_usSize{}, m_usESize{}, m_usGrowBy{1};
};
struct NiObjectNET {
    int parentCalls{};
    void GetViewerStrings(NiViewerStringsArray*) { ++parentCalls; }
};
struct NiTexture : NiObjectNET {
    struct RendererData { unsigned char DegradePriorityRange[8]; };
    RendererData* m_pkRendererData{};
    static const NiRTTI ms_RTTI;
    void GetViewerStrings(NiViewerStringsArray*);
};
struct NiSourceTexture : NiTexture {
    struct Filename { const char* m_kHandle; } m_kFilename, m_kPlatformFilename;
    static const NiRTTI ms_RTTI;
    void GetViewerStrings(NiViewerStringsArray*);
};
const NiRTTI NiTexture::ms_RTTI("NiTexture", nullptr);
const NiRTTI NiSourceTexture::ms_RTTI("NiSourceTexture", &NiTexture::ms_RTTI);
''', method(viewer, 'char* NiViewerStrings_NiGetViewerString_Title('),
        method(viewer, 'char* __cdecl NiGetViewerString_00a7d4d0('),
        method(viewer, 'char* NiGetViewerString_00a7d5e0('),
        method(obj, 'void AppendViewerString('),
        method(obj, 'void AppendNativeViewerTitle('),
        method(texture, 'void NiTexture::GetViewerStrings('),
        method(image, 'void NiSourceTexture::GetViewerStrings('), r'''
int main() {
    for (int state=-1; state<=255; ++state) {
        NiTexture::RendererData data{{4,5,6,0,8,9,10,11}};
        NiSourceTexture image;
        data.DegradePriorityRange[3]=static_cast<unsigned char>(state);
        image.m_pkRendererData=state<0 ? nullptr : &data;
        image.m_kFilename.m_kHandle="original.tga";
        image.m_kPlatformFilename.m_kHandle=state<0 ? nullptr : "platform.dds";
        NiViewerStringsArray a;
        image.GetViewerStrings(&a);
        assert(image.parentCalls==1 && a.m_usSize==4 && a.m_usESize==4 && live==5);
        char line[32];
        std::snprintf(line, sizeof(line), "State = %d", state<0 ? 0 : state);
        assert(!strcmp(a.m_pBase[0], "--- NiTexture ---"));
        assert(!strcmp(a.m_pBase[1], line));
        assert(!strcmp(a.m_pBase[2], "--- NiSourceTexture ---"));
        assert(!strcmp(a.m_pBase[3], state<0 ? "File: = NULL" : "File: = platform.dds"));
        for (unsigned i=0; i<4; ++i) _NiFree_00aa10f0(const_cast<char*>(a.m_pBase[i]));
        _NiFree_00aa10f0(a.m_pBase);
        assert(!live);
    }
}
''']))


if __name__ == '__main__':
    run()
