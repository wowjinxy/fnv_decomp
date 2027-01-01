"""Win32 B660D0/B656E0 with recorded GPU, renderer and heap boundaries."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    impl = source('src/bsshader/bsshaderaccumulator.cpp')
    shader = source('src/bsshader/bsshaderproperty.cpp')
    owner = source('include/BSShaderAccumulator.h')
    # Use the actual entry declaration without pulling the whole scene
    # hierarchy into this isolated renderer/heap fixture.
    prop = source('include/BSShaderProperty.h')
    entry = prop[prop.index('class BSShaderProperty::ShaderPassEntry\n'):prop.index('class BSShaderProperty::ShaderPassList\n')]
    members = (ROOT / 'tools/x64/fnv_win32_accumulator_members.h').read_text()
    assert members.count('#include "BSShaderProperty.h"') == 1
    life = (ROOT / 'tools/x64/fnv_win32_accumulator_lifetime.inl').read_text()
    assert '#include "fnv_win32_accumulator_lifetime.inl"' in impl
    assert 'FUN_00b660d0' not in impl and 'FUN_00b656e0' not in impl
    create = impl.index('template <>\ninline NiTMapBase<NiTPointerAllocator<unsigned int>, NiAVObject*, bool>::NiTMapBase(')
    destroy = impl.index('#include "fnv_win32_shader_map.h"')
    check('accumulator_lifetime', '\n'.join([
        SETUP.replace('#include "fnv_win32_accumulator_members.h"',
                      members.replace('#include "BSShaderProperty.h"', entry)),
        owner[owner.index('    enum etAccumulationMode'):owner.index('    struct BSShaderProperty__RenderPass')],
        owner[owner.index('    etAccumulationMode eAccumulationMode;'):],
        impl[impl.index('class ReferenceVolume\n{'):impl.index('\n};', impl.index('class ReferenceVolume\n{'))+3],
        method(shader, 'BSShaderProperty::ShaderPassEntry::ShaderPassEntry('),
        method(shader, 'void __fastcall BSShaderProperty_ReleaseStorage_00ba8cd0('),
        impl[destroy:impl.index('// End accumulator room-map destruction.', destroy)],
        impl[create:impl.index('#include "fnv_win32_accumulator_lifetime.inl"', create)],
        life[life.index('static_assert(sizeof(BSShaderAccumulator)'):],
        TEST,
    ]), ('include/MemoryManager.h', 'include/NiPointer.h'))


SETUP = r'''
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cassert>
#include <initializer_list>
#include <new>
#include "fnv_native_pointer_pool.inl"
#include "NiTPointerMap.h"
#define FNV_X86_POINTER_DEFAULT
#define FNV_X86_POINTER_DTOR
#define FNV_X86_POINTER_ASSIGN
#include "NiPointer.h"
#include "fnv_win32_instance_rendering.h"
namespace BSStageState { extern unsigned maxBlendStages; }
#include "fnv_win32_instance_rendering.inl"
class NiGeometry;
class ShadowSceneLight;
struct BSShaderProperty { class ShaderPassEntry; };
#include "fnv_win32_accumulator_members.h"
#include "NiColorA.h"
NiColorA::NiColorA(float x, float y, float z, float w) : r(x), g(y), b(z), a(w) {}
MemoryManager g_memoryManager;
MemoryManager::ThreadScrapHeapMap::~ThreadScrapHeapMap() = default;
MemoryManager::~MemoryManager() = default;
static void* heap[16];
static unsigned sizes[16], acquired, freed, order[16];
void* MemoryManager::Allocate(unsigned n) {
    assert(acquired < 16 && this == &g_memoryManager);
    sizes[acquired] = n;
    return heap[acquired++] = memset(malloc(n), 0xad, n);
}
void MemoryManager::Deallocate(void* p) {
    for (unsigned i = 0; i < acquired; ++i) {
        if (p && heap[i] == p) {
            order[freed++] = i;
            heap[i] = nullptr;
            free(p);
            return;
        }
    }
    assert(false);
}
struct BSShaderPropertyLightSlot {
    ShadowSceneLight* light;
    static void* operator new[](size_t n) { return g_memoryManager.Allocate(n); }
};
void* _NiMalloc_00aa1070(unsigned n) { return g_memoryManager.Allocate(n); }
void _NiFree_00aa10f0(void* p) { g_memoryManager.Deallocate(p); }
static unsigned queryDrops, created, destroyed;
class RenderQuery {
public:
    unsigned tag;
    ~RenderQuery() { queryDrops = queryDrops*10 + tag; }
};
class BSBatchRenderer {
public:
    unsigned flags, passes, index;
    char rest[0x88];
    BSBatchRenderer(unsigned p, int mode) : flags(mode), passes(p), index(created++) {}
    virtual ~BSBatchRenderer() { assert(index == destroyed++); }
};
struct Held {
    unsigned refs = 0;
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs); --refs; }
};
class NiGeometry : public Held {};
class BSRenderedTexture : public Held {};
class ShadowSceneLight : public Held {};
class ShadowSceneNode;
class ReferenceVolume;
class BSShaderManager { public: enum BATCHRENDERER_CREATION_MODE { BRCM_NORMAL=99, BRCM_ALPHA_GROUP=101 }; };
thread_local unsigned BSBatchRendererIndex;
struct BSShaderAccumulator {
    char base[0x34];
    BSShaderAccumulator(BSShaderManager::BATCHRENDERER_CREATION_MODE, unsigned, unsigned);
    ~BSShaderAccumulator();
    bool vf9c(unsigned);
    void vfa0();
'''


TEST = r'''
template<class T>
NiTListItem<T*>* node(T* object) {
    void* raw = NiTPointerAllocator<unsigned>().Allocate();
    return new(raw) NiTListItem<T*>{nullptr, nullptr, object};
}
int main() {
    for (unsigned n : {1u, 2u, 3u}) {
        acquired = freed = queryDrops = created = destroyed = 0;
        BSBatchRendererIndex = 9;
        NiGeometry geom;
        BSRenderedTexture target;
        ShadowSceneLight light;
        alignas(BSShaderAccumulator) unsigned char bytes[sizeof(BSShaderAccumulator)];
        memset(bytes, 0xcd, sizeof(bytes));
        auto mode = n == 1 ? BSShaderManager::BRCM_NORMAL : BSShaderManager::BRCM_ALPHA_GROUP;
        auto* a = new(bytes) BSShaderAccumulator(mode, n, 759);
        assert(!BSBatchRendererIndex && a->uiBatchRendererCount == n);
        assert(a->uiBatchRendererPassCount == 759 && created == 1 + (n == 2));
        assert((a->pBatchRenderer[1] != nullptr) == (n == 2));
        for (unsigned i = 0; i < created; ++i) {
            assert(a->pBatchRenderer[i]->flags == mode && a->pBatchRenderer[i]->passes == 759);
        }
        assert(!a->usQueryCount && a->usQuerySize == 50);
        for (unsigned i = 0; i < 50; ++i) assert(!a->ppOcclusionQuery[i]);
        for (auto& sun : a->pSunTests)
            assert(!sun.m_pRenderQuery && !sun.m_bQueryPending && !sun.m_fQueryValue &&
                   !sun.m_uiQueryFlags && !sun.m_uiQueryResult);
        assert(a->bAccumulate && !a->b1stPerson && a->bRenderNoShader && a->bRenderDecals);
        assert(!a->bDoDepthPasses && a->fPercentSunOccludedStored == 1);
        assert(a->kSilhouetteColor.r == 0.3f && a->kSilhouetteColor.a == 1);
        assert(!a->eRenderMode && !a->spShadowLight.m_pObject && !a->spWaterFogRenderTarget.m_pObject);
        assert(acquired == 8 && sizes[0] == 148 && sizes[1] == 200);
        assert(sizes[2] == 4 && sizes[3] == 8);
        assert(sizes[4] == 4*n && sizes[5] == 4*n && sizes[6] == n && sizes[7] == n);
        auto& pass = a->kAlphaRenderPass;
        assert(pass.m_usShaderPassType == 0x2f5 && pass.m_bIsBest);
        assert(!pass.m_ucLightCount && !pass.m_ppShadowSceneLights && !pass.m_pShaderGeometry);
        assert(a->vf9c(0x8200) && !a->vf9c(0x8200));
        pass.m_ppShadowSceneLights = static_cast<ShadowSceneLight**>(g_memoryManager.Allocate(4));
        a->spBoundTestGeometry = &geom;
        a->spWaterFogRenderTarget = &target;
        a->spShadowLight = &light;
        assert(geom.refs == 1 && target.refs == 1 && light.refs == 1);
        auto* volume = new(g_memoryManager.Allocate(sizeof(ReferenceVolume))) ReferenceVolume{};
        volume->m_pRenderQuery = new(g_memoryManager.Allocate(4)) RenderQuery{1};
        auto& volumes = a->ReferenceVolumeList;
        volumes.m_pkHead = node<ReferenceVolume>(nullptr);
        volumes.m_pkTail = node(volume);
        volumes.m_pkHead->m_pkNext = volumes.m_pkTail;
        volumes.m_pkTail->m_pkPrev = volumes.m_pkHead;
        volumes.m_kItemCount.m_uiCount = 2;
        a->ppOcclusionQuery[0] = volume->m_pRenderQuery; // Borrowed, not a second owner.
        a->pSunTests[0].m_pRenderQuery = new(g_memoryManager.Allocate(4)) RenderQuery{2};
        a->pSunTests[2].m_pRenderQuery = new(g_memoryManager.Allocate(4)) RenderQuery{3};
        auto& fog = a->pVolumetricFogGeometry;
        fog.m_pkHead = fog.m_pkTail = node(&geom);
        fog.m_kItemCount.m_uiCount = 1;
        for (unsigned i = 0; i < 4; ++i) {
            for (auto* cache : {&a->pRenderedGeometryCache[i], &a->pRendered1stPersonGeometryCache[i]}) {
                assert(!cache->head && !cache->tail && !cache->cached);
                cache->head = cache->tail = node(&geom);
                cache->cached = node(&geom);
                cache->tail->m_pkNext = cache->cached;
                cache->count = 1;
            }
        }
        a->~BSShaderAccumulator();
        assert(!geom.refs && !target.refs && !light.refs);
        assert(queryDrops == 123 && created == destroyed && acquired == freed);
        unsigned expected[] = {1,10,9,11,12,3,2,4,5,6,7,0,8};
        assert(freed == 13 && !memcmp(order, expected, sizeof(expected)));
        unsigned available = 0;
        for (auto* p = FormPointerPool().free; p; p = p->next)
            assert(++available <= 2047);
        assert(available == 2047);
    }
}
'''


if __name__ == '__main__':
    run()
