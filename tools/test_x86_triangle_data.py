"""Win32 triangle stream: grow and reuse shared normals; verify both heap paths."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_triangle_data import SHAPE, STORAGE, UNIT


def run():
    shape = source(SHAPE)
    implementation = source(UNIT)
    assert 's_SNAMemBlocks' not in source(STORAGE)
    check('triangle_storage', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <cstdlib>
#include <vector>
#include "MemoryManagerGlobals.h"
#include "fnv_native_allocator.h"
MemoryManager g_memoryManager{};
MemoryManager::ThreadScrapHeapMap::~ThreadScrapHeapMap() = default;
MemoryManager::~MemoryManager() = default;
struct Allocation { void* pointer; bool ni; };
static Allocation allocs[12];
static int nextId, freed[12], calls;
void* reserve(unsigned bytes, bool ni) {
    void* p = std::malloc(bytes);
    assert(p && nextId < 11);
    std::memset(p, 0xAB, bytes);
    allocs[++nextId] = {p, ni};
    return p;
}
void release(void* p, bool ni) {
    if (!p) { assert(!ni); freed[calls++] = 0; return; }
    for (int i = 1; i <= nextId; ++i) {
        if (allocs[i].pointer != p) continue;
        assert(allocs[i].ni == ni);
        allocs[i].pointer = nullptr;
        freed[calls++] = i;
        std::free(p);
        return;
    }
    assert(false);
}
void* MemoryManager::Allocate(unsigned bytes) { return reserve(bytes, false); }
void MemoryManager::Deallocate(void* p) { ::release(p, false); }
void* _NiMalloc_00aa1070(unsigned bytes) { return reserve(bytes, true); }
void _NiFree_00aa10f0(void* p) { release(p, true); }
class NiBinaryStream {
public:
    std::vector<unsigned char> data;
    unsigned pos = 0;
    void BinaryWrite(const void* p, unsigned n, unsigned) {
        auto b = static_cast<const unsigned char*>(p);
        data.insert(data.end(), b, b+n);
    }
    void BinaryRead(void* p, unsigned n, unsigned*, unsigned) {
        assert(pos+n <= data.size());
        std::memcpy(p, data.data()+pos, n);
        pos += n;
    }
};
struct NiStream {
    NiBinaryStream *m_pkIstr, *m_pkOstr;
    unsigned m_uiNifFileVersion = 0x0A000111;
};
''', source(STORAGE), implementation[implementation.index('#include "MemoryManagerGlobals.h"'):],
        r'''
struct NiTriBasedGeomData {
    void LoadBinary(NiStream&) {}
    void SaveBinary(NiStream&) {}
};
struct NiTriShapeData : NiTriBasedGeomData {
    unsigned m_uiTriListLength = 0;
    unsigned short* m_pusTriList = nullptr;
    NiTriShapeData__SharedNormalArray* m_pkSharedNormals = nullptr;
    unsigned short m_usSharedNormalsArraySize = 0;
    NiTriShapeData__SNAMemBlock* m_pkSNAMemoryBlocks = nullptr;
    ~NiTriShapeData();
    void LoadBinary(NiStream&);
    void SaveBinary(NiStream&);
};
''',
        method(shape, 'NiTriShapeData::~NiTriShapeData()'),
        shape[shape.index('template <class T> inline void SaveBinS'):shape.index('void NiTriShapeData::LoadBinary(')],
        method(shape, 'void NiTriShapeData::LoadBinary('), r'''
int main() {
    NiBinaryStream in, out;
    NiStream stream{ &in, &out };
    in.data = { 3,0,0,0, 1, 0,0,1,0,2,0, 4,0,
                3,0, 1,0,2,0,3,0, 2,0, 3,0,1,0, 0,0, 1,0, 2,0 };
    {
        NiTriShapeData data;
        data.LoadBinary(stream);
        assert(in.pos == in.data.size() && nextId == 6);
        auto rows = data.m_pkSharedNormals;
        auto head = data.m_pkSNAMemoryBlocks;
        assert(head->m_uiIndexCapacity == 8 && head->m_pkNext->m_uiIndexCapacity == 4);
        assert(rows[0].m_pusNormalIndices == head->m_pkNext->m_pIndices);
        assert(rows[1].m_pusNormalIndices == head->m_pIndices);
        assert(!rows[2].m_usNormalCount && !rows[2].m_pusNormalIndices);
        assert(rows[3].m_pusNormalIndices == head->m_pIndices+2);
        data.SaveBinary(stream);
        assert(in.data == out.data);
    }
    int sequence[] = { 1, 6, 4, 3, 5, 2 };
    assert(calls == 6 && !std::memcmp(sequence, freed, sizeof(sequence)));
    { NiTriShapeData empty; }
    assert(calls == 7 && !freed[6]);
}
''']))


if __name__ == '__main__':
    run()
