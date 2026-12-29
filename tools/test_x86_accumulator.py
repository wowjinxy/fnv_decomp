"""Win32 shader accumulator: owning slot, pre-reset polling and release."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_accumulator import MANAGER, MAIN


def run():
    manager = source(MANAGER)
    cleanup = (ROOT / 'tools/x64/fnv_win32_query_cleanup.inl').read_text()
    check('accumulator', '\n'.join([r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include "fnv_x64.h"
#include "fnv_native_nirefobject.inl"
#include "fnv_win32_accumulator.h"
#include "fnv_native_allocator.h"
#include "fnv_render_cleanup.h"
#include "fnv_d3d9_query.h"
#include "NiTListItem.h"
#include "NiTPointerList.h"

class ReferenceVolume;
class BSShaderAccumulator final : public NiRefObject {
public:
    unsigned drops = 0;
    void DeleteThis() override {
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
''']), native_allocator=True, companions=('#include "fnv_native_global_new.cpp"',))


if __name__ == '__main__':
    run()
