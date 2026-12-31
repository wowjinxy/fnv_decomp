"""Exercise the PC material lifetime with a recording heap and isolated shader boundary."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_av_palette import MAP
from x86_material_registry import ALPHA, REGISTRY, SINGLE, STAGE, INCLUDE


def run():
    alpha, base, stage, single = map(source, (ALPHA, REGISTRY, STAGE, SINGLE))
    fixed = source(MAP).replace('#include "nitfixedstringmap_decls.h"', '')
    strings = (ROOT / 'tools/x64/fnv_native_nistream_strings.cpp').read_text()
    check('material_registry', '\n'.join([
        SETUP, fixed, 'namespace FnvNif {', method(strings, 'void AssignFixedString('), '}',
        alpha[alpha.index(INCLUDE):alpha.index('// @fnv 0x00a5cef0')],
        method(stage, 'void FnvMaterials::Shutdown()'),
        method(stage, 'int __cdecl GetGlobalDataPtr()'),
        method(stage, 'NiMaterial* FnvMaterials::Find('),
        base[base.index(INCLUDE):base.index('#include "fnv_win32_metrics.inl"')],
        single[single.index(INCLUDE):], TEST
    ]), headers=('include/NiFixedString.h', 'include/NiMaterial.h', 'include/NiSingleShaderMaterial.h'))


SETUP = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <intrin.h>
#define FnvWin32InterlockedIncrement _InterlockedIncrement
#define FnvWin32InterlockedDecrement _InterlockedDecrement
#include "fnv_native_string_table.inl"
#include "fnv_native_nirefobject.inl"
#include "fnv_native_nirtti.inl"
#include "NiSingleShaderMaterial.h"
#include "fnv_win32_material_registry.h"
#include "fnv_native_allocator.h"
#include "MemoryManager.h"
class NiAVObject;
using NiAVObjectFixedStringMap = NiTFixedStringMapBase<DFALL<NiTMapItem<NiFixedString, NiAVObject*>>, NiAVObject*>;
using NiCharFixedStringMap = NiTFixedStringMapBase<DFALL<NiTMapItem<NiFixedString, const char*>>, const char*>;

static bool failMap, failMaterial;
static int raw, nodes, maps, materials;
void* _NiMalloc_00aa1070(unsigned n) { ++raw; return std::memset(std::malloc(n), 0xa5, n); }
void _NiFree_00aa10f0(void* p) { assert(p && raw > 0); --raw; std::free(p); }
void* FnvMemory::Allocate(size_t n, size_t alignment) noexcept {
    assert(n == 16 && !alignment);
    if (failMap) return nullptr;
    ++maps;
    return std::malloc(n);
}
void FnvMemory::Free(void* p) noexcept {
    assert(p == FnvMaterials::instances && maps == 1 && !nodes);
    --maps;
    std::free(p);
}
MemoryManager::ThreadScrapHeapMap::~ThreadScrapHeapMap() = default;
MemoryManager::~MemoryManager() = default;
MemoryManager& MemoryManager::Instance() { static MemoryManager manager; return manager; }
void* MemoryManager::Allocate(unsigned n) { assert(n == 12); ++nodes; return std::malloc(n); }
void MemoryManager::Deallocate(void* p) { assert(nodes > 0); --nodes; std::free(p); }
void* NiMemObject::operator new(size_t n) {
    assert(n == 24);
    if (failMaterial) return nullptr;
    ++materials;
    return std::malloc(n);
}
void NiMemObject::operator delete(void* p, size_t n) {
    assert(n == 24 && materials > 0);
    --materials;
    std::free(p);
}
void NiFixedString::operator delete(void* p) { std::free(p); }

// No renderer in this test. Count requests and releases at its boundary.
class NiShader : public NiRefObject {
public:
    NiFixedString filename;
    int deletions = 0;
    void DeleteThis() override { ++deletions; }
    const NiFixedString& GetFilename() const { return filename; }
    bool IsFormInitialized() { return true; }
    bool Initialize() { std::abort(); }
};
int __fastcall NiShader_GetImplementation(NiShader*) { return 17; }
class NiShaderFactory {
public:
    NiShader shader;
    int requests = 0;
    static NiShaderFactory* GetInstance() { static NiShaderFactory factory; return &factory; }
    NiShader* Create(const char* name, int implementation, int mode) {
        assert(!strcmp(name, "first") && implementation == -1 && mode == 0);
        ++requests;
        return &shader;
    }
};
'''

TEST = r'''
#include <cstdio>
int main() {
    using namespace FnvMaterials;
    NiGlobalStringTable__SDMInit();
    flag = -1;
    assert(GetGlobalDataPtr() == reinterpret_cast<int>(&flag));
    failMap = true;
    Initialize();
    assert(!instances && !GetGlobalDataPtr() && !raw);
    Shutdown();
    failMap = false;
    Initialize();
    assert(instances && instances->m_uiHashSize == 37 && !instances->GetFirstPos() && raw == 1);
    RunRegistryHandlers();
    auto* factory = NiShaderFactory::GetInstance();
    auto& shader = factory->shader;
    {
        NiFixedString empty(""), key("first");
        assert(!Find(empty) && !Find(NiFixedString()));
        auto refs = [&]() { return StringRecord(key.m_kHandle)->refs; };
        const long initial = refs();
        failMaterial = true;
        assert(!FindOrCreateShaderEntry("first", false) && refs() == initial && !nodes);
        failMaterial = false;
        auto* a = FindOrCreateShaderEntry("first", true);
        assert(a && factory->requests == 1 && shader.deletions == 1 && !a->m_spCachedShader);
        assert(refs() == initial + 3 && !a->m_uiRefCount && nodes == 1 && materials == 1);
        assert(FindOrCreateShaderEntry("first", true) == a && factory->requests == 1);
        assert(a->GetRTTI()->m_pkBaseRTTI == &NiMaterial::ms_RTTI);
        assert(!strcmp(a->GetRTTI()->m_pcName, "NiSingleShaderMaterial"));
        assert(!strcmp(NiMaterial::ms_RTTI.m_pcName, "NiMaterial"));
        assert(!NiMaterial::ms_RTTI.m_pkBaseRTTI);

        char name[40];
        NiSingleShaderMaterial* b = nullptr;
        for (int i = 0; i < 2048; ++i) {
            std::sprintf(name, "candidate%d", i);
            NiFixedString other(static_cast<const char*>(name));
            if (instances->KeyToHashIndex(other) == instances->KeyToHashIndex(key)) {
                b = FindOrCreateShaderEntry(name, false);
                assert(b && Find(other) == b && b != a);
                break;
            }
        }
        assert(b && Find(key) == a && materials == 2);
        instances->SetAt(empty, nullptr);
        assert(!Find(empty) && instances->m_kItemCount.m_uiCount == 3);
        shader.IncRefCount();
        shader.IncRefCount();
        a->m_spCachedShader = b->m_spCachedShader = &shader;
        b->m_bManualShaderManagement = true;
        RunRegistryHandlers();
        assert(!a->m_spCachedShader && b->m_spCachedShader == &shader && shader.m_uiRefCount == 1);
        RunRegistryHandlers();
        assert(shader.m_uiRefCount == 1 && refs() == initial + 3);
        delete b;
        assert(shader.deletions == 2 && Find(key) == a && nodes == 2);
        assert(!Find(NiFixedString(static_cast<const char*>(name))));
        delete a;
        assert(!Find(key) && !materials && nodes == 1 && refs() == initial);
        // Leave populated entries whose values are borrowed, not heap-owned.
        instances->SetAt(key, reinterpret_cast<NiMaterial*>(&shader));
        assert(refs() == initial + 1);
        Shutdown();
        assert(!nodes && !maps && !instances && refs() == initial);
        Shutdown();
    }
    NiGlobalStringTable__SDMShutdown();
    assert(!raw && NiRefObject::ms_lObjectCount == 1); // factory's test shader
}
'''


if __name__ == '__main__':
    run()
