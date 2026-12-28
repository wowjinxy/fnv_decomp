"""Win32 hkpShapeDisplayViewer: world, property and geometry ownership."""
from x86_doors import block, edit

SHAPE = 'src/havok/physics/utilities/visualdebugger/viewer/collide/hkpshapedisplayviewer.cpp'
RADIUS = SHAPE.replace('shapedisplay', 'convexradius')

WORLD = '''
#include "fnv_win32_viewer_worlds.h"
using FnvPhysics::ViewerWorlds;
'''


def shape_worlds(text):
    text = block(text, 'struct FUN_00d65970_stub\n', 'struct S_00c6d840_Pair', WORLD + '''
static void removeShapeWorld(void*, int);
struct FUN_00d65f70_class { void ProcessEntries_00d65f70(); };
// @fnv 0x00d65f70
void FUN_00d65f70_class::ProcessEntries_00d65f70() {
    reinterpret_cast<ViewerWorlds*>(reinterpret_cast<char*>(this) - 8)->init();
}

''')
    text = block(text, 'struct Target\n', '// @fnv 0x00d661d0', '''
struct Adjustor { void ForwardCall_00d65fb0(hkpWorld*); };
// @fnv 0x00d65fb0
void Adjustor::ForwardCall_00d65fb0(hkpWorld* world) {
    reinterpret_cast<ViewerWorlds*>(reinterpret_cast<char*>(this) - 0x20)->add(world);
}

''')
    text = edit(text, '    void hkpShapeDisplayViewer_removeWorld(int i);\n    void FUN_00ddcc60();',
                '    void FUN_00ddcc60();')
    text = edit(text, '        hkpShapeDisplayViewer_removeWorld(i);', '        removeShapeWorld(this, i);')
    text = block(text, 'struct OwnerObject\n', 'struct FUN_00d66160_cls\n', '')
    text = edit(text, 'OwnerObject* pOwner = (OwnerObject*)((char*)this - 0x20);',
                'auto* pOwner = reinterpret_cast<char*>(this) - 0x20;')
    text = edit(text, 'pOwner->hkpShapeDisplayViewer_removeWorld(result);', 'removeShapeWorld(pOwner, result);')
    text = block(text, 'template <class T, class Allocator> __forceinline hkArray<T, Allocator>::~hkArray()',
                 'extern "C" void _ReadWriteBarrier(void);', '')
    if not text.rstrip().endswith('vfn1(e->items.m_data[j]);\n    }\n}'):
        raise ValueError('Review the end of D65970 before replacing it')
    return text[:text.index('struct S_00d65970_Item;')] + '''
static_assert(offsetof(fnv_00d65750::Shell, m_pTable) == 0x30);
static_assert(offsetof(fnv_00d65750::Shell, m_pListener) == 0x18);
// @fnv 0x00d65fc0
static void removeShapeWorld(void* viewer, int index) {
    static_cast<ViewerWorlds*>(viewer)->remove(index, [viewer](int i) {
        static_cast<fnv_00d65750::Shell*>(viewer)->hkpShapeDisplayViewer_removeAllGeometries(i);
    });
}
'''

def radius_worlds(text):
    text = block(text, 'struct D68FC0World\n', '// @fnv 0x00d69180', WORLD + '''
static void removeRadiusWorld(void*, int);
struct D68FC0Listener { void ProcessEntries_00d68fc0(); };
// @fnv 0x00d68fc0
void D68FC0Listener::ProcessEntries_00d68fc0() {
    reinterpret_cast<ViewerWorlds*>(reinterpret_cast<char*>(this) - 8)->init();
}
struct Outer { void HkpConvexRadiusViewer_addWorld_Thunk(hkpWorld*); };
// @fnv 0x00d69000
void Outer::HkpConvexRadiusViewer_addWorld_Thunk(hkpWorld* world) {
    reinterpret_cast<ViewerWorlds*>(reinterpret_cast<char*>(this) - 0x20)->add(world);
}
struct Sub { void UpdateFields_00d69160(int); };
// @fnv 0x00d69160
void Sub::UpdateFields_00d69160(int value) {
    auto* viewer = reinterpret_cast<char*>(this) - 0x20;
    int result = reinterpret_cast<FUN_00d68a70_class*>(viewer)->FindKeyIndex(value);
    if (result >= 0) removeRadiusWorld(viewer, result);
}

''')
    text = block(text, 'struct SubObj\n', 'static void* DAT_01269018;', '')
    text = block(text, 'inline hkMemoryAllocator& getMemory_d65f()', 'extern "C" void _ReadWriteBarrier(void);', '')
    text = block(text, 'struct FUN_00d68aa0_owner\n', 'extern void* hkpConvexRadiusViewer_m_tag;', '')
    text = edit(text, '((FUN_00d68aa0_owner*)((char*)this - 0x28))->FindKeyIndex(entity->m_08);',
                'reinterpret_cast<FUN_00d68a70_class*>((char*)this - 0x28)->FindKeyIndex(int(entity->m_08));')
    text = edit(text, '    int FindKeyIndex(int key) throw();\n', '')
    text = edit(text, 'int idx = FindKeyIndex(entity->unk08);',
                'int idx = reinterpret_cast<FUN_00d68a70_class*>(this)->FindKeyIndex(entity->unk08);')
    return edit(text, '''static_assert(offsetof(Phantom_d65f, m_kNodeCollection) == 0x30);
static void removeRadiusWorld(void* viewer, int i) {
    static_cast<Phantom_d65f*>(viewer)->hkpConvexRadiusViewer_removeWorld(i);
}''', '''static_assert(offsetof(FUN_00d68b20_cls, m_30) == 0x30);
static_assert(offsetof(FUN_00d68b20_cls, m_18) == 0x18);
// @fnv 0x00d69010
static void removeRadiusWorld(void* viewer, int index) {
    static_cast<ViewerWorlds*>(viewer)->remove(index, [viewer](int i) {
        static_cast<FUN_00d68b20_cls*>(viewer)->hkpConvexRadiusViewer_removeAllGeometries(i);
    });
}''')


