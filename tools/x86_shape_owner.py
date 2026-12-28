"""Native Win32 shape viewer and its callbacks in both compiler units."""
from x86_doors import block, edit


def added(text):
    text = block(text, '__forceinline hkMemoryRouter& s65Router()', 'struct S65_Pair\n', '''
#include "fnv_win32_shape_viewer.h"
#include "fnv_win32_hk_sections.h"
__forceinline hkMemoryAllocator& s65Heap() { return hkMemoryRouter::getInstance().heap(); }
''')
    text = edit(text, '    S65_Pair FindEntry(int key, int unused);\n', '')
    text = edit(text, 'return FindEntry(key, 0).pointer();',
                'return reinterpret_cast<void*>(FindEntry(key, 0).m_kPointA);')
    text = edit(text, 'return FindEntry(key, 0).integer();', 'return FindEntry(key, 0).m_kPointA;')
    text = block(text, 'struct S65_Map\n', 'struct S65_Ref\n', '''
struct S65_Map : FUN_00cb18f0_t {
    unsigned int LookupHashEntry(void* key, int fallback) {
        FUN_00cb1930_t view{reinterpret_cast<int*>(m_uiStandInValue), m_iValueAfterStandIn, m_iPairCount};
        return view.LookupHashEntry(int(key), fallback);
    }
    void insert(void* key, int value) { FUN_00cb18f0_t::insert(s65Heap(), int(key), value); }
};
''')
    text = edit(text, 'sub2c.hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_insert('
                'reinterpret_cast<hkMemoryAllocator*>(s65Router().m_heap), key, 1);', 'sub2c.insert(key, 1);')
    text = edit(text, '    hkMemoryRouter* heap = (hkMemoryRouter*)hkMemoryRouter_getInstance();',
                '    auto& heap = s65Heap();')
    text = edit(text, 'ResizeAudioStream(heap->m_heap, arr, 4);', 'hkArrayUtil::_reserveMore(heap, arr, 4);')
    text = edit(text, 'int idx = FindItemIndex(entity->unk08);',
                'int idx = reinterpret_cast<FUN_00d655e0_class*>(this)->FindItemIndex(entity->unk08);')
    return text + '''
static_assert(offsetof(S65_Self, host) == 0x18 && offsetof(S65_Self, m_items) == 0x30);
static_assert(offsetof(S65_Self, sub14) == 0x3c && offsetof(S65_Self, sub2c) == 0x54);
static_assert(offsetof(S65_Self, f48) == 0x70 && sizeof(S65_Self) == 0x74);
static_assert(offsetof(S65_Param, motionType) == 0xe8 && offsetof(S65_Param, transform) == 0xf0);
void hkpShapeDisplayViewer::EntityAddedCallback(hkpEntity* entity) {
    reinterpret_cast<S65_Self*>(this)->S65_Self::hkpShapeDisplayViewer_entityAddedCallback(
        reinterpret_cast<S65_Param*>(entity));
}
'''


def owner(text):
    text = block(text, 'struct Allocator\n', 'struct Adjustor {',
                 '#include "fnv_win32_shape_viewer.inl"\n\n')
    text = block(text, 'extern int vftbl_010d1b04;', 'struct FUN_00d66160_cls\n', '')
    text = block(text, 'struct ShapeList\n', 'inline void memCpy4_d65f(', '')
    text = block(text, 'struct D661E0Primary\n', 'struct OutVec\n', '')
    text = edit(text, '(hkMemoryRouter*)hkMemoryRouter_getInstance()', '&hkMemoryRouter::getInstance()', 2)
    # D64650 uses the same two registration targets, but assumes a fixed
    # island is present. Keep its own traversal and its unguarded final read.
    text = edit(text, '''        Allocator* alloc = reinterpret_cast<Allocator*>(holder->m_heap);
        return alloc->allocate(size);''', '        return holder->heap().blockAlloc(size);')
    text = edit(text, 'world->hkpWorld_addEntityListener(pSubA);',
                'FnvWorld::addEntityListener(reinterpret_cast<hkpWorld*>(world), pSubA);')
    text = edit(text, 'world->hkpWorld_addWorldPostSimulationListener(pSubB);',
                'FnvPhysics::attach(reinterpret_cast<hkpWorld*>(world), '
                'static_cast<hkpWorldPostSimulationListener*>(pSubB));')
    text = edit(text, '// @fnv 0x00d64650', '''static_assert(sizeof(PendingNode) == 16);
static_assert(offsetof(FUN_00d64650_cls, m_28) == 0x28 && offsetof(FUN_00d64650_cls, m_2c) == 0x2c);
// @fnv 0x00d64650''')
    return text + '''
// Bridge from the actual listener subobjects to the existing PC routines.
void hkpShapeDisplayViewer::init() {
    reinterpret_cast<FUN_00d65f70_class*>(static_cast<hkProcess*>(this))->ProcessEntries_00d65f70();
}
void hkpShapeDisplayViewer::WorldAddedCallback(hkpWorld* world) {
    auto* view = static_cast<hkpPhysicsContextWorldListener*>(this);
    reinterpret_cast<Adjustor*>(view)->ForwardCall_00d65fb0(world);
}
void hkpShapeDisplayViewer::WorldRemovedCallback(hkpWorld* world) {
    auto* view = static_cast<hkpPhysicsContextWorldListener*>(this);
    reinterpret_cast<FUN_00d66160_cls*>(view)->UpdateFields_00d66160(int(world));
}
void hkpShapeDisplayViewer::EntityRemovedCallback(hkpEntity* entity) {
    auto* listener = reinterpret_cast<AudioNodeSub*>(static_cast<hkpEntityListener*>(this));
    listener->hkpShapeDisplayViewer_entityRemovedCallback(reinterpret_cast<AudioParam*>(entity));
}
void hkpShapeDisplayViewer::postSimulationCallback(hkpWorld* world) {
    auto* post = static_cast<hkpWorldPostSimulationListener*>(this);
    reinterpret_cast<TtShapeDisplayInner*>(post)->hkpShapeDisplayViewer_postSimulationCallback(int(world));
}
void hkpShapeDisplayViewer::EntityRemovalCallback(hkpEntity* entity) {
    // D65610 is the inactive-entity movement slot on the post-simulation
    // listener. D65610Self's secondary base is 18h into its own view.
    auto* post = static_cast<hkpWorldPostSimulationListener*>(this);
    auto* inner = reinterpret_cast<D65610Sec*>(post);
    static_cast<D65610Self*>(inner)->D65610Self::hkpShapeDisplayViewer_inactiveEntityMovedCallback(
        reinterpret_cast<D66180Entity*>(entity));
}
void hkpShapeDisplayViewer::synchronizeTransforms(hkpWorld* world) {
    synchronizeDisplay(m_displayHandler, world);
}
void hkpShapeDisplayViewer::synchronizeDisplay(int handler, hkpWorld* world) {
    static_assert(offsetof(S00d653f0_Obj, m_68) == 0x68);
    reinterpret_cast<S00d653f0_Obj*>(this)->hkpShapeDisplayViewer_synchronizeTransforms_00d653f0(
        reinterpret_cast<Visitor*>(handler), reinterpret_cast<Node*>(world));
}
'''
