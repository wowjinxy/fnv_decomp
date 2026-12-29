"""Win32 004DEF20 / 004E0800 screen cleanup and 004DFFA0 sparse child release."""
from test_x86_pair_map import check
from test_x86_actor_stop import method, source
from x86_scene_children import GC


def run():
    check('splatter', r'''
#include <cassert>
#include <string>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "fnv_win32_splatter.h"
static std::string releases;
class Item {
public:
    char id;
    NiNode* m_pkParent = nullptr;
    Item* checkSibling = nullptr;
    unsigned refs = 0;
    Item(char tag) : id(tag) {}
    virtual ~Item() {
        if (checkSibling)
            assert(!m_pkParent && !checkSibling->m_pkParent);
        releases += id;
    }
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs); if (!--refs) delete this; }
};
class NiTexture : public Item { public: using Item::Item; };
class NiCamera : public Item { public: using Item::Item; };
class NiNode : public Item {
public:
    using Item::Item;
    struct {
        NiPointer<Item>* m_pBase;
        unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    } m_kChildren{};
    void NiNode_RemoveAllChildren();
    void DetachAllChildren();
};
NiPointer<NiTexture> DAT_011c7804[3], DAT_011c7860[3];
NiPointer<NiCamera> DAT_011c781c, DAT_011c7840;
NiPointer<NiNode> DAT_011c7810, DAT_011c786c;
#include "fnv_win32_splatter.inl"
''' + method(source(GC), 'void NiNode::DetachAllChildren()') + r'''

int main()
{
    NiPointer<Item> slots[5];
    NiPointer<Item> held(new Item('H'));
    slots[0] = new Item('a');
    slots[2] = held;
    slots[3] = new Item('b');
    slots[4] = new Item('z'); // capacity beyond the active prefix
    NiPointer<NiNode> retained(new NiNode('N'));
    retained->m_kChildren = {slots, 5, 4, 3, 7};
    DAT_011c7810 = retained;
    DAT_011c781c = new NiCamera('C');
    DAT_011c786c = new NiNode('R');
    DAT_011c7840 = new NiCamera('K');
    DAT_011c77e8 = 1;
    DAT_011c7834 = 2;
    for (int i = 0; i < 3; ++i) {
        DAT_011c7804[i] = new NiTexture('0' + i);
        DAT_011c7860[i] = new NiTexture('4' + i);
    }
    Object_ProcessEntries_004def20();
    assert(releases == "abC012" && !DAT_011c77e8 && DAT_011c7834 == 2);
    assert(!DAT_011c7810 && !DAT_011c781c && DAT_011c786c && DAT_011c7840);
    auto& a = retained->m_kChildren;
    assert(!a.m_usSize && !a.m_usESize && a.m_usMaxSize == 5 && a.m_usGrowBy == 7);
    assert(a.m_pBase == slots && held->refs == 1 && slots[4] && !slots[2]);
    retained = nullptr;
    ScreenSplatter_Shutdown();
    ScreenSplatter_Shutdown();
    assert(releases == "abC012NRK456" && !DAT_011c7834 && !DAT_011c786c && !DAT_011c7840);

    // An inactive group still clears textures, but leaves node and camera alone.
    DAT_011c7810 = new NiNode('T');
    DAT_011c781c = new NiCamera('P');
    DAT_011c7804[2] = new NiTexture('X');
    Object_ProcessEntries_004def20();
    assert(releases == "abC012NRK456X" && DAT_011c7810 && DAT_011c781c);
    DAT_011c77e8 = 1;
    Object_ProcessEntries_004def20();
    assert(releases == "abC012NRK456XTP");

    NiNode parent('D');
    parent.m_kChildren = {slots, 5, 4, 2, 7};
    slots[0] = new Item('d');
    slots[3] = held;
    slots[0]->m_pkParent = held->m_pkParent = slots[4]->m_pkParent = &parent;
    slots[0]->checkSibling = held.m_pObject;
    parent.DetachAllChildren();
    parent.DetachAllChildren();
    assert(releases == "abC012NRK456XTPd" && !held->m_pkParent && held->refs == 1);
    assert(!slots[0] && !slots[3] && slots[4]->m_pkParent == &parent);
    assert(parent.m_kChildren.m_pBase == slots && parent.m_kChildren.m_usMaxSize == 5);
    assert(parent.m_kChildren.m_usGrowBy == 7 && !parent.m_kChildren.m_usSize);
    // The Vigor Tester and SPECIAL book use the reference-only path.
    slots[1] = held;
    held->m_pkParent = &parent;
    parent.m_kChildren.m_usSize = 2;
    parent.m_kChildren.m_usESize = 1;
    parent.NiNode_RemoveAllChildren();
    assert(held->m_pkParent == &parent && held->refs == 1 && !slots[1]);
    held->m_pkParent = slots[4]->m_pkParent = nullptr;
}
''', headers=('include/NiPointer.h',))


if __name__ == '__main__':
    run()
