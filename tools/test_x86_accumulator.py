"""Win32 shader accumulator: owning slot, pre-reset polling and release."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_accumulator import MANAGER, MAIN, STAGING


def run():
    manager = source(MANAGER)
    first = manager.index('        ::FnvAccumulator::shadows = new ')
    init = manager[first:manager.index('\n    }\n    DAT_011f9168 = 0;', first)]
    release = manager.index('    for (unsigned int i = 0; i < DAT_011f916c; i++)')
    shutdown = manager[release:manager.index('\n}', release)]
    storage = manager[manager.index('NiPointer<BSShaderAccumulator>* FnvAccumulator::shadows'):
                      manager.index('extern "C" {\nBSShaderAccumulator* DAT_011f95ec')]
    cleanup = (ROOT / 'tools/x64/fnv_win32_query_cleanup.inl').read_text()
    check('accumulator', '\n'.join([r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include "fnv_x64.h"
#include "fnv_native_nirefobject.inl"
#define FNV_X86_POINTER_DEFAULT
#define FNV_X86_POINTER_DTOR
#include "NiPointer.h"
#include "fnv_win32_shader_options.h"
#include <initializer_list>
#include "fnv_win32_accumulator.h"
#include "fnv_native_allocator.h"
#include "fnv_render_cleanup.h"
#include "fnv_d3d9_query.h"
#include "NiTListItem.h"
#include "NiTPointerList.h"

class ReferenceVolume;
unsigned DAT_011f9168, DAT_011f916c;
namespace BSShaderManager { enum Mode { BRCM_NORMAL = 99 }; }
static unsigned created, released;
class BSShaderAccumulator final : public NiRefObject {
public:
    BSShaderAccumulator() = default;
    // Isolate the manager's array allocation, assignment, borrowing and reset.
    // test_x86_accumulator_lifetime exercises the production constructor.
    BSShaderAccumulator(BSShaderManager::Mode mode, unsigned batches, unsigned passes) {
        assert(mode == 99 && batches == 1 && passes == 759);
        number = ++created;
    }
    unsigned number = 0;
    unsigned drops = 0;
    void DeleteThis() override {
        if (number) {
            assert(!GetRefCount() && number == ++released);
            assert(FnvAccumulator::shadows[number - 1].m_pObject == this);
            delete this;
            return;
        }
        assert(!GetRefCount() && FnvAccumulator::Get() == this);
        ++drops;
    }
    unsigned short usQuerySize = 0, usQueryCount = 0;
    RenderQuery** ppOcclusionQuery = nullptr;
    struct Sun {
        RenderQuery* m_pRenderQuery;
        bool m_bQueryPending;
        unsigned untouched;
    } pSunTests[3]{};
    bool bWaitingForSunQueury = true;
    NiTPointerList<ReferenceVolume*> ReferenceVolumeList{};
};
''',
        storage,
        method(source(STAGING + 'blk_00b40000_o2.cpp'),
               'void __cdecl BSShaderManager_ResetNextAvailableShadowMapAccumulator()'),
        'void initializeShadows() {', init, '}',
        'void releaseShadows() {', shutdown, '}',
        method(manager, 'extern "C" {\nBSShaderAccumulator* DAT_011f95ec'),
        method(manager, 'BSShaderAccumulator* FnvAccumulator::Get()'),
        method(manager, 'void __cdecl BSShaderManager_SetAccumulator('),
        'namespace FnvAccumulator {',
        method(cleanup, 'struct VolumeQuery {') + ';',
        method(cleanup, 'void ClearQueries(BSShaderAccumulator* accumulator)'),
        '}\nnamespace FnvStartup {',
        method(source(MAIN), 'void ClearAllDeviceOcclusionQueries()\n{'),
        '}',
        r'''
static unsigned step;
struct Probe final : IDirect3DQuery9 {
    unsigned id;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void**) override { abort(); }
    ULONG STDMETHODCALLTYPE AddRef() override { abort(); }
    HRESULT STDMETHODCALLTYPE GetDevice(IDirect3DDevice9**) override { abort(); }
    D3DQUERYTYPE STDMETHODCALLTYPE GetType() override { abort(); }
    DWORD STDMETHODCALLTYPE GetDataSize() override { abort(); }
    HRESULT STDMETHODCALLTYPE Issue(DWORD) override { abort(); }
    HRESULT STDMETHODCALLTYPE GetData(void* out, DWORD size, DWORD flags) override {
        assert(step++ == 2 * id);
        assert(out && size == 4 && flags == D3DGETDATA_FLUSH);
        *static_cast<DWORD*>(out) = 42;
        return id == 0 ? S_FALSE : id == 1 ? E_FAIL : S_OK;
    }
    ULONG STDMETHODCALLTYPE Release() override {
        assert(step++ == 2 * id + 1);
        auto* a = FnvAccumulator::Get();
        assert(a && a->usQuerySize == 3 && a->usQueryCount == 1);
        if (id == 4) {
            assert(!a->bWaitingForSunQueury);
            // The PC loop exits on a live count of zero, not a null cursor.
            a->ReferenceVolumeList.m_kItemCount.m_uiCount = 0;
        }
        return 0;
    }
    RenderQuery* wrap(unsigned index) {
        id = index;
        IDirect3DQuery9* p = this;
        auto* q = new RenderQuery(nullptr);
        static_assert(sizeof(*q) == sizeof p);
        std::memcpy(q, &p, sizeof p);
        return q;
    }
};

int main() {
    assert(FnvMemory::Initialize());
    for (unsigned n : {0u, 1u, 32u}) {
        created = released = 0;
        DAT_011f916c = n;
        initializeShadows();
        assert(created == n);
        for (int pass = 0; pass < 2; ++pass) {
            BSShaderManager_ResetNextAvailableShadowMapAccumulator();
            for (unsigned i = 0; i < n; ++i) {
                auto* a = FnvAccumulator::NextShadow();
                assert(a->number == i+1 && a->GetRefCount() == 1);
                FnvAccumulator::shadows[i] = a;
                assert(a->GetRefCount() == 1 && !released);
            }
            assert(DAT_011f9168 == n);
        }
        releaseShadows();
        assert(released == n && !NiRefObject::ms_lObjectCount);
    }
    FnvStartup::ClearAllDeviceOcclusionQueries();
    BSShaderAccumulator old, a;
    BSShaderManager_SetAccumulator(&old);
    BSShaderManager_SetAccumulator(&old);
    assert(FnvAccumulator::Get() == &old && old.GetRefCount() == 1 && !old.drops);
    BSShaderManager_SetAccumulator(&a);
    assert(old.drops == 1 && a.GetRefCount() == 1);
    Probe probes[5];
    a.usQueryCount = 1;
    a.usQuerySize = 3;
    a.ppOcclusionQuery = static_cast<RenderQuery**>(FnvMemory::Allocate(3 * sizeof(RenderQuery*)));
    a.ppOcclusionQuery[0] = probes[0].wrap(0);
    a.ppOcclusionQuery[1] = nullptr;
    a.ppOcclusionQuery[2] = probes[1].wrap(1);
    a.pSunTests[0] = {probes[2].wrap(2), true, 10};
    a.pSunTests[1] = {nullptr, true, 11};
    a.pSunTests[2] = {probes[3].wrap(3), true, 12};
    FnvAccumulator::VolumeQuery v{{0x7f}, probes[4].wrap(4)};
    NiTListItem<ReferenceVolume*> first{}, second{};
    first.m_pkNext = &second;
    second.m_element = reinterpret_cast<ReferenceVolume*>(&v);
    a.ReferenceVolumeList.m_pkHead = &first;
    a.ReferenceVolumeList.m_kItemCount.m_uiCount = 2;
    FnvStartup::ClearAllDeviceOcclusionQueries();
    assert(!a.ppOcclusionQuery && !a.usQuerySize && !a.usQueryCount);
    for (unsigned i = 0; i != 3; ++i) {
        assert(!a.pSunTests[i].m_pRenderQuery && a.pSunTests[i].untouched == 10+i);
        assert(a.pSunTests[i].m_bQueryPending == (i == 1));
    }
    assert(!v.query && v.boundAndId[0] == 0x7f && a.ReferenceVolumeList.m_pkHead == &first);
    FnvStartup::ClearAllDeviceOcclusionQueries();
    assert(step == 10 && !a.drops && a.GetRefCount() == 1);
    BSShaderManager_SetAccumulator(nullptr);
    BSShaderManager_SetAccumulator(nullptr);
    assert(a.drops == 1 && !FnvAccumulator::Get());
}
''']), headers=('include/NiPointer.h',), native_allocator=True,
          companions=('#include "fnv_native_global_new.cpp"',))


if __name__ == '__main__':
    run()
