#include <cassert>
#include <cstring>
#include <initializer_list>
#include <fnv_native_havok_memory.h>
#include <fnv_native_havok_services.h>
#include <hkMemoryRouter.h>
#include <fnv_win32_hk_atom_copy.inl>
#include <expand.inl>

struct Heap : bhkMemoryAllocator {
    void* live[2]{};
    int sizes[2]{};
    int freed = 0;
    void* blockAlloc(int bytes) override {
        int slot = live[0] ? 1 : 0;
        assert(!live[slot]);
        sizes[slot] = bytes;
        return live[slot] = std::memset(bhkMemoryAllocator::blockAlloc(bytes), 0xcd, bytes);
    }
    void blockFree(void* p, int bytes) override {
        int slot = live[0] == p ? 0 : 1;
        assert(p && live[slot] == p && bytes == sizes[slot]);
        live[slot] = nullptr;
        ++freed;
        bhkMemoryAllocator::blockFree(p, bytes);
    }
};

int main()
{
    hkMemoryRouter router;
    Heap heap;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    int previous = 0;
    for (int n : {16,32,48,64,96,128,160,192,256,320,512,640,1024,2048,4096,8192}) {
        assert(RoundUpToBucketSize(previous + 1) == n && RoundUpToBucketSize(n) == n);
        previous = n;
    }
    assert(RoundUpToBucketSize(8193) == 8193);
    auto* a = hkpSimpleContactConstraintAtomUtil_allocateAtom(1, 1, 2, 6);
    assert(heap.sizes[0] == 128 && a->m_sizeOfAllAtoms == 112 && a->m_type == 0x16);
    assert(a->m_numContactPoints == 0 && a->m_numReservedContactPoints == 1);
    assert(a->m_numUserDatasForBodyA == 1 && a->m_numUserDatasForBodyB == 2);
    assert(a->m_contactPointPropertiesStriding == 32 && a->m_maxNumContactPoints == 6);
    assert(a->unk0B == 0xcd && a->unk0E == 0xcdcd && a->unk12 == 3 && !a->m_info);
    for (int i = 20; i < 48; ++i) assert(reinterpret_cast<unsigned char*>(a)[i] == 0);

    hkBool changed(false);
    assert(hkpSimpleContactConstraintAtomUtil_expandOne(a, &changed) == a && !changed);
    auto* raw = reinterpret_cast<unsigned char*>(a);
    for (int i = 80; i < 112; ++i) assert(raw[i] == 0);
    std::memset(raw + 16, 0x51, 96);
    auto* b = hkpSimpleContactConstraintAtomUtil_expandOne(a, &changed);
    assert(changed && heap.freed == 1 && b->m_numReservedContactPoints == 4 && b->m_numContactPoints == 2);
    raw = reinterpret_cast<unsigned char*>(b);
    for (int i = 0; i < 32; ++i) {
        assert(raw[16+i] == 0x51 && raw[48+i] == 0x51 && raw[80+i] == 0xcd);
        assert(raw[176+i] == 0x51 && raw[208+i] == 0 && raw[240+i] == 0xcd);
    }
    std::memset(raw + 80, 0x61, 32);
    std::memset(raw + 208, 0x62, 32);
    changed = false;
    assert(ShrinkBlockIfSparse(b, 1, changed) == b && !changed);
    auto* c = ShrinkBlockIfSparse(b, 0, changed);
    assert(changed && heap.freed == 2 && c->m_numReservedContactPoints == 2 && c->m_numContactPoints == 2);
    raw = reinterpret_cast<unsigned char*>(c);
    for (int i = 0; i < 32; ++i) {
        assert(raw[48+i] == 0x51 && raw[80+i] == 0x61);
        assert(raw[112+i] == 0x51 && raw[144+i] == 0x62);
    }
    heap.blockFree(c, 192);
    assert(heap.freed == 3 && !heap.live[0] && !heap.live[1]);
    hkMemoryRouter::replaceInstance(nullptr);
}
