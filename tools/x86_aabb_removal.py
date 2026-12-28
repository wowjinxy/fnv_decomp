"""Win32 Havok tree removal: preserve object arguments on both listener views."""
from x86_doors import block, edit

TREE = 'src/havok/physics/dynamics/world/util/aabbtree/hkpaabbtreeworldmanager.cpp'
UPDATE = TREE[:-4] + '_ehsc_noehsc_variant.cpp'

INDEX = '''#include "fnv_win32_aabb_removal.h"
static_assert(offsetof(hkpCollidable, m_ownerOffset) == 0x10);
static_assert(offsetof(hkpWorldObject, m_kCollidable) == 0x10);
static_assert(offsetof(hkpWorldObject, m_treeData) == 0x88);

// @fnv 0x00d083e0
unsigned short __stdcall hkpAabbTreeWorldManager_getNodeIdx(const hkpCollidable* collidable)
{
    const auto* start = reinterpret_cast<const char*>(collidable);
    const auto* object = reinterpret_cast<const hkpWorldObject*>(start + collidable->m_ownerOffset);
    // CD2A00 reads a full word; the update and removal paths only use AX.
    return static_cast<unsigned short>(reinterpret_cast<uintptr_t>(object->m_treeData));
}

'''

VIEWS = '''
struct TreeEntityListener {
    void* table;
    void entityRemoved(hkpEntity*);
    void entityDeleted(hkpEntity*);
};
struct TreePhantomListener {
    void* table;
    void phantomRemoved(hkpWorldObject*);
};
'''

ENTRIES = '''
static_assert(offsetof(hkHandlerD085, tree) == 0x0c);
static_assert(offsetof(hkHandlerD085, entities) == 0x14);
static_assert(offsetof(hkHandlerD085, phantoms) == 0x18);
static_assert(offsetof(hkHandlerD085, m_enabled) == 0x24);
static_assert(offsetof(hkHandlerD085, m_kCollidables) == 0x44);

// @fnv 0x00d089c0
void TreeEntityListener::entityRemoved(hkpEntity* object)
{
    auto* owner = reinterpret_cast<hkHandlerD085*>(
        reinterpret_cast<char*>(this) - offsetof(hkHandlerD085, entities));
    owner->hkpAabbTreeWorldManager_removeObjectFromTree(object);
}
// @fnv 0x00d089d0
void TreeEntityListener::entityDeleted(hkpEntity* object)
{
    entityRemoved(object);
}
// @fnv 0x00d089e0
void TreePhantomListener::phantomRemoved(hkpWorldObject* object)
{
    auto* owner = reinterpret_cast<hkHandlerD085*>(
        reinterpret_cast<char*>(this) - offsetof(hkHandlerD085, phantoms));
    owner->hkpAabbTreeWorldManager_removeObjectFromTree(object);
}

'''


def aabb_removal(text, path):
    if path == UPDATE:
        return '#include "fnv_win32_aabb_removal.h"\n' + edit(
            text, '    unsigned short hkpAabbTreeWorldManager_getNodeIdx(hkpCollidable*);\n', '')
    if path != TREE:
        return text
    text = block(text, 'struct FUN_00cd2a00_class {', 'struct FUN_00d08a90_class {', INDEX)
    text = block(text, '// add ecx,-0x14; jmp FUN_00d08570 : override in Derived',
                 'struct FUN_00d0a1f0_Class {', '')
    text = edit(text, 'class hkHandlerD085 {', VIEWS + 'class hkHandlerD085 {')
    text = edit(text, '    hkBroadPhaseD085* m_pJobSemaphore;\n    int unk10[5];',
                '''    hkBroadPhaseD085* tree;
    int unk10;
    TreeEntityListener entities;
    TreePhantomListener phantoms;
    int unk1c[2];''')
    text = edit(text, 'm_pJobSemaphore->hkAabbTree_', 'tree->hkAabbTree_')
    text = edit(text, '    unsigned short hkpAabbTreeWorldManager_getNodeIdx(hkpCollidable* collidable);\n', '')
    text = edit(text, 'removeObjectFromTree(hkpEntity* object)', 'removeObjectFromTree(hkpWorldObject* object)', 2)
    text = edit(text, 'struct PlaceTagD088 {};', ENTRIES + 'struct PlaceTagD088 {};')
    return block(text, 'struct FUN_00d9a4d0_class {', 'extern "C" hkMemoryRouter& __cdecl hkMemoryRouter_getInstance();',
                 '''#include "fnv_win32_aabb_index.h"
struct FUN_00d08c70_class {
    int unk00[3];
    char* tree;
    void* hkpAabbTreeWorldManager_getNode(hkpCollidable* collidable);
};
// @fnv 0x00d08c70
void* FUN_00d08c70_class::hkpAabbTreeWorldManager_getNode(hkpCollidable* collidable)
{
    auto index = hkpAabbTreeWorldManager_getNodeIdx(collidable);
    auto* nodes = reinterpret_cast<FUN_00d9a4d0_Class*>(tree + 0x1c);
    return reinterpret_cast<void*>(nodes->GetEntryOffset(index));
}

''')
