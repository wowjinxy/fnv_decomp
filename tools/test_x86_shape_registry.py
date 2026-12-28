"""Win32 DDFCD0, DDFBC0, DE10E0: registration order and storage lifetime."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_shape_registry import STAGING, DEBUG, RAW


def run():
    raw, register, cleanup = map(source, (RAW, STAGING, DEBUG))
    memory = (ROOT / 'tools/x64/fnv_native_havok_memory.cpp').read_text()
    i = cleanup.index('S_00ddfcd0_Obj::~S_00ddfcd0_Obj()')
    check('shape_registry', '\n'.join([
        '#include <algorithm>\n#include <cassert>\n#include <cstdlib>\n#include <stdexcept>',
        raw[:raw.index('// If m_pConvex is null')],
        method(register, '// @fnv 0x00ddfbc0'),
        cleanup[i:cleanup.index('extern float DAT_01017d00;', i)],
        'static thread_local hkMemoryRouter* threadRouter = nullptr;',
        memory[memory.index('hkMemoryAllocator::~hkMemoryAllocator()'):memory.index('// 0x00C85730/50/60')],
        TEST,
    ]))


TEST = r'''
void hkReferencedObject::operator delete(void*) { abort(); }
const hkClass* hkReferencedObject::getClassType() const { return nullptr; }
void hkReferencedObject::calcContentStatistics(hkStatisticsCollector*, const hkClass*) const { abort(); }
struct Heap : hkMemoryAllocator {
    int live = 0, releases = 0, sizes[8]{};
    void* blockAlloc(int n) override {
        assert(n==20 || n==8 || n==16 || n==32);
        ++live;
        return malloc(n);
    }
    void blockFree(void* p,int n) override {
        assert(live && p);
        --live;
        sizes[releases++] = n;
        free(p);
    }
    void getMemoryStatistics(MemoryStatistics&) override { abort(); }
    int getAllocatedSize(const void*,int) override { abort(); }
};
int main() {
    Heap heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    auto* base = hkpUserShapeDisplayBuildercreate();
    auto* registry = static_cast<hkOwnerDDFB*>(base);
    auto& list = registry->pairs;
    assert(base->m_memSizeAndFlags == 20 && base->m_referenceCount == 1);
    assert(!list.m_data && !list.m_iElementCount && list.m_iCapacityState == int(0x80000000u));
    int keys[3]{}, objects[4]{};
    for(int i=0;i<3;++i) {
        registry->AddPairIfKeyAbsent(objects+i, keys+i);
        auto* data = list.m_data;
        registry->AddPairIfKeyAbsent(objects+3, keys+i);
        assert(data == list.m_data && list.m_iElementCount == i+1);
        for (int j=0;j<=i;++j)
            assert(list[j].object == objects+j && list[j].key == keys+j);
    }
    assert(heap.live == 2 && heap.releases == 2 && list.getCapacity() == 4);
    delete base;
    assert(!heap.live && heap.releases == 4 && heap.sizes[2] == 32 && heap.sizes[3] == 20);
    hkPairDDFB borrowed[1]{};
    auto* second = static_cast<hkOwnerDDFB*>(hkpUserShapeDisplayBuildercreate());
    second->pairs.m_iCapacityState = int(0x80000001u);
    second->pairs.m_data = borrowed;
    second->AddPairIfKeyAbsent(objects, nullptr);
    auto* entry = reinterpret_cast<FUN_00de10e0_cls*>(second);
    assert(entry->FUN_00de10e0(0) == entry);
    assert(borrowed[0].object == objects && heap.live == 1 && heap.releases == 4);
    heap.blockFree(entry,20);
    auto* last = reinterpret_cast<FUN_00de10e0_cls*>(hkpUserShapeDisplayBuildercreate());
    assert(last->FUN_00de10e0(1) == last && heap.releases == 6 && !heap.live);
    hkMemoryRouter::replaceInstance(nullptr);
}
'''

if __name__ == '__main__':
    run()
