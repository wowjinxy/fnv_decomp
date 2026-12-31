"""Win32 Gamebryo D3D creator registration, lookup and teardown (no device)."""
from test_x86_actor_stop import ROOT, method, source
from test_x86_pair_map import check
from x86_creator_map import FACTORY, INIT, UTILITY


def run():
    factory = source(FACTORY)
    code = '\n'.join([
        r'''
#include "MemoryManagerGlobals.h"
#include "fnv_native_pointer_pool.inl"
#include "fnv_win32_creator_map.inl"
#include <cassert>
#include <cctype>
class NiD3DShaderProgramCreator { public: int tag; };
struct NiD3DShaderProgramFactory {
    static bool RegisterCreator(const char*, NiD3DShaderProgramCreator*);
};
''',
        method(source('src/gamebryo2.2/corelibs/nisystem/console/nisystem.cpp'), 'int NiStricmp('),
        source(UTILITY),
        method(factory, 'bool NiD3DShaderProgramFactory::RegisterCreator('),
        method(factory, 'void NiD3DShaderProgramFactory__SDMInit()\n{'),
        method(factory, 'void __cdecl NiD3DShaderProgramFactory_UnregisterShaderCreator('),
        method(factory, 'NiD3DShaderProgramCreator* __cdecl NiD3DShaderProgramFactory_GetShaderCreator(const char* pcFilename)\n{'),
        method(source(INIT), 'void NiD3DShaderProgramFactory__SDMShutdown()\n{'),
        r'''
int main()
{
    auto& registry = NiD3DShaderProgramFactory_ms_pkShaderCreators;
    auto add = NiD3DShaderProgramFactory::RegisterCreator;
    auto lookup = NiD3DShaderProgramFactory_GetShaderCreator;
    auto drop = NiD3DShaderProgramFactory_UnregisterShaderCreator;
    NiD3DShaderProgramCreator first{12}, second{34};
    drop(&first);
    assert(!lookup("vsh") && !add(nullptr, &first) && !add("a.b", &first) && !registry);
    NiD3DShaderProgramFactory__SDMInit();
    auto* table = registry;
    NiD3DShaderProgramFactory__SDMInit();
    assert(table && table == registry && table->m_bCopy && table->m_uiHashSize == 37);
    auto* buckets = table->m_ppkHashTable;
    assert(FnvMemory::Size(buckets) >= 37 * 4 && !table->m_kItemCount.m_uiCount);
    for (unsigned i = 0; i < 37; ++i)
        assert(!buckets[i]);
    char ext[] = "VSH";
    assert(add(ext, &first));
    ext[0] = 'x';
    auto* node = buckets[table->KeyToHashIndex("vsh")];
    auto* key = node->m_key;
    assert(!strcmp(key, "vsh") && lookup("C:\\a.b\\foo.VsH") == &first);
    assert(!lookup(nullptr) && !lookup("") && !lookup("x.psh"));
    assert(add("vSh", &second) && lookup("VSH") == &second);
    assert(node->m_key == key && table->m_kItemCount.m_uiCount == 1);

    // All three keys hash to 23: remove both aliases around a surviving entry.
    assert(add("a", &first) && add("as", &second) && add("bw", &first));
    assert(buckets[23]->m_pkNext->m_pkNext && lookup("test.as") == &second);
    drop(&first);
    assert(table->m_kItemCount.m_uiCount == 2 && lookup("test.as") == &second);
    assert(!lookup("test.a") && !lookup("test.bw"));
    CreatorValue result = &second;
    assert(!table->GetAt("a", result) && result == &second);
    NiD3DShaderProgramFactory__SDMShutdown();
    assert(!registry && !FnvMemory::Size(key) && !FnvMemory::Size(buckets) && !FnvMemory::Size(table));
    assert(add("psh", &first) && lookup("a.PSH") == &first);
    NiD3DShaderProgramFactory__SDMShutdown();

    char one[] = "A", two[] = "a";
    {
        CreatorMap borrowed(1, false);
        borrowed.SetAt(one, &first);
        borrowed.SetAt(two, &second);
        assert(borrowed.m_ppkHashTable[0]->m_key == two);
        assert(borrowed.GetAt(one, result) && result == &second);
    }
    auto* slot = FormPointerPool().free;
    {
        CreatorMap owned(1, true);
        owned.SetAt(one, &first);
        key = owned.m_ppkHashTable[0]->m_key;
        assert(key != one && FnvMemory::Size(key) >= 2);
    }
    assert(!FnvMemory::Size(key) && FormPointerPool().free == slot);
    assert(first.tag == 12 && second.tag == 34);
}
'''])
    check('creator_map', code, headers=('include/NiTMapStorage.inl', 'include/NiTMapIteration.inl'),
          native_allocator=True, companions=((ROOT / 'tools/x64/fnv_native_global_new.cpp').read_text(),))


if __name__ == '__main__':
    run()
