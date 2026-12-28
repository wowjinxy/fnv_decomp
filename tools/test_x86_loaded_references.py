"""Win32 loaded reference ownership, collision chains and per-type membership."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_loaded_references import API, BUCKET, CELL, MAPS, OWNER, STORAGE


def run():
    maps, cell, owner = map(source, (MAPS, CELL, OWNER))
    start = owner.index('// 00526C90 / 00526D50')
    lifetime = owner[start:owner.index('struct FUN_00527270 :', start)]
    start = owner.index('namespace fnv_00527350 {')
    iterator = owner[start:owner.index('}  // namespace fnv_00527350', start) + 1]
    # Match the production TU boundary. The owner must not get the
    # NiTMap constructor by accidentally including its template body.
    shared = r'''
struct TESForm {
    unsigned type;
    unsigned GetFormType() const { return type; }
};
extern int destroyed;
class TESObjectREFR {
public:
    TESForm* base;
    unsigned id;
    bool extra, teleport;
    unsigned GetFormID() { return id; }
    TESForm* GetObjectReference() { return base; }
    bool GetExtraData(unsigned t) { assert(t == 0x5d); return extra; }
    bool GetTeleport() { return teleport; }
    ~TESObjectREFR() { ++destroyed; }
};
'''
    storage_unit = '\n'.join((
        '#include <cassert>',
        '#include "BGSLoadedReferenceCollection.h"',
        '#include "NiTMapStorage.inl"',
        shared,
        'extern unsigned tick; struct { unsigned GetTimeStamp() { return ++tick; } } g_timeGlobal;',
        maps[maps.index('// 00526B00 / 00527770'):maps.index('// 00526C40.')],
        method(maps, 'LoadedReferenceMap::~LoadedReferenceMap('),
        method(maps, 'bool LoadedReferenceMap::AddReference('),
        method(maps, 'bool LoadedReferenceMap::RemoveReference('),
        'template bool NiTMapBase<DFALL<NiTMapItem<unsigned, TESObjectREFR*>>, unsigned, TESObjectREFR*>::GetAt(unsigned, TESObjectREFR*&) const;',
    ))
    methods = '\n'.join((
        method(source('src/fallout_shared/tescontainer.cpp'), 'bool TESContainer::IsValidContainerType('),
        method(maps, 'void BGSLoadedReferenceCollection::RemoveReference_005270b0('),
        method(cell, 'void BGSLoadedReferenceCollection::AddReference_00526f20('),
        method(owner, 'void BGSLoadedReferenceCollection_Create('),
    ))
    check('loaded_references', r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include "BGSLoadedReferenceCollection.h"
#include "fnv_native_allocator.h"
#include "NiTMapIteration.inl"

static bool fail;
unsigned tick;
static unsigned depth, tableCount, releases;
static void* tables[8];
static void* outer;
namespace FnvMemory {
void* Allocate(size_t bytes, size_t alignment) noexcept {
    assert(depth == 1 && !outer && !alignment && bytes == 0xc0);
    return outer = fail ? nullptr : std::malloc(bytes);
}
void Free(void* p) noexcept {
    assert(p && p == outer && tableCount == 0);
    std::free(p);
    outer = nullptr;
    ++releases;
}
}
void* _NiMalloc_00aa1070(unsigned bytes) {
    assert(depth == 1 && tableCount < 8 && bytes == 37 * 4);
    return tables[tableCount++] = std::memset(std::malloc(bytes), 0xcd, bytes);
}
void _NiFree_00aa10f0(void* p) {
    assert(tableCount && tables[--tableCount] == p);
    std::free(p);
}
using MEM_CONTEXT = int;
struct AutoMemContext {
    AutoMemContext(int c, bool enabled, const char* file, int line) {
        assert(c == 44 && enabled && std::strstr(file, "BGSLoadedReferenceCollection.cpp"));
        assert(line == 88 || line == 104);
        ++depth;
    }
    ~AutoMemContext() { --depth; }
};
using AutoMemHelper = AutoMemContext;
''' + shared + r'''
struct TESObjectSTAT : TESForm {};
TESObjectSTAT* DAT_011ca264;
struct TESContainer { static bool IsValidContainerType(unsigned char); };
int destroyed;

''' + lifetime + iterator + methods + r'''
int main()
{
    fail = true;
    BGSLoadedReferenceCollection_Create();
    assert(!DAT_011c95c8 && !depth && !tableCount);
    BGSLoadedReferenceCollection_Destroy();
    assert(!releases);
    fail = false;
    BGSLoadedReferenceCollection_Create();
    auto* c = DAT_011c95c8;
    assert(c == outer && !depth && tableCount == 8);
    LoadedReferenceMap* maps[] = {&c->member00, &c->member18, &c->member30, &c->member48,
        &c->member60, &c->member78, &c->member90, &c->memberA8};
    for (unsigned i = 0; i != 8; ++i) {
        auto* m = maps[i];
        assert(m->m_uiHashSize == 37 && m->m_ppkHashTable == tables[i]);
        assert(!m->iCount && !m->m_kItemCount.m_uiCount && !m->iLastChangedTimeStamp);
        for (unsigned j = 0; j != 37; ++j) assert(!m->m_ppkHashTable[j]);
    }
    TESObjectSTAT base{{0x28}};
    TESObjectREFR a{&base, 1}, b{&base, 38}, alias{&base, 1};
    c->AddReference_00526f20(&a);
    c->AddReference_00526f20(&b);
    c->AddReference_00526f20(&alias);
    assert(!depth && tick == 4 && c->member18.iCount == 2 && c->member30.iCount == 2);
    TESObjectREFR* found = nullptr;
    assert(c->member30.GetAt(1, found) && found == &a);
    assert(c->member30.iLastChangedTimeStamp == 4);
    fnv_00527350::FUN_00527350 it{};
    it.formType = 0x28;
    it.ResetAndResolveBucketIterator();
    assert(it.fc == maps[2] && it.f18 == (int)maps[2]->m_ppkHashTable[1]);
    it.formType = 0;
    it.ResetAndResolveBucketIterator();
    assert(it.fc == maps[1] && it.f18 == (int)maps[1]->m_ppkHashTable[1]);
    c->RemoveReference_005270b0(&a);
    c->RemoveReference_005270b0(&a);
    assert(tick == 6 && c->member30.iCount == 1 && c->member30.GetAt(38, found) && found == &b);
    c->RemoveReference_005270b0(&b);
    for (unsigned type = 0; type != 256; ++type) {
        base.type = type;
        a.extra = a.teleport = true;
        c->AddReference_00526f20(&a);
        unsigned expected[] = {false, TESContainer::IsValidContainerType(type), type == 0x28,
            type == 0x29, type == 0x1b, type == 0x2a || type == 0x2b, type == 0x51, type == 0x1c};
        for (unsigned i = 0; i != 8; ++i)
            assert(maps[i]->iCount == expected[i] && maps[i]->m_kItemCount.m_uiCount == expected[i]);
        a.extra = false; // Removing 51 does not repeat the 5D check.
        c->RemoveReference_005270b0(&a);
        for (auto* m : maps) assert(!m->iCount && !m->GetFirstPos());
    }
    base.type = 0x51;
    c->AddReference_00526f20(&a);
    assert(!c->member90.iCount);
    DAT_011ca264 = &base;
    c->AddReference_00526f20(&a);
    assert(c->member90.iCount == 1);
    BGSLoadedReferenceCollection_Destroy();
    BGSLoadedReferenceCollection_Destroy();
    assert(!outer && !DAT_011c95c8 && !tableCount && releases == 1 && !depth && !destroyed);
}
''', headers=(API, BUCKET, STORAGE), companions=(storage_unit,))


if __name__ == '__main__':
    run()
