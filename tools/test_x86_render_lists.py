"""Test the Win32 shader render-list owner with a recording game heap."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_render_lists import SHADER


def run():
    shader = source(SHADER)
    prop = source('include/BSShaderProperty.h')
    fields = prop[prop.index('    int iLastRenderPassState;'):prop.index('    int iShader;')]
    types = prop[prop.index('class BSShaderProperty::ShaderPassEntry\n'):prop.index('#ifndef _WIN64', prop.index('class BSShaderProperty::ShaderPassList\n'))]
    release = method(shader, 'void __fastcall BSShaderProperty_ReleaseStorage_00ba8cd0(')
    resize = method(shader, 'template <>\nvoid NiTArray<BSShaderProperty::ShaderPassEntry*')
    check('render_lists', r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include <new>
struct NiGeometry;
struct ShadowSceneLight;
struct BSShaderProperty {
    class ShaderPassEntry;
    class ShaderPassList;
    void FreeRenderPasses();
    void CheckCreateRenderPassArray(int);
    void CheckCreateDepthMapRenderPassArray(int);
    void CheckCreateLocalMapRenderPassArray(int);
    void CheckCreateConstAlphaRenderPassArray(int);
    void CheckCreateWaterFogRenderPassArray(int);
    void CheckSilhouetteRenderPassArray(int);
    char prefix[0x38];
''' + fields + '};\n' + types + r'''
using Entry = BSShaderProperty::ShaderPassEntry;
using List = BSShaderProperty::ShaderPassList;
struct Heap {
    alignas(16) unsigned char mem[30][128];
    bool fail;
    unsigned allocations, releases;
    void* log[50];
    void* Allocate(unsigned n) {
        if (fail) return nullptr;
        assert(n <= 128 && allocations < 30);
        return memset(mem[allocations++], 0x73, n);
    }
    void Deallocate(void* p) {
        assert(releases < 50);
        log[releases++] = p;
    }
} g_memoryManager;
template<class> struct NiTNewInterface {};
template<class T, class A> struct NiTArray {
    void* table;
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    void SetSize(unsigned);
};
struct BSShaderPropertyLightSlot {
    ShadowSceneLight* light;
    static void* operator new[](size_t n) { return g_memoryManager.Allocate(n); }
};
''' + resize + release + r'''
#include "fnv_win32_render_lists.inl"

Entry::ShaderPassEntry(NiGeometry*, unsigned short pass, bool, unsigned char, ShadowSceneLight*, ...)
    : m_usShaderPassType(pass), m_ucPassIndex(12), m_ppShadowSceneLights(nullptr) {}

int main() {
    BSShaderProperty p{};
    Heap& h = g_memoryManager;
    h.fail = true;
    p.CheckCreateRenderPassArray(-1);
    assert(!p.pRenderPassList);
    h.fail = false;
    p.CheckCreateRenderPassArray(-1);
    auto* list = static_cast<List*>(p.pRenderPassList);
    auto& arr = list->m_kRenderPasses;
    assert(!list->m_uiCount && arr.m_usMaxSize == 5 && arr.m_usGrowBy == 3);
    assert(!arr.m_usSize && !arr.m_usESize);
    assert(reinterpret_cast<unsigned char*>(arr.m_pBase)[0] == 0x73);
    p.CheckCreateRenderPassArray(10);
    assert(p.pRenderPassList == list && h.allocations == 2);
    Entry entry(nullptr, 53, true, 0, nullptr);
    ShadowSceneLight* lights[1]{};
    entry.m_ppShadowSceneLights = lights;
    arr.m_usESize = 2;
    arr.m_pBase[0] = &entry;
    arr.m_pBase[1] = nullptr;
    p.CheckCreateDepthMapRenderPassArray(1);
    p.CheckCreateConstAlphaRenderPassArray(2);
    p.CheckCreateLocalMapRenderPassArray(3);
    FnvRenderLists::Ensure(p.pSIBlockRenderPassList, 4);
    p.CheckCreateWaterFogRenderPassArray(5);
    p.CheckSilhouetteRenderPassArray(0);
    void* order[] = {list, p.pDepthMapRenderPassList, p.pLocalMapRenderPassList, p.pSIBlockRenderPassList,
                     p.pConstAlphaRenderPassList, p.pWaterFogRenderPassList, p.pSilhouettePassList};
    void* buffers[7];
    unsigned counts[] = {5, 1, 3, 4, 2, 5, 0};
    for (int i=0; i<7; ++i) {
        auto& a = static_cast<List*>(order[i])->m_kRenderPasses;
        assert(a.m_usMaxSize == counts[i]);
        buffers[i] = a.m_pBase;
    }
    p.iLastRenderPassState = 99;
    p.FreeRenderPasses();
    assert(!p.iLastRenderPassState && !p.pRenderPassList && !p.pDepthMapRenderPassList);
    assert(!p.pConstAlphaRenderPassList && !p.pLocalMapRenderPassList && !p.pSIBlockRenderPassList);
    assert(!p.pWaterFogRenderPassList && !p.pSilhouettePassList);
    assert(!entry.m_ppShadowSceneLights && !entry.m_usShaderPassType && !entry.m_ucPassIndex);
    assert(h.log[0] == lights && h.log[1] == &entry);
    for (int i=0; i<7; ++i)
        assert(h.log[2+i*2] == buffers[i] && h.log[3+i*2] == order[i]);
    p.FreeRenderPasses();
    assert(h.releases == 16);
    p.CheckCreateLocalMapRenderPassArray(0x10002);
    auto& wide = static_cast<List*>(p.pLocalMapRenderPassList)->m_kRenderPasses;
    assert(wide.m_usMaxSize == 2 && wide.m_pBase && !wide.m_pBase[0] && !wide.m_pBase[1]);
    assert(h.releases == 17);
    p.FreeRenderPasses();
}
''')


if __name__ == '__main__':
    run()
