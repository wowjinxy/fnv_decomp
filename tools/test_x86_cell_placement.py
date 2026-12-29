"""Exercise Win32 exterior cell placement through the production grid and body calls."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    def fragment(name):
        return (ROOT / 'tools/x64' / name).read_text(encoding='ascii')

    mesh = fragment('fnv_native_cell_mesh.inl')
    code = r'''
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include "fnv_win32_quat_normalize.h"
#include "fnv_win32_camera_caster.h"
struct NiPoint3 { float x, y, z; };
struct NiQuaternion {
    float m_fW, m_fX, m_fY, m_fZ;
    NiQuaternion(float w, float x, float y, float z) : m_fW(w), m_fX(x), m_fY(y), m_fZ(z) {}
    void FromAngleAxisX(float);
};
void NiSinCos_004169a0(float f, float& s, float& c) { s = sinf(f); c = cosf(f); }
static int normalized, grows;
void FnvHavok::normalizeQuaternion(void* p) {
    assert(!(reinterpret_cast<uintptr_t>(p) & 15));
    auto* q = static_cast<float*>(p);
    assert(fabsf(q[0] - .70710678f) < .00001f && q[1] == 0 && q[2] == 0);
    assert(fabsf(q[3] - .70710678f) < .00001f);
    ++normalized;
}
struct bhkWorld {
    struct DebugColor { void* collidable; unsigned color; };
    char pad[0x7c];
    struct List {
        DebugColor* m_data;
        int m_iElementCount, capacity;
        int getCapacity() { return capacity; }
    } DebugColorA;
    void SetDebugObjectColor(struct bhkWorldObject*, unsigned);
};
struct hkMemoryRouter {
    static hkMemoryRouter* getInstancePtr() { static hkMemoryRouter router; return &router; }
    int heap() { return 42; }
};
namespace hkArrayUtil {
    void _reserveMore(int heap, bhkWorld::List* a, int stride) {
        assert(heap == 42 && stride == 8 && a->capacity == a->m_iElementCount);
        // Expand the two-record borrowed buffer on the third insert.
        assert(a->capacity == 2);
        static bhkWorld::DebugColor expanded[5];
        expanded[0] = a->m_data[0]; expanded[1] = a->m_data[1];
        a->m_data = expanded; a->capacity = 5; ++grows;
    }
}
struct bhkWorldObject {
    void** slots;
    int pad;
    unsigned char* phkObject;
    bhkWorld* owner;
    int positions, turns, adds, removes;
    NiPoint3 xyz;
    void* v37() { return owner; }
    void vf40() { ++removes; owner = nullptr; }
};
struct bhkRigidBody : bhkWorldObject {};
bhkWorld* GetBhkWorldOwner(void* p) { return static_cast<bhkWorld*>(p); }
struct CellBodyPtr { bhkRigidBody* m_pObject; };
template<class T> struct NiTObjectArray {
    T values[5];
    unsigned used;
    unsigned GetSize() const { return 5; }
    unsigned GetEffectiveSize() const { return used; }
    T& GetAt(unsigned i) { assert(i < 5); return values[i]; }
    void RemoveAll() { used = 0; }
};
struct CellMopp {
    NiTObjectArray<CellBodyPtr> spRigidBodyA;
    bool QCreated();
    bhkWorld* AttachedWorld();
    void Kill();
    void Remove();
    bool PlaceGridObjects(bhkWorld*, const NiPoint3&, const NiQuaternion&);
};
'''
    # Test doubles stop at the allocator, quaternion normalization and virtual
    # dispatch boundaries; compile the same production bodies as the overlay.
    def body(name, start):
        s = fragment(name)
        return s[s.index(start):]

    code += '\n'.join([
        mesh[mesh.index('void CellMopp::Remove()'):],
        method(source('src/staging/blk_00620000_od.cpp'), 'void __thiscall NiQuaternion::FromAngleAxisX('),
        method(source('src/staging/blk_004a0000_od.cpp'), 'float NI2HK_004a3e90('),
        method(source('src/staging/blk_00ca0000_o2.cpp'), 'unsigned int __cdecl PackBytesBigEndian('),
        body('fnv_win32_cell_colors.inl', 'static_assert(sizeof(bhkWorld::DebugColor)'),
        body('fnv_win32_cell_placement.inl', 'namespace FnvCellPhysics {'),
    ])
    code += r'''
using FnvCellPhysics::BodyPacket;
unsigned char __fastcall setWorld(bhkWorldObject* p, void*, bhkWorld* w) {
    p->owner = w; ++p->adds; return 1;
}
void __fastcall setPoint(bhkRigidBody* p, void*, const BodyPacket& v) {
    assert(!(reinterpret_cast<uintptr_t>(&v) & 15) && v.w == 0);
    assert(p->positions == p->turns);
    p->xyz = {v.x, v.y, v.z}; ++p->positions;
}
void __fastcall setTurn(bhkRigidBody* p, void*, const BodyPacket& q) {
    assert(p->positions == p->turns + 1 && q.x > .7f && q.w > .7f);
    ++p->turns;
}
using MEM_CONTEXT = int;
struct AutoMemContext { AutoMemContext(int, bool, const char*, int) {} };
struct TESObjectLAND { int attached; void Attach3D() { ++attached; } };
struct TESObjectCELL {
    bhkWorld* world;
    CellMopp* collision;
    TESObjectLAND terrain;
    int GetCellGridX() { return -2; }
    int GetCellGridY() { return 3; }
    TESObjectLAND* GetLandscape() { return &terrain; }
    void SetupMopp();
};
bhkWorld* TESObjectCELL_GetbhkWorld(TESObjectCELL* cell) { return cell->world; }
CellMopp* GetCellMopp(TESObjectCELL* cell) { return cell->collision; }
struct GridCell { TESObjectCELL* pCell; };
struct GridCellArray {
    bool bLandAttached;
    GridCell* cells[4];
    int seen;
    unsigned GetGridDimension() { return 2; }
    GridCell* Get(unsigned x, unsigned y) {
        assert(x * 2 + y == seen); return cells[seen++];
    }
    void AttachAllLand3D();
};
const char str_010206c0[] = "GridCell.cpp";
'''
    code += method(source('src/fallout_shared/tesobjectcell.cpp'), 'void TESObjectCELL::SetupMopp()')
    code += '\n' + method(source('src/fallout_shared/gridcell.cpp'), 'void GridCellArray::AttachAllLand3D()')
    code += r'''
int main() {
    void* slots[57]{};
    slots[39] = (void*)&setWorld; slots[55] = (void*)&setPoint; slots[56] = (void*)&setTurn;
    unsigned char objects[5][32]{};
    bhkRigidBody b[5]{};
    bhkWorld w{};
    bhkWorld::DebugColor initial[2]{};
    w.DebugColorA = {initial, 0, 2};
    CellMopp c{};
    for (unsigned i = 0; i != 5; ++i) {
        b[i].slots = slots;
        b[i].phkObject = i == 1 ? nullptr : objects[i];
        c.spRigidBodyA.values[i].m_pObject = &b[i];
    }
    const NiQuaternion ignored(1, 0, 0, 0);
    assert(!c.QCreated() && !c.PlaceGridObjects(&w, {}, ignored));
    c.spRigidBodyA.used = 4;
    assert(c.QCreated() && !c.PlaceGridObjects(nullptr, {}, ignored) && !normalized);
    TESObjectCELL cell{&w, &c}, other{};
    GridCell valid{&cell}, empty{}, unloaded{&other};
    GridCellArray grid{false, {nullptr, &empty, &valid, &unloaded}};
    grid.AttachAllLand3D();
    grid.AttachAllLand3D();
    assert(cell.terrain.attached == 1 && other.terrain.attached == 1 && grid.seen == 4);
    assert(w.DebugColorA.m_iElementCount == 4 && normalized == 4 && grows == 1);
    assert(b[4].adds == 0 && b[4].positions == 0 && c.AttachedWorld() == &w);
    for (unsigned i = 0; i < 4; ++i) {
        assert(b[i].positions == 1 && b[i].turns == 1 && b[i].adds == 1);
        assert(b[i].xyz.x == NI2HK_004a3e90((i & 1) ? -6144.f : -8192.f));
        assert(b[i].xyz.y == NI2HK_004a3e90((i & 2) ? 16384.f : 14336.f));
        auto& rec = w.DebugColorA.m_data[i];
        assert(rec.collidable == (i == 1 ? nullptr : objects[i] + 16));
        assert(rec.color == 0xffdc9628);
    }
    assert(!c.PlaceGridObjects(&w, {1, 2, 3}, ignored));
    assert(normalized == 8 && b[0].xyz.z == NI2HK_004a3e90(3.f));
    assert(w.DebugColorA.m_iElementCount == 4 && b[0].adds == 1);
    c.Kill(); c.Kill();
    assert(!c.AttachedWorld() && c.QCreated() && b[4].removes == 0);
    for (unsigned i = 0; i != 4; ++i) assert(b[i].removes == 1);
    c.spRigidBodyA.values[0].m_pObject = nullptr;
    assert(!c.AttachedWorld());
    c.Remove(); assert(!c.QCreated());
    FnvCellPhysics::CameraCaster camera{{nullptr, &b[0]}};
    camera.Add(&w);
    assert(w.DebugColorA.m_iElementCount == 5 && w.DebugColorA.m_data[4].color == 0x19ff2e2e);
    assert(b[0].owner == &w);
    camera.objects[0] = &b[1];
    camera.Add(nullptr);
    assert(!b[0].owner && b[0].adds == 3 && b[1].adds == 2 && !b[1].owner);
    assert(w.DebugColorA.m_iElementCount == 5);
}
'''
    check('cell_placement', code)


if __name__ == '__main__':
    run()