MAPS = '''
    FUN_00cb18f0_t geometry;
    FUN_00cb18f0_t users;
'''
RELEASE = '''        auto& map = self->users;
        FUN_00cb1930_t view{reinterpret_cast<int*>(map.m_uiStandInValue),
                            map.m_iValueAfterStandIn, map.m_iPairCount};
        unsigned count = static_cast<unsigned>(view.LookupHashEntry(iResult, 0)) - 1;
        if (count == 0) {
            self->geometry.hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_remove(iResult);
            map.hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_remove(iResult);
        } else {
            map.insert(hkMemoryRouter::getInstance().heap(), iResult, static_cast<int>(count));
        }
'''
CHECKS = '''
static_assert(sizeof(DisplayPrimary) == 0x28);
static_assert(offsetof(DisplayPrimary, m_display) == 0x18);
static_assert(offsetof(AudioNodeSub, geometry) == 0x14 && offsetof(AudioNodeSub, users) == 0x20);
static_assert(offsetof(AudioNodeSub, m_bPlayed) == 0x39);
static_assert(offsetof(AudioNodeSub, m_pItemLists) == 8);
static_assert(offsetof(AudioParam, m_i08) == 8 && offsetof(AudioParam, m_i10) == 0x10);
'''


def display(text, path):
    from x86_shape_owner import added, owner
    if path == SHAPE[:-4] + '_gs_ehsc_nogs_noehsc_variant.cpp':
        return added(text)
    if path == RADIUS:
        return radius_worlds(text)
    if path != SHAPE:
        return text
    text = '#include "fnv_win32_hk_sections.h"\n' + text
    text = edit(text, 'extern int g_D661D0Value;', '')
    text = edit(text, '    return g_D661D0Value;', '    return DAT_01268fe0;')
    text = edit(text, '    int FindItemIndex(int);\n', '')
    text = edit(text, 'int result = pOwner->FindItemIndex(arg);',
                'int result = reinterpret_cast<FUN_00d655e0_class*>(pOwner)->FindItemIndex(arg);')
    text = edit(text, '            return entity->getProperty(0x1134).m_ptr;', '''
            return reinterpret_cast<void*>(reinterpret_cast<S_00c6d840*>(entity)->FindEntry(0x1134, 0).m_kPointA);''')
    text = edit(text, '// @fnv 0x00d66180', '''static_assert(offsetof(D66180Entity, m_kProperties) == 0x78 && sizeof(D66180Property) == 16);
static_assert(offsetof(S_00c6d840, m_entries) == 0x78 && sizeof(S_00c6d840_Entry) == 16);
static_assert(offsetof(S_00c6d840_Entry, m_uiFilterValue) == 8);
static_assert(offsetof(FUN_00d655e0_class, items30) == 0x30);
// @fnv 0x00d66180''')
    text = edit(text, 'virtual void FUN_v5(void* a, void* b, int c);',
                'virtual void FUN_v5(void* a, int tag, int c);')
    text = block(text, 'struct Singleton\n', 'struct Shell\n', '')
    text = edit(text, 'g_01268fe0, *(int*)nItem', 'DAT_01268fe0, *(int*)nItem')
    text = block(text, '    Singleton* holder = hkMemoryRouter_getInstance();',
                 '    int iCapacity = arr->', '    auto& allocator = hkMemoryRouter::getInstance().heap();\n')
    text = edit(text, 'hkArrayUtil__reserve(pContext, arr,', 'hkArrayUtil::_reserve(allocator, arr,')
    text = block(text, '// The channel that owns a playback buffer.', 'struct AudioItemList\n', '')
    text = block(text, '    AudioChannel m_channel;\n', '    int unk2c;\n', MAPS)
    text = block(text, 'struct FUN_00d655e0_Q :', '// @fnv 0x00d65640', CHECKS)
    text = edit(text, 'FUN_00d655e0_Q*', 'FUN_00d655e0_class*', 2)
    text = block(text, '        int iCount = self->m_buffer.LookupHashEntry', '    }\n\n    int i = pItems->find', RELEASE)
    return owner(shape_worlds(text))
