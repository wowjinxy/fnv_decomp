"""Win32 PC static group: collisions, borrowed pointers, pool reuse and shutdown."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_geometry_groups import CONSOLE, GRASS, SETS, STATIC


def run():
    for path, count in ((GRASS, 2), (CONSOLE + '.cpp', 3), (CONSOLE + '_rtm_variant.cpp', 3)):
        caller = source(path)
        assert 'NiVBSet' not in caller
        assert caller.count('->InsertOrUpdate(') >= count
    group = source(STATIC)
    assert 'fnv_win32_static_sets.inl' in group
    assert 'VBSetLocal' not in group
    types = group[group.index('typedef NiTMapBase<'):group.index('#include "fnv_win32_static_sets.inl"')]
    check('vb_set', SETUP + source(SETS) + types + TEST)


SETUP = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include "fnv_native_pointer_pool.inl"
#include "fnv_win32_word_map.h"
#include "NiTPointerMap.h"
'''


TEST = r'''
struct NiStaticGeometryGroup {
    NiTPointerMap<unsigned, NiVBSet*> m_kSets;
    NiStaticGeometryGroup();
    ~NiStaticGeometryGroup();
    void Purge();
};
#include "fnv_win32_static_sets.inl"

static int live[128], arrays, refs, buffers;
static bool reject;
static unsigned lastBytes, lastUsage, lastFVF, lastPool;
bool DAT_0126f0d0;
void* _NiMalloc_00aa1070(unsigned n) {
    ++arrays;
    auto* data = std::malloc(n);
    std::memset(data, 0xCD, n);
    return data;
}
void _NiFree_00aa10f0(void* p) {
    if (p) --arrays;
    std::free(p);
}
void* NiMemObject::operator new(size_t n) {
    assert(n == 0x20 || n == 0x34 || n == 0x44);
    ++live[n];
    auto* data = std::malloc(n);
    std::memset(data, 0xCD, n);
    return data;
}
void NiMemObject::operator delete(void* p, size_t n) {
    assert(live[n] > 0);
    --live[n];
    std::free(p);
}
static void* deviceSlots[27];
static void* vbSlots[3];
struct Device { void** table = deviceSlots; } device;
struct Buffer { void** table = vbSlots; };
static ULONG __stdcall add(Device* d) { assert(d == &device); return ++refs; }
static ULONG __stdcall release(Device* d) { assert(d == &device && refs > 0); return --refs; }
static ULONG __stdcall releaseVB(Buffer* b) {
    assert(refs > 0 && buffers > 0);
    --buffers;
    delete b;
    return 0;
}
static HRESULT __stdcall create(Device* d, unsigned n, unsigned usage, unsigned fvf,
                                D3DPOOL pool, IDirect3DVertexBuffer9** out, HANDLE* share) {
    assert(d == &device && refs && !share);
    if (reject) return E_FAIL;
    lastBytes=n; lastUsage=usage; lastFVF=fvf; lastPool=pool;
    *out = reinterpret_cast<IDirect3DVertexBuffer9*>(new Buffer);
    ++buffers;
    return S_OK;
}

struct WordTable : FnvWordMap {
    Node* table[2]{};
    Node nodes[2]{};
    WordTable() { buckets = table; size = 2; elementCount = 0; }
    void Reserved0() override { assert(false); }
    unsigned BucketIndex(unsigned k) override { return k % size; }
    bool EqualKey(unsigned a, unsigned b) override { return a == b; }
    void Initialize(Node* n, unsigned key, void* v) override { n->key = key; n->value = v; }
    void Reserved4() override { assert(false); }
    Node* AllocateNode() override { assert(elementCount < 2); return &nodes[elementCount]; }
};

int main() {
    WordTable table;
    table.InsertOrUpdate(5, &device);
    table.InsertOrUpdate(7, &table);
    table.InsertOrUpdate(5, nullptr);
    assert(table.elementCount == 2 && table.buckets[1]->value == &table);
    assert(table.buckets[1]->next->key == 5 && !table.buckets[1]->next->value);
    deviceSlots[1] = reinterpret_cast<void*>(&add);
    deviceSlots[2] = reinterpret_cast<void*>(&release);
    deviceSlots[26] = reinterpret_cast<void*>(&create);
    vbSlots[2] = reinterpret_cast<void*>(&releaseVB);
    auto* d = reinterpret_cast<IDirect3DDevice9*>(&device);
    {
        NiStaticGeometryGroup group;
        auto& m = group.m_kSets;
        assert(m.m_uiHashSize == 37 && m.m_kItemCount.m_uiCount == 0);
        auto* s = NiVBSet::Create(512, d, 77, 0, 8);
        m.SetAt(1, s);
        assert(s->m_uiIndex == 8 && s->m_uiThreshold == 128 && refs == 1);
        reject = true;
        assert(!s->AllocateChip(1,false) && !buffers && !freeBlocks && !freeChips);
        reject = false;
        auto* a = s->AllocateChip(80,false);
        auto* b = s->AllocateChip(128,false);
        auto* c = s->AllocateChip(24,false);
        auto* block = a->m_pkBlock;
        assert(buffers == 1 && lastBytes == 512 && lastUsage == 8 && lastFVF == 77 && lastPool == 1);
        assert(live[0x20] == 32 && live[0x44] == 32 && refs == 1);
        assert(!a->m_uiOffset && b->m_uiOffset == 80 && c->m_uiOffset == 208);
        assert(a->m_pkVB == c->m_pkVB && c->m_pkVB == block->m_pkVB);
        assert(!block->AllocateChip(281));
        s->FreeChip(0,1);
        assert(block->m_uiFree == 408 && block->m_uiTail == 280 && block->m_uiEnd == 232);
        s->FreeChip(0,2);
        assert(block->m_uiFree == 432 && block->m_uiTail == 432 && block->m_uiEnd == 80);
        auto* slots = block->m_apkChips.m_pBase;
        auto* again = s->AllocateChip(304,false);
        assert(again == c && again->m_uiIndex == 1 && again->m_uiOffset == 80);
        assert(block->m_uiTail == 128 && !s->m_pkFirst);
        s->FreeChip(0,1);
        s->FreeChip(0,0);
        assert(!buffers && !s->m_pkFirst && freeBlocks == block);
        assert(block->m_apkChips.m_pBase == slots && !block->m_apkChips.m_usSize);
        a = s->AllocateChip(30,false);
        assert(a->m_pkBlock == block && block->m_apkChips.m_pBase == slots);
        b = s->AllocateChip(30,true);
        assert(b->m_pkBlock != block && buffers == 2);
        assert(s->m_pkFirst == block && block->m_pkNextBlock == b->m_pkBlock);
        c = s->AllocateChip(31,false);
        assert(c->m_pkBlock == block && c->m_uiOffset == 30);
        s->FreeChip(0,1);
        s->FreeChip(0,0);
        s->FreeChip(1,0);
        DAT_0126f0d0 = true;
        auto* t = NiVBSet::Create(512,d,17,0x90000000u,0);
        m.SetAt(38,t);
        NiVBSet* found = nullptr;
        assert(m.GetAt(38,found) && found == t && m.GetAt(1,found) && found == s);
        for (unsigned i=0; i<33; ++i) assert(t->AllocateChip(20,true)->m_pkBlock->m_uiIndex == i);
        assert(lastBytes == 20 && lastUsage == 24 && lastFVF == 17 && !lastPool);
        assert(buffers == 33 && live[0x20] == 64 && live[0x44] == 64);
        for (unsigned i=0; i<33; ++i) t->FreeChip(i,0);
        assert(!buffers && refs == 2);
        // A block without chips is still owned by its set at destruction.
        assert(t->CreateBlock(4) && buffers == 1);
        group.Purge();
        assert(!m.m_kItemCount.m_uiCount && !buffers && !refs);
        assert(!live[0x34] && live[0x44] == 64 && live[0x20] == 64);
    }
    NiVBSet_DeleteBlocks();
    NiVBSet_DeleteBlocks();
    assert(!freeBlocks && !freeChips && !live[0x20] && !live[0x44] && !arrays);
}
'''


if __name__ == '__main__':
    run()
