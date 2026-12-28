"""Win32 shape viewer entity removal using live pointer map operations."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x64_hk_pack import POINTER_MAP
from x86_shape_display import SHAPE


def run():
    text, ptr = source(SHAPE), source(POINTER_MAP)

    def part(begin, end):
        start = text.index(begin)
        return text[start:text.index(end, start)]

    code = '\n'.join([
        method(ptr, 'int FUN_00cb1930_t::LookupHashEntry'),
        method(ptr, 'int FUN_00cb18f0_t::FindSlot'),
        method(ptr, 'int __thiscall FUN_00cb18f0_t::hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_remove'),
        part('struct S_00c6d840_Pair', 'struct FUN_00d653e0_cls'),
        part('struct FUN_00d655e0_Item', '#include "fnv_win32_shape_viewer.inl"'),
        part('struct D66180PropertyValue', 'struct SpawnSub\n'),
        method(text, 'inline void memCpy4_d65f'),
        method(text, 'static inline bool HasProperty('),
        method(text, 'static int _getProxyShape('),
        part('struct AudioVoiceHost\n', 'static_assert(offsetof(fnv_00d65750::Shell,'),
        method(text, 'int __cdecl Hkpshapedisplayviewer_GetD661D0Value()')
    ])
    check('display', PREFIX + code + TEST)


PREFIX = r'''
#include <cassert>
#include <intrin.h>
#include <cstdlib>
#include "fnv_win32_hk_sections.h"
#include "fnv_win32_hk_ptr_insert.inl"
// Preallocated tables must not grow or free storage during these removals.
hkMemoryAllocator::~hkMemoryAllocator() {}
void* hkMemoryAllocator::bufAlloc(int&) { abort(); }
void hkMemoryAllocator::bufFree(void*,int) { abort(); }
void* hkMemoryAllocator::bufRealloc(void*,int,int&) { abort(); }
void hkMemoryAllocator::blockAllocBatch(void**,int,int) { abort(); }
void hkMemoryAllocator::blockFreeBatch(void**,int,int) { abort(); }
bool hkMemoryAllocator::canAllocSingleBlock(int) { abort(); }
bool hkMemoryAllocator::canAllocTotal(int) { abort(); }
void hkMemoryAllocator::resetPeakMemoryStatistics() { abort(); }
struct CheckedHeap : hkMemoryAllocator {
    void* blockAlloc(int) override { abort(); }
    void blockFree(void*,int) override { abort(); }
    void getMemoryStatistics(MemoryStatistics&) override { abort(); }
    int getAllocatedSize(const void*,int) override { abort(); }
};
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { static hkMemoryRouter router; return router; }
    hkMemoryAllocator& heap() { static CheckedHeap checked; return checked; }
};
int DAT_01268fe0 = 42;
'''

TEST = r'''
void AudioVoiceHost::v00() { abort(); }
void AudioVoiceHost::v04() { abort(); }
void AudioVoiceHost::v08() { abort(); }
void AudioVoiceHost::v0c() { abort(); }
void AudioVoiceHost::v10() { abort(); }
static int calls;
void AudioVoiceHost::v14(int key, int tag, int shape) {
    assert(key==91 && tag==42 && shape==0x200);
    ++calls;
}
int main() {
    DisplayOuter viewer{};
    AudioVoiceHost display;
    viewer.m_display=&display;
    viewer.m_bPlayed=1;
    assert(Hkpshapedisplayviewer_GetD661D0Value()==42);
    int keys[]={91,97,101};
    AudioItemList world{21,keys,3};
    AudioItemList* worlds[]={&world};
    viewer.m_pItemLists=worlds;
    viewer.AudioNodeSub::unk0c=1; // complete viewer +34h: world count
    D66180Entity obj{};
    assert(GetProperty1134(&obj)==&obj.unk10);
    D66180Property props[]={{0x1134,0,91,0},{0x1134,0,92,0},{0x1135,0,0x200,0}};
    obj.m_kProperties=props; obj.m_iPropertyCount=3;
    assert(int(GetProperty1134(&obj))==91);
    int geom[16]={},users[16]={};
    for (int i=0;i<16;i+=2) geom[i]=users[i]=-1;
    viewer.geometry={int(geom),0,7};
    viewer.users={int(users),0,7};
    auto& heap=hkMemoryRouter::getInstance().heap();
    viewer.geometry.insert(heap,0x200,13);
    viewer.users.insert(heap,0x200,2);
    auto remove=[&]() { viewer.hkpShapeDisplayViewer_entityRemovedCallback(reinterpret_cast<AudioParam*>(&obj)); };
    remove();
    assert(!calls && world.m_iArrayLength==3);
    obj.unk08=21;
    remove();
    assert(calls==1 && world.m_iArrayLength==2 && keys[0]==101);
    assert(viewer.users.valueAt(viewer.users.FindSlot(0x200))==1);
    assert(viewer.geometry.valueAt(viewer.geometry.FindSlot(0x200))==13);
    remove();
    assert(calls==2 && world.m_iArrayLength==2);
    assert(viewer.geometry.FindSlot(0x200)==8 && viewer.users.FindSlot(0x200)==8);
}
'''

if __name__ == '__main__':
    run()
