"""Check 008D7DC0 ownership, camera unlink order and MagicItem's secondary base."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    shared = 'src/fallout_shared/'
    camera = source(shared + 'bgscamerapath.cpp')
    array = source(shared + 'niformarray.cpp')
    sounds = source(shared + 'bgsacousticspace.cpp')
    world = source(shared + 'tes.cpp')
    compile_files = method(source(shared + 'tesdatahandler.cpp'), 'bool TESDataHandler::CompileFiles(')
    assert '''    if (!abDownloadedContentOnly)
        g_TES->ClearField88();
    g_TES->SetInterior(nullptr);
    g_TES->ResetCachedValues();''' in compile_files
    check('field_owners', '\n'.join([
        # Include the real form-array removal code through Compact. Insertion
        # depends on SetSize and is not part of the unlink path.
        FIXTURE.replace('#include "fnv_native_form_array.inl"',
                        source('tools/x64/fnv_native_form_array.inl').split('// 0x0061bc10.')[0]),
        method(world, 'void TES::SetInterior('),
        method(sounds, 'void BGSAcousticSpace::SetDawnSound('),
        method(sounds, 'void BGSAcousticSpace::SetNoonSound('),
        method(sounds, 'BGSCameraPath* BGSCameraPath::GetCameraPathAt('),
        method(array, 'unsigned int NiFormArray::GetIndexOfForm('),
        method(array, 'TESForm* NiFormArray::GetFormAt('),
        method(source(shared + 'pathfinding/navmesh.cpp'), 'BGSCameraPath* BGSCameraPath::GetPrevPath('),
        method(camera, 'void BGSCameraPath::AssignParentPath('),
        method(camera, 'unsigned int BGSCameraPath::GetChildCount('),
        method(camera, 'BGSCameraPath::~BGSCameraPath('),
        CASES,
    ]), native_allocator=True)


FIXTURE = r'''
#include <cassert>
#include <cstddef>
#include <initializer_list>
#include "NiFormArray.h"
class TESForm { public: virtual ~TESForm() {} };
#include "fnv_native_form_array.inl"
NiFormArray::NiFormArray() : NiTLargePrimitiveArray(5, 1) {}
struct TESObjectCELL {};
struct TESSound {};
struct TES {
    char padding[48]{};
    unsigned before = 1;
    TESObjectCELL* pInteriorCell = nullptr;
    unsigned after = 2;
    void SetInterior(TESObjectCELL*);
};
struct BGSAcousticSpace {
    char padding[48]{};
    unsigned before = 3;
    TESSound *pDawnSound = nullptr, *pNoonSound = nullptr;
    unsigned after = 4;
    void SetDawnSound(TESSound*);
    void SetNoonSound(TESSound*);
};
struct MagicItem {
    virtual ~MagicItem() {}
    virtual bool IsMagicItemEqual(MagicItem*) = 0;
    virtual void CopyMagicItemData(MagicItem*) = 0;
    char fields[24]{};
};
struct Other : MagicItem {
    bool IsMagicItemEqual(MagicItem*) override { assert(false); return false; }
    void CopyMagicItemData(MagicItem*) override { assert(false); }
};
struct Base : TESForm { char fields[20]{}; };
struct EnchantmentItem : Base, MagicItem {
    unsigned type, charge, cost;
    unsigned char flags, tail[3];
    bool IsMagicItemEqual(MagicItem*) override;
    void CopyMagicItemData(MagicItem*) override;
};
#include "fnv_win32_enchantment_data.inl"
struct Handler {
    bool clearing = false;
    bool TESDataHandler_GetClearingData() { return clearing; }
} handler, *g_dataHandler = &handler;
struct Manager {
    NiFormArray* array = nullptr;
    NiFormArray* GetPathArray() { return array; }
} manager, *DAT_011ca700 = &manager;
int cleared;
struct BGSCameraPath : TESForm {
    char padding[40]{};
    NiFormArray* pChildPaths = nullptr;
    BGSCameraPath *pParentPath = nullptr, *pPrevPath = nullptr;
    ~BGSCameraPath() override;
    void ClearData() { ++cleared; }
    BGSCameraPath* GetCameraPathAt(unsigned);
    BGSCameraPath* GetParentPath();
    BGSCameraPath* GetPrevPath();
    void AssignParentPath(BGSCameraPath*);
    unsigned GetChildCount();
    unsigned GetIndexForChild(BGSCameraPath*);
    void RemoveChildAtIndex(unsigned);
    void RemoveChild(BGSCameraPath*);
};
#include "fnv_win32_camera_children.inl"
'''

CASES = r'''
void testMagic() {
    EnchantmentItem a{}, b{};
    MagicItem* receiver = &b;
    assert((char*)receiver - (char*)&b == 0x18);
    a.type = 7; a.charge = 12; a.cost = 29; a.flags = 0x85;
    b.tail[0] = 1; b.tail[1] = 2; b.tail[2] = 3;
    assert(receiver->IsMagicItemEqual(&a));
    receiver->CopyMagicItemData(&a);
    assert(!receiver->IsMagicItemEqual(&a));
    assert(b.type == 7 && b.charge == 12 && b.cost == 29 && b.flags == 0x85);
    assert(b.tail[0] == 1 && b.tail[1] == 2 && b.tail[2] == 3);
    for (auto field : {&EnchantmentItem::type, &EnchantmentItem::cost, &EnchantmentItem::charge}) {
        ++(a.*field);
        assert(receiver->IsMagicItemEqual(&a));
        --(a.*field);
    }
    a.flags ^= 0x80;
    assert(receiver->IsMagicItemEqual(&a));
    a.flags ^= 0x80;
    Other wrong;
    assert(receiver->IsMagicItemEqual(nullptr) && receiver->IsMagicItemEqual(&wrong));
    receiver->CopyMagicItemData(nullptr);
    receiver->CopyMagicItemData(&wrong);
    receiver->CopyMagicItemData(receiver);
    assert(!receiver->IsMagicItemEqual(&a));
}

void fill(NiFormArray& array, std::initializer_list<TESForm*> items) {
    array.m_uiSize = array.m_uiESize = 0;
    for (auto* p : items) {
        array.m_pBase[array.m_uiSize++] = p;
        array.m_uiESize += p != nullptr;
    }
}
void testUnlink() {
    BGSCameraPath a, b, c, parent, missing;
    parent.RemoveChild(&a);
    assert(parent.GetIndexForChild(&a) == ~0u);
    NiFormArray array;
    parent.pChildPaths = &array;
    fill(array, {&a, &b, &c});
    c.pPrevPath = &b;
    c.pParentPath = &parent;
    parent.RemoveChild(nullptr);
    assert(array.GetSize() == 3);
    parent.RemoveChild(&b);
    assert(c.pPrevPath == &a && c.GetParentPath() == &parent);
    assert(array.GetSize() == 2 && array.GetFormAt(0) == &a && array.GetFormAt(1) == &c);
    parent.RemoveChild(&a);
    assert(!c.pPrevPath && array.GetSize() == 1);
    parent.RemoveChild(&c);
    assert(!array.GetSize() && !cleared);
    c.pParentPath = nullptr;
    parent.pChildPaths = nullptr;
    NiFormArray sparse;
    parent.pChildPaths = &sparse;
    a.pPrevPath = &c;
    fill(sparse, {&a, nullptr, &b});
    parent.RemoveChild(&missing);
    assert(!a.pPrevPath && sparse.GetSize() == 2 && sparse.GetFormAt(1) == &b);
    parent.pChildPaths = nullptr;
    NiFormArray mixed;
    TESForm other;
    fill(mixed, {&other, &b, &c});
    parent.pChildPaths = &mixed;
    c.pPrevPath = &b;
    parent.RemoveChildAtIndex(1);
    assert(!c.pPrevPath && mixed.GetFormAt(0) == &other);
    parent.pChildPaths = nullptr;
}
void testDestruction() {
    BGSCameraPath a, c;
    NiFormArray top;
    manager.array = &top;
    auto* b = new BGSCameraPath;
    fill(top, {&a, b, &c});
    b->pPrevPath = &a;
    c.pPrevPath = b;
    delete b;
    assert(c.pPrevPath == &a && top.GetSize() == 2 && top.GetFormAt(1) == &c);
    handler.clearing = true;
    auto* d = new BGSCameraPath;
    fill(top, {d});
    delete d;
    assert(top.GetSize() == 1);
    manager.array = nullptr;
    handler.clearing = false;
    auto* parent = new BGSCameraPath;
    auto* child = new BGSCameraPath;
    auto* sibling = new BGSCameraPath;
    child->pParentPath = sibling->pParentPath = parent;
    sibling->pPrevPath = child;
    parent->pChildPaths = new NiFormArray;
    fill(*parent->pChildPaths, {child, sibling});
    int start = cleared;
    delete child;
    assert(!sibling->pPrevPath && parent->GetChildCount() == 1 && cleared == start + 1);
    delete parent;
    assert(cleared == start + 3);
}
int main() {
    TES world;
    TESObjectCELL cell;
    world.SetInterior(&cell);
    assert(world.pInteriorCell == &cell);
    world.SetInterior(nullptr);
    assert(!world.pInteriorCell && world.before == 1 && world.after == 2);
    BGSAcousticSpace sounds;
    TESSound dawn, noon;
    sounds.SetNoonSound(&noon);
    sounds.SetDawnSound(&dawn);
    assert(sounds.pDawnSound == &dawn && sounds.pNoonSound == &noon);
    assert(sounds.before == 3 && sounds.after == 4);
    testMagic();
    testUnlink();
    testDestruction();
}
'''


if __name__ == '__main__':
    run()
