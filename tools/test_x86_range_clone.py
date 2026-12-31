"""Exercise the Win32 node clone, copy and skin reparent methods."""
from test_x86_actor_stop import method
from test_x86_pair_map import ROOT, check


def run():
    clone = (ROOT / 'tools/x64/fnv_win32_range_clone.inl').read_text(encoding='ascii')
    ranges = (ROOT / 'tools/x64/fnv_win32_range_node.inl').read_text(encoding='ascii')
    check('range_clone', r'''
#include <cassert>
#include <cstring>
#include "fnv_native_nirtti.inl"
const NiRTTI cellBSNodeType("BSNiNode", nullptr);
struct NiObject {};
struct NiNode;
struct NiGeometry;
struct AV : NiObject {
    virtual NiNode* IsSceneNode() { return nullptr; }
    virtual NiGeometry* IsGeometry() { return nullptr; }
};
struct NiSkinInstance { NiObject* m_pRootParent; };
struct NiGeometry : AV {
    struct { NiSkinInstance* m_pObject; } m_spSkinInstance{};
    NiGeometry* IsGeometry() override { return this; }
};
struct CloningProcess { NiNode* from; NiNode* to; };
struct Entry { AV* m_pObject; };
struct NiNode : AV {
    struct { unsigned m_usSize; Entry* m_pBase; } m_kChildren{};
    unsigned m_uFlags = 0;
    int refreshed = 0;
    NiNode* IsSceneNode() override { return this; }
    virtual void UpdateWorldBound() { ++refreshed; }
    void CopyMemberData(NiNode* target, CloningProcess& map) {
        map = {this, target};
        target->m_uFlags = m_uFlags;
    }
};
static void (*DAT_01202e08)(void*, bool);
struct BSNiNode : NiNode {
    virtual void ReparentSkinInstances(NiNode*, NiNode*);
    void CopyMemberData(BSNiNode*, CloningProcess*);
    virtual NiObject* MakeClone(CloningProcess&);
};
struct NiViewerStringsArray { const char* line = nullptr; };
struct BSRangeNode : BSNiNode {
    unsigned char unkAC, unkAD, unkAE, unkAF;
    BSRangeNode();
    virtual ~BSRangeNode();
    bool SetCurrent(unsigned char);
    virtual const NiRTTI* GetRTTI() const;
    void CopyMemberData(BSRangeNode*, CloningProcess*);
    NiObject* MakeClone(CloningProcess&) override;
    virtual void GetViewerStrings(NiViewerStringsArray* s) { s->line = "Base"; }
};
struct BSDebrisNode : BSRangeNode {
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
};
static const char* NiViewerStrings_NiGetViewerString_Title(const char* text) { return text; }
static void AppendViewerString(NiViewerStringsArray& a, const char* text) {
    assert(!strcmp(a.line, "Base"));
    a.line = text;
}
''' + method(ranges, 'bool BSRangeNode::SetCurrent(') + '\n' + clone[clone.index('namespace {'):] + r'''
struct CountingNode : BSNiNode {
    int visits = 0;
    void ReparentSkinInstances(NiNode* root, NiNode* parent) override {
        ++visits;
        BSNiNode::ReparentSkinInstances(root, parent);
    }
};
int main() {
    NiNode source, branch, target;
    NiSkinInstance touched{&source}, unrelated{&source};
    NiGeometry shape, bare;
    shape.m_spSkinInstance.m_pObject = &touched;
    AV other;
    Entry children[] = {{&branch}, {nullptr}, {&bare}, {&other}};
    Entry leaves[] = {{&shape}};
    source.m_kChildren = {4, children};
    branch.m_kChildren = {1, leaves};
    CountingNode controller;
    controller.ReparentSkinInstances(&source, nullptr);
    controller.ReparentSkinInstances(nullptr, &target);
    assert(touched.m_pRootParent == &source && controller.visits == 2);
    controller.ReparentSkinInstances(&source, &target);
    assert(controller.visits == 4 && touched.m_pRootParent == &target);
    assert(unrelated.m_pRootParent == &source && shape.m_spSkinInstance.m_pObject == &touched);
    assert(!bare.m_spSkinInstance.m_pObject && children[0].m_pObject == &branch);
    CloningProcess map{};
    BSNiNode plain;
    auto* p = static_cast<BSNiNode*>(plain.MakeClone(map));
    assert(p->refreshed == 1 && map.from == &plain && map.to == p);
    delete p;
    BSRangeNode range;
    BSDebrisNode debris;
    assert(range.GetRTTI()->m_pkBaseRTTI == &cellBSNodeType);
    assert(debris.GetRTTI()->m_pkBaseRTTI == range.GetRTTI());
    auto verify = [&](BSRangeNode& original) {
        assert(original.unkAC == 1 && original.unkAD == 0 && original.unkAE == 0 && original.unkAF == 255);
        original.unkAC = 0;
        original.unkAD = 80;
        original.unkAE = 30;
        original.unkAF = 42;
        original.m_uFlags = 0x100;
        auto* result = static_cast<BSRangeNode*>(original.MakeClone(map));
        assert(result->GetRTTI() == original.GetRTTI());
        assert(map.from == &original && map.to == result && result->refreshed == 0);
        assert(result->unkAC == 1 && result->unkAD == 0);
        assert(result->unkAE == 30 && result->unkAF == 42);
        assert(result->m_uFlags == 0x101 && original.m_uFlags == 0x100);
        delete result;
    };
    verify(range);
    verify(debris);
    NiViewerStringsArray array;
    debris.GetViewerStrings(&array);
    assert(!strcmp(array.line, "BSDebrisNode"));
}
''')


if __name__ == '__main__':
    run()
