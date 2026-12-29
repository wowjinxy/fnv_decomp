"""Win32 navigation display: detach, map lifetime and KillSDM ordering."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_nav_render import GETTER, STAGE


def run():
    stage = source(STAGE)
    calls = '\n'.join((
        method(source(GETTER), 'FUN_006a2a20* __cdecl NavMeshRender_GetSingleton()'),
        method(stage, 'void NavMeshRender_InitSingleton()'),
        method(stage, 'void NavMeshRender_Destroy()'),
    ))
    check('nav_render', r'''
#include <cassert>
#include <cstring>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "fnv_win32_nav_render.h"

static char events[128];
static unsigned count;
static void note(char tag) { assert(count + 1 < sizeof(events)); events[count++] = tag; }
static void expect(const char* sequence) {
    assert(strcmp(sequence, events) == 0);
    count = 0;
    memset(events, 0, sizeof(events));
}
class NiRefObject {
public:
    char tag;
    unsigned refs = 0;
    NiRefObject(char c) : tag(c) {}
    void IncRefCount() { ++refs; }
    void DecRefCount() {
        assert(refs && NavMeshRender_GetSingleton());
        if (!--refs) note(tag);
    }
};
class NiAVObject : public NiRefObject {
public:
    NiNode* m_pkParent;
    NiAVObject(char c, NiNode* parent=nullptr) : NiRefObject(c), m_pkParent(parent) {}
};
class NiNode : public NiAVObject {
public:
    NiNode(char c) : NiAVObject(c) {}
    void RemoveObject(NiAVObject* child) {
        assert(child->m_pkParent == this && child->refs);
        note(tag);
        child->m_pkParent = nullptr;
    }
};
class NavMesh {};
class TESObjectCELL {};

#include "fnv_win32_nav_render.inl"
// Test fixture only: the PC shader creation path remains a production blocker.
FUN_006a2a20::FUN_006a2a20() : meshes(37), cells(37), enabled(false) {
    assert(!NavMeshRender_GetSingleton());
}
''' + calls + r'''
int main() {
    assert(!NavMeshRender_GetSingleton());
    NavMeshRender_InitSingleton();
    auto* r = NavMeshRender_GetSingleton();
    assert(r && FnvMemory::Size(r) >= 0x214);
    NiNode a('A'), b('B');
    NiAVObject lines('L', &a), points('P', &b);
    r->lines = &lines;
    r->points = &points;
    r->NavMeshRender_Update();
    expect("ABLP");
    assert(!r->lines && !r->points);
    r->NavMeshRender_Update();
    expect("");
    lines.m_pkParent = &a;
    r->lines = r->points = &lines;
    assert(lines.refs == 2);
    r->NavMeshRender_Update();
    expect("AL");
    r->lines = &points;
    r->NavMeshRender_Update();
    expect("P");
    NiNode root('R'), meshNode('M'), cellNode('C');
    NiRefObject state('S'), alpha('X'), first('1'), second('2');
    NiAVObject shape('3');
    NavMesh mesh;
    TESObjectCELL cell;
    r->meshes.SetAt(&mesh, &meshNode);
    r->cells.SetAt(&cell, &cellNode);
    assert(meshNode.refs == 1 && cellNode.refs == 1);
    auto* entry = r->meshes.m_ppkHashTable[r->meshes.KeyToHashIndex(&mesh)];
    assert(entry && FnvMemory::Size(entry) >= 12);
    r->state = &state;
    r->alpha = &alpha;
    r->shapes[16] = &shape;
    r->pointMaterials[16] = &second;
    r->lineMaterials[16] = &first;
    r->lines = &lines;
    r->points = &points;
    r->root = &root;
    NavMeshRender_Destroy();
    expect("123CMXSPLR");
    assert(!NavMeshRender_GetSingleton());
    NavMeshRender_Destroy();
    expect("");
}
''', native_allocator=True)


if __name__ == '__main__':
    run()
