// The production method reads the NiNode prefix and asks the LOD node to
// refresh its children. Record that request without running an entire scene.
#include "NiPosData.h"
class NiSwitchNode : public NiNode
{
public:
    NiSwitchNode();
    NiObject* MakeClone(CloningProcess&) override;
    void CopySwitchMembers(NiSwitchNode*, CloningProcess&);
    void OnVisible(NiCullingProcess&) override;
    void UpdateControllers(NiUpdateData&) override;
    void UpdateDownwardPass(NiUpdateData&, unsigned) override;
    void UpdateSelectedDownwardPass(NiUpdateData&, unsigned) override;
    void UpdateRigidDownwardPass(NiUpdateData&, unsigned) override;
    void UpdateWorldBound() override;
    NiAVObject* GetActiveChild() const;
    void AttachChildInAvailableSlot(NiAVObject*, bool) override;
    void ReplaceNthObject2(unsigned, NiAVObject*, NiAVObject**) override;
    void RemoveObject2(NiAVObject*, NiAVObject**) override;
    void RemoveNthObject2(unsigned, NiAVObject**) override;
    static const NiRTTI ms_kRTTI;
    const NiRTTI* GetRTTI() const override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    unsigned short m_usFlags = 3;
    int m_iIndex = -1;
    float m_fSavedTime = 0;
    unsigned m_uiRevID = 1;
    NiTPrimitiveArray<unsigned> m_kChildRevID;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
};
class NiLODNode : public NiSwitchNode
{
public:
    NiLODNode();
    NiObject* MakeClone(CloningProcess&) override;
    void OnVisible(NiCullingProcess&) override;
    NiPointer<NiLODData> m_spLODData;
    static const NiRTTI ms_kRTTI;
    const NiRTTI* GetRTTI() const override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void LinkObject(NiStream&) override;
    void UpdateWorldData(NiUpdateData&) override;
    bool m_bLODActive;
    unsigned char requests = 0;
    void UpdateChildrenWorldData() { ++requests; }
};
static_assert(offsetof(NiLODNode, m_spLODData) == 0xCC);
NiCamera::NiCamera() = default; // Only the eye, frustum and LOD adjust are read.
void NiCamera::GetViewerStrings(NiViewerStringsArray*) { std::abort(); }
NiObject* NiCamera::MakeClone(CloningProcess&) { std::abort(); }
bool NiCamera::IsEqual(NiObject*) const { std::abort(); }
const NiRTTI* NiCamera::GetRTTI() const { std::abort(); }
void NiCamera::LoadBinary(NiStream&) { std::abort(); }
void NiCamera::LinkObject(NiStream&) { std::abort(); }
void NiCamera::UpdateWorldData(NiUpdateData&) { std::abort(); }
void NiCamera::UpdateWorldBound() { std::abort(); }
#include "screen_lod_bodies.inl"
#include "ni_bsp_smoke.inl"
#include "ni_billboard_smoke.inl"
#include "ni_skin_smoke.inl"
#include "ni_accumulator_smoke.inl"
#include "ni_agd_smoke.inl"
#include "ni_agd_object_smoke.inl"
#include "fnv_win32_switch_stream.inl"
#include "fnv_win32_lod_stream.inl"
#include "fnv_win32_switch_identity.inl"
#include "fnv_win32_switch_child.inl"
#include "fnv_win32_switch_children.inl"
#include "fnv_win32_lod_identity.inl"
#include "fnv_win32_switch_clone.inl"
#include "fnv_win32_lod_clone.inl"
#include "fnv_win32_node_traversal.inl"
#include "fnv_win32_switch_updates.inl"

namespace {
void checkSwitchTraversal()
{
    struct Switch : NiSwitchNode {
        ControllerTrace trace;
        void UpdateWorldData(NiUpdateData& data) override { trace.record('W', data); }
    } node;
    struct Controller : NiTimeController {
#ifdef FNV_WIN32_TIME_CONTROLLER_IO
        bool TargetIsRequiredType() const override { std::abort(); }
#endif
        Switch* node;
        int next = -1;
        void Update(NiUpdateData& data) override {
            node->trace.record('C', data);
            if (next >= 0)
                node->m_iIndex = next;
        }
    };
    auto* controller = new Controller;
    controller->node = &node;
    controller->IncRefCount();
    node.m_spControllers = controller;
    struct Child : NiAVObject {
        unsigned expected = 8;
        char id;
        bool redirect = false;
        void record(char event, NiUpdateData& data, unsigned flags) {
            auto* root = static_cast<Switch*>(m_pkParent);
            assert(flags == expected && data.pad1 == root->trace.before.pad1);
            root->trace.events += event;
            if (redirect) {
                root->m_iIndex = 0;
                root->m_uiRevID = 77;
            }
        }
        void UpdateControllers(NiUpdateData& d) override { record(id, d, expected); }
        void UpdateDownwardPass(NiUpdateData& d, unsigned f) override { record('F', d, f); }
        void UpdateSelectedDownwardPass(NiUpdateData& d, unsigned f) override { record('S', d, f); }
        void UpdateRigidDownwardPass(NiUpdateData& d, unsigned f) override { record('R', d, f); }
    };
    auto* first = new Child;
    auto* last = new Child;
    first->id = 'A';
    last->id = 'B';
    node.ReplaceNthObject(0, first);
    node.ReplaceNthObject(2, last);
    node.EnsureWorldBound();
    last->EnsureWorldBound();
    last->GetBoundingVolume().m_kCenter.Set(4, 5, 6);
    last->GetBoundingVolume().m_fRadius = 7;
    auto& bound = node.GetBoundingVolume();
    auto& trace = node.trace;
    NiAVObject& root = node;
    node.m_usFlags = 0xab01;
    node.m_uFlags = 9;
    node.m_iIndex = -1;
    trace.begin(1, 0, 1);
    root.UpdateControllers(trace.data);
    trace.expect("");
    node.m_iIndex = 0;
    controller->next = 2;
    root.UpdateControllers(trace.data);
    trace.expect("CB");
    controller->next = -1;
    trace.begin(1, 0, 1);
    root.UpdateDownwardPass(trace.data, 8);
    trace.expect("CWF");
    assert(node.m_usFlags == 0xab03 && node.m_uiRevID == 2 && node.m_fSavedTime == 3.5f);
    assert(node.m_kChildRevID.m_pBase[2] == 2 && bound.m_kCenter.y == 5 && bound.m_fRadius == 7);
    for (unsigned flags : {0u, 2u, 18u}) {
        last->m_uFlags = flags;
        trace.begin(0x5a, 1, 1);
        root.UpdateSelectedDownwardPass(trace.data, 8);
        trace.expect(flags == 0 ? "CW" : flags == 2 ? "CWS" : "CWR");
        assert(node.m_kChildRevID.m_pBase[2] == node.m_uiRevID);
        trace.begin(0, 1, 1);
        root.UpdateRigidDownwardPass(trace.data, 8);
        trace.expect(flags ? "CWR" : "CW");
    }
    last->redirect = true;
    trace.begin(0, 0, 0);
    root.UpdateDownwardPass(trace.data, 8);
    trace.expect("WF");
    assert(node.m_usFlags == 0xab01 && node.m_kChildRevID.m_pBase[0] == 77);
    assert(bound.m_fRadius == 7 && node.m_iIndex == 0);
    last->redirect = false;
    node.m_iIndex = 1;
    trace.begin(0, 0, 0);
    root.UpdateDownwardPass(trace.data, 8);
    trace.expect("W");
    assert(node.m_uiRevID == 78 && bound.m_fRadius == 7);
    root.UpdateWorldBound();
    assert(!bound.m_fRadius && bound.m_kCenter.x == 4);
    node.m_iIndex = 2;
    root.UpdateWorldBound();
    assert(bound.m_fRadius == 7);
    node.m_usFlags = 0;
    trace.begin(0, 0, 0);
    root.UpdateControllers(trace.data);
    trace.expect("CAB");
    first->m_uFlags = 2;
    first->expected = last->expected = 9;
    node.m_uFlags = 5;
    trace.begin(1, 0, 0);
    root.UpdateRigidDownwardPass(trace.data, 8);
    trace.expect("CWRR");
    assert(node.m_uiRevID == 78);
}

void checkLODVisibility()
{
    struct Level : NiScreenLODData {
        int GetLODLevel(const NiCamera* camera, NiLODNode* node) const override {
            assert(camera == eye && node == owner);
            ++calls;
            return 5;
        }
        int GetLODIndex(int index) const override {
            assert(index == 3 && owner->m_iIndex == 5);
            return 1;
        }
        NiLODNode* owner;
        NiCamera* eye;
        mutable unsigned calls = 0;
    };
    struct Child : NiAVObject {
        unsigned updates = 0;
        void UpdateDownwardPass(NiUpdateData& data, unsigned flags) override {
            auto* root = static_cast<NiLODNode*>(m_pkParent);
            assert(root->m_kChildRevID.m_pBase[root->m_iIndex] == root->m_uiRevID);
            assert(!flags && data.fTime == 7 && data.pad1 == ((root->m_usFlags >> 1) & 1));
            assert(!(data.pad2 | data.pad3 | data.pad4 | data.pad5));
            ++updates;
        }
    };
    struct Culler : NiCullingProcess {
        Culler() : NiCullingProcess(nullptr) {}
        NiAVObject* last = nullptr;
        unsigned calls = 0;
        void Process(NiAVObject* object) override {
            ++calls;
            last = object;
        }
    } culler;
    NiCamera eye;
    culler.m_pkCamera = &eye;
    NiLODNode node;
    auto* level = new Level;
    level->eye = &eye;
    level->owner = &node;
    node.m_spLODData = level;
    auto* first = new Child;
    auto* last = new Child;
    node.ReplaceNthObject(0, first);
    node.ReplaceNthObject(2, last);
    node.m_fSavedTime = 7;
    assert(DAT_011abdf4 == -1);
    node.OnVisible(culler);
    node.OnVisible(culler);
    assert(culler.calls == 2 && culler.last == last && last->updates == 1);
    DAT_011abdf4 = 3;
    node.OnVisible(culler);
    DAT_011abdf4 = -1;
    assert(culler.calls == 3 && culler.last == first && first->updates == 1);
    node.m_bLODActive = false;
    node.m_usFlags = 0;
    ++node.m_uiRevID;
    node.OnVisible(culler);
    assert(first->updates == 2 && level->calls == 3 && culler.calls == 4);
    node.m_iIndex = 1;
    node.OnVisible(culler);
    node.m_iIndex = -1;
    node.OnVisible(culler);
    assert(culler.calls == 4 && level->calls == 3);
}

void checkSwitchFactories()
{
    const auto live = NiRefObject::ms_lObjectCount;
    for (bool lod : {false, true}) {
        const char* name = lod ? "NiLODNode" : "NiSwitchNode";
        auto factory = lod ? NiLODNode_CreateObject : CreateSwitchNode;
        assert(!FnvNif::FindFactory(name));
        assert(!NiStream::RegisterObjectLoader(name, factory));
        NiPointer<NiObject> object(FnvNif::FindFactory(name)());
        NiStream::UnregisterObjectLoader(name);
        auto* node = static_cast<NiSwitchNode*>(object.m_pObject);
        assert(node->m_iIndex == (lod ? 0 : -1) && node->m_usFlags == 3);
        if (lod) {
            auto* root = static_cast<NiLODNode*>(node);
            assert(root->m_bLODActive && !root->m_spLODData.m_pObject);
            root->m_bLODActive = false;
            auto* data = new NiScreenLODData;
            data->m_kBound.m_fRadius = 5;
            data->m_kWorldBound.m_fRadius = 9;
            root->m_spLODData = data;
        }
        node->ReplaceNthObject(2, new NiSortAdjustNode);
        node->m_usFlags = 0x5432;
        node->m_iIndex = 2;
        node->m_fSavedTime = 9;
        node->m_uiRevID = node->m_kChildRevID.m_pBase[2] = 7;
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        NiPointer<NiObject> objectCopy(object->MakeClone(context));
        auto* copy = static_cast<NiSwitchNode*>(objectCopy.m_pObject);
        assert(map.assigned == 2 && map.entries[0].m_val == copy);
        assert(copy->m_usFlags == 0x5432 && copy->m_iIndex == 2);
        assert(!copy->m_fSavedTime && copy->m_uiRevID == 1);
        assert(copy->m_kChildRevID.m_usSize == 3 && !copy->m_kChildRevID.m_pBase[2]);
        assert(copy->GetActiveChild() && copy->GetActiveChild() != node->GetActiveChild());
        if (lod) {
            auto* root = static_cast<NiLODNode*>(copy);
            auto* data = static_cast<NiScreenLODData*>(root->m_spLODData.m_pObject);
            assert(root->m_bLODActive && data != static_cast<NiLODNode*>(node)->m_spLODData.m_pObject);
            assert(data->m_kBound.m_fRadius == 5 && !data->m_kWorldBound.m_fRadius);
        }
    }
    assert(NiRefObject::ms_lObjectCount == live);
}

void checkSwitchChildren()
{
    NiPointer<NiAVObject> left(new NiAVObject), right(new NiAVObject);
    NiSwitchNode node;
    NiNode& base = node;
    {
        OrderedStreamIO input;
        const unsigned ids[] = {~0u, ~0u, 0, ~0u, 1};
        std::memcpy(input.bytes, ids, sizeof(ids));
        NiStream load;
        load.m_uiNifFileVersion = 0x14020007;
        assert(load.RegisterSaveObject(left.m_pObject));
        assert(load.RegisterSaveObject(right.m_pObject));
        load.m_pkIstr = &input;
        for (unsigned count : {0u, 0u, 3u, 0u})
            load.SetLinkIDCount(count);
        for (auto id : ids)
            load.ReadLinkID();
        load.m_pkIstr = nullptr;
        base.LinkObject(load);
        assert(load.m_uiLinkIndex == 5 && load.m_uiLinkBlockIndex == 4);
    }
    auto& rev = node.m_kChildRevID;
    auto& slots = node.m_kChildren;
    assert(slots.m_usSize == 3 && slots.m_usESize == 2);
    assert(rev.m_usSize == 3 && !rev.m_usESize && !rev.m_pBase[1]);
    assert(left->m_pkParent == &node && right->m_pkParent == &node);
    assert(left->m_uiRefCount == 2 && right->m_uiRefCount == 2);
    node.m_uiRevID = 8;
    rev.SetAt(0, 6);
    rev.SetAt(2, 8);
    node.m_iIndex = 2;
    NiPointer<NiAVObject> removed(left);
    base.RemoveNthObject2(2, &removed.m_pObject);
    assert(removed.m_pObject == right.m_pObject && !right->m_pkParent);
    assert(left->m_uiRefCount == 2 && right->m_uiRefCount == 2);
    assert(node.m_uiRevID == 1 && node.m_iIndex == -1);
    assert(rev.m_usSize == 2 && rev.m_usESize == 1 && rev.m_pBase[0] == 6);
    assert(slots.m_usSize == 2 && slots.m_usESize == 1);
    base.RemoveNthObject2(10, &removed.m_pObject);
    assert(!removed.m_pObject && right->m_uiRefCount == 1);
    base.AttachChildInAvailableSlot(right.m_pObject, true);
    assert(slots.m_usSize == 2 && rev.m_usSize == 3 && !rev.m_pBase[2]);
    node.m_iIndex = 1;
    assert(node.GetActiveChild() == right.m_pObject);
    NiNode parent(0);
    parent.AttachChildInAvailableSlot(right.m_pObject, false);
    assert(right->m_pkParent == &parent && right->m_uiRefCount == 2);
    assert(node.m_iIndex == -1 && slots.m_usSize == 1 && rev.m_usSize == 3);
    base.ReplaceNthObject2(0, right.m_pObject, &removed.m_pObject);
    assert(!parent.m_kChildren.m_usSize && right->m_pkParent == &node);
    assert(!left->m_pkParent && removed.m_pObject == left.m_pObject);
    assert(!rev.m_usESize && !rev.m_pBase[0] && left->m_uiRefCount == 2);
    base.RemoveObject2(right.m_pObject, &removed.m_pObject);
    assert(left->m_uiRefCount == 1 && removed.m_pObject == right.m_pObject);
    assert(!slots.m_usSize && !slots.m_usESize);
    parent.AddObjectAt(0, right.m_pObject);
    parent.AddObjectAt(0, left.m_pObject);
    assert(parent.m_kChildren.m_usSize == 2 && parent.m_kChildren.m_usESize == 2);
    assert(parent.m_kChildren.m_pBase[1].m_pObject == right.m_pObject);
    parent.RemoveNthObject(1);
    assert(!right->m_pkParent && right->m_uiRefCount == 2);
}

void checkLODIdentity()
{
    NiLODNode a, b;
    assert(a.GetRTTI() == &NiLODNode::ms_kRTTI);
    assert(a.GetRTTI()->m_pkBaseRTTI == &NiSwitchNode::ms_kRTTI);
    assert(NiSwitchNode::ms_kRTTI.m_pkBaseRTTI == &NiNode::ms_kRTTI);
    assert(a.IsEqual(&b));
    b.m_usFlags ^= 0xFFFE;
    assert(a.IsEqual(&b));
    b.m_usFlags ^= 1;
    assert(!a.IsEqual(&b));
    b.m_usFlags ^= 1;
    b.m_iIndex = 4;
    assert(!a.IsEqual(&b));
    b.m_iIndex = a.m_iIndex;
    const auto viewer = [&](bool attached) {
        NiViewerStringsArray lines(0, 2);
        a.GetViewerStrings(&lines);
        unsigned i = lines.m_usSize - (attached ? 7u : 5u);
        assert(i < lines.m_usSize);
        for (unsigned j = 0; j < i; ++j)
            _NiFree_00aa10f0(const_cast<char*>(lines.m_pBase[j]));
        checkViewerText(lines.m_pBase[i++], "--- NiSwitchNode ---");
        checkViewerText(lines.m_pBase[i++], "m_iIndex = 0");
        checkViewerText(lines.m_pBase[i++], "m_bUpdateOnlyActive = true");
        checkViewerText(lines.m_pBase[i++], "--- NiLODNode ---");
        if (attached) {
            checkViewerText(lines.m_pBase[i++], "--- NiScreenLODData ---");
            checkViewerText(lines.m_pBase[i++], "Bound = (0, 0, 0) , 0");
            checkViewerText(lines.m_pBase[i++], "World Bound = (0, 0, 0) , 0");
        } else {
            checkViewerText(lines.m_pBase[i++], "NULL LOD Data");
        }
    };
    viewer(false);
    a.m_spLODData = new NiScreenLODData;
    viewer(true);
    assert(!a.IsEqual(&b) && !b.IsEqual(&a));
    b.m_spLODData = new NiRangeLODData;
    assert(a.IsEqual(&b) && b.IsEqual(&a));
    b.m_spLODData = new NiScreenLODData;
    assert(a.IsEqual(&b));
    static_cast<NiScreenLODData*>(b.m_spLODData.m_pObject)->m_kBound.m_fRadius = 5;
    assert(!a.IsEqual(&b));
}

void checkLODStreams()
{
    for (unsigned version : {0x0A000101u, 0x0A000102u, 0x0A00010Bu, 0x0A00010Cu, 0x14020007u}) {
        const bool packed = version < 0x0A000102;
        const bool separate = version >= 0x0A00010C;
        const bool old = version < 0x0A010072;
        OrderedStreamIO input, output;
        input.record(34, false);
        if (old) {
            // Leading group ID, then a zero-length legacy name.
            std::memmove(input.bytes + 4, input.bytes, 84);
            std::memset(input.bytes + 4, 0, 4);
        }
        unsigned pos = old ? 88 : 84;
        const auto write = [&](auto value) {
            std::memcpy(input.bytes + pos, &value, sizeof(value));
            pos += sizeof(value);
        };
        if (packed) {
            const unsigned flags = (0x315u << 6) | 14;
            std::memcpy(input.bytes + 16, &flags, 4);
        } else {
            write(static_cast<unsigned short>(0xA015));
        }
        write(-3);
        if (separate) {
            write(0u);
        } else {
            write(1.f); write(-2.f); write(3.f);
            write(1u); write(2.f); write(8.f);
        }

        NiPointer<NiLODNode> node(new NiLODNode);
        NiPointer<NiLODData> target(new NiScreenLODData);
        NiStream load;
        load.m_uiNifFileVersion = version;
        load.m_BSStreamHeader.uiVersion = 34;
        assert(load.RegisterSaveObject(target.m_pObject));
        load.m_pkIstr = &input;
        node->LoadBinary(load);
        load.m_pkIstr = nullptr;
        assert(input.GetPosition() == pos);
        assert(node->m_iIndex == -3 && node->m_usFlags == (packed ? 0x117 : 0xA017));
        assert(bool(node->m_spLODData.m_pObject) == !separate);
        node->LinkObject(load);
        assert(load.m_uiLinkIndex == (separate ? 3u : 2u));
        auto* installed = node->m_spLODData.m_pObject;
        if (separate) {
            assert(installed == target.m_pObject);
        } else {
            auto* range = static_cast<NiRangeLODData*>(installed);
            assert(range->GetRTTI() == &NiRangeLODData::ms_RTTI && range->m_uiRangeCount == 1);
            assert(range->m_kCenter.y == -2 && range->m_pRanges[0].m_fNearPlane == 2 &&
                   range->m_pRanges[0].m_fFarPlane == 8);
        }

        NiStream save;
        assert(node->RegisterStreamables(save));
        save.m_pkOstr = &output;
        node->SaveBinary(save);
        save.m_pkOstr = nullptr;
        const unsigned char suffix[] = {0x17, static_cast<unsigned char>(packed ? 1 : 0xA0),
                                        0xFD, 0xFF, 0xFF, 0xFF, 1, 0, 0, 0};
        assert(output.GetPosition() == 94 && !std::memcmp(output.bytes + 84, suffix, sizeof(suffix)));

        NiStream truncated;
        truncated.m_uiNifFileVersion = version;
        truncated.m_BSStreamHeader.uiVersion = 34;
        input.m_uiAbsoluteCurrentPos = 0;
        input.limit = pos - 1;
        truncated.m_pkIstr = &input;
        const auto live = NiRefObject::ms_lObjectCount;
        try {
            node->LoadBinary(truncated);
            std::abort();
        } catch (const std::runtime_error&) {
            assert(input.GetPosition() == pos - 1 && node->m_spLODData.m_pObject == installed);
            assert(NiRefObject::ms_lObjectCount == live);
        }
        truncated.m_pkIstr = nullptr;
    }
}

void checkLODLinks(NiScreenLODData& lod)
{
    NiPointer<NiLODNode> node(new NiLODNode);
    NiPointer<NiLODData> previous(new NiRangeLODData);
    node->m_spLODData = previous.m_pObject;
    const auto initial = lod.m_uiRefCount;
    const auto link = [&](unsigned version, unsigned id) {
        OrderedStreamIO input;
        const unsigned ids[] = {~0u, ~0u, id}; // controller, collision, LOD
        std::memcpy(input.bytes, ids, sizeof(ids));
        NiStream load;
        assert(load.RegisterSaveObject(&lod));
        load.m_uiNifFileVersion = version;
        load.m_pkIstr = &input;
        for (int i = 0; i != 4; ++i)
            load.SetLinkIDCount(0);
        for (int i = 0; i != 3; ++i)
            load.ReadLinkID();
        load.m_pkIstr = nullptr;
        node->LinkObject(load);
        assert(load.m_uiLinkBlockIndex == 4);
        assert(load.m_uiLinkIndex == (version < 0x0a00010c ? 2u : 3u));
    };
    link(0x0a00010b, 0);
    assert(node->m_spLODData.m_pObject == previous.m_pObject && previous->m_uiRefCount == 2);
    link(0x0a00010c, 0);
    assert(node->m_spLODData.m_pObject == &lod && previous->m_uiRefCount == 1);
    link(0x14020007, 0);
    assert(lod.m_uiRefCount == initial + 1);
    {
        NiStream save;
        assert(node->RegisterStreamables(save) && !node->RegisterStreamables(save));
        assert(save.GetLinkIDFromObject(node.m_pObject) == 0 && save.GetLinkIDFromObject(&lod) == 1);
    }
    node->m_kLocal.m_Translate.Set(10, 0, 0);
    NiUpdateData update;
    node->UpdateWorldData(update);
    assert(lod.m_kWorldBound.m_kCenter.x == 11 && lod.m_kWorldBound.m_fRadius == 4);
    link(0x14020007, ~0u);
    assert(lod.m_uiRefCount == initial && !node->m_spLODData.m_pObject);
}

void checkScreenLOD()
{
    const char* name = "NiScreenLODData";
    assert(!FnvNif::FindFactory(name));
    assert(!NiStream::RegisterObjectLoader(name, NiScreenLODData_CreateObject));
    auto factory = FnvNif::FindFactory(name);
    assert(factory == NiScreenLODData_CreateObject);
    NiPointer<NiObject> object(factory());
    NiStream::UnregisterObjectLoader(name);
    assert(!FnvNif::FindFactory(name));
    assert(object->GetRTTI() == &NiScreenLODData::ms_RTTI);
    assert(object->GetRTTI()->m_pkBaseRTTI == &NiLODData::ms_RTTI);
    auto& lod = *static_cast<NiScreenLODData*>(object.m_pObject);
    assert(!lod.m_pfProportions && !lod.m_uiProportionCount && lod.GetLODIndex(3) == 0);
    assert(!lod.m_kBound.m_fRadius && !lod.m_kWorldBound.m_fRadius);

    OrderedStreamIO input, output;
    const float bounds[] = {1, -2, 3, 4, 0, 0, 8, 2};
    const unsigned count = 2;
    const float levels[] = {0.5f, 0.25f};
    std::memcpy(input.bytes, bounds, 32);
    std::memcpy(input.bytes + 32, &count, 4);
    std::memcpy(input.bytes + 36, levels, 8);
    NiStream stream;
    stream.m_pkIstr = &input;
    object->LoadBinary(stream);
    stream.m_pkIstr = nullptr;
    stream.m_pkOstr = &output;
    object->SaveBinary(stream);
    stream.m_pkOstr = nullptr;
    assert(input.GetPosition() == 44 && output.GetPosition() == 44);
    assert(!std::memcmp(input.bytes, output.bytes, 44));
    assert(lod.GetLODIndex(-1) == 0 && lod.GetLODIndex(1) == 1 && lod.GetLODIndex(9) == 2);

    CloneTestTable map;
    CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
    NiPointer<NiObject> clone(object->MakeClone(context));
    NiPointer<NiLODData> duplicate(lod.Duplicate());
    assert(!map.assigned);
    for (auto* item : {clone.m_pObject, static_cast<NiObject*>(duplicate.m_pObject)}) {
        auto& copy = *static_cast<NiScreenLODData*>(item);
        assert(!copy.m_kWorldBound.m_fRadius && !copy.m_kWorldBound.m_kCenter.z);
        assert(!lod.IsEqual(item) && copy.m_pfProportions != lod.m_pfProportions);
        copy.m_kWorldBound = lod.m_kWorldBound;
        assert(lod.IsEqual(item));
        copy.m_pfProportions[0] = 0;
        assert(!lod.IsEqual(item));
    }
    NiViewerStringsArray lines(0, 2);
    object->GetViewerStrings(&lines);
    assert(lines.m_usSize == 5);
    checkViewerText(lines.m_pBase[0], "--- NiScreenLODData ---");
    checkViewerText(lines.m_pBase[1], "Bound = (1, -2, 3) , 4");
    checkViewerText(lines.m_pBase[2], "World Bound = (0, 0, 8) , 2");
    checkViewerText(lines.m_pBase[3], "Proportion[0] = 0.5");
    checkViewerText(lines.m_pBase[4], "Proportion[1] = 0.25");
    NiCamera camera;
    auto& f = camera.m_kViewFrustum;
    f.ortho = false;
    f.left = f.bottom = -1;
    f.right = f.top = 1;
    camera.m_fLODAdjust = 1;
    assert(lod.GetLODLevel(&camera, nullptr) == 1);
    f.top = 0;
    assert(lod.GetLODLevel(&camera, nullptr) == 0);
    camera.m_fLODAdjust = 0.125f;
    assert(lod.GetLODLevel(&camera, nullptr) == 2);
    f.ortho = true;
    assert(lod.GetLODLevel(&camera, nullptr) == 0);
    camera.m_fLODAdjust = 0;
    camera.m_kWorld.m_Translate.z = 6;
    assert(lod.GetLODLevel(&camera, nullptr) == 2); // On the surface.
    camera.m_kWorld.m_Translate.z = 7;
    assert(lod.GetLODLevel(&camera, nullptr) == 0);
    NiLODNode node;
    lod.UpdateWorldData(&node);
    assert(!node.requests && lod.m_kWorldBound == lod.m_kBound);

    // Leave a hole and merge two balls into (2,0,0), radius 3.
    NiPointer<NiAVObject> left(new NiAVObject), right(new NiAVObject);
    node.AddObjectAt(0, left.m_pObject);
    node.AddObjectAt(2, right.m_pObject);
    const auto refs = right->m_uiRefCount;
    assert(node.DynamicCast(&NiSwitchNode::ms_kRTTI) == &node);
    assert(!left->DynamicCast(&NiSwitchNode::ms_kRTTI));
    for (int index : {-1, 1, 3, 0x10002}) {
        node.m_iIndex = index;
        assert(!node.GetActiveChild());
    }
    node.m_iIndex = 2;
    assert(node.GetActiveChild() == right.m_pObject && right->m_uiRefCount == refs);
    node.m_iIndex = -1;
    for (auto child : {left.m_pObject, right.m_pObject}) {
        child->EnsureWorldBound();
        auto& ball = child->GetBoundingVolume();
        ball.m_kCenter.Set(child == left.m_pObject ? 0.f : 4.f, 0, 0);
        ball.m_fRadius = 1;
    }
    node.m_kWorld.m_fScale = 2;
    node.m_kWorld.m_Translate.Set(0, 4, 0);
    auto& r = node.m_kWorld.m_Rotate.m_pEntry;
    r[0][0] = r[1][1] = 0;
    r[0][1] = -1;
    r[1][0] = 1;
    lod.m_kBound.m_fRadius = 0;
    lod.m_kWorldBound.m_kCenter.Set(0, 0, 0);
    lod.UpdateWorldData(&node);
    assert(node.requests == 1 && lod.m_kWorldBound.m_fRadius == 3);
    assert(lod.m_kBound.m_fRadius == 1.5f && lod.m_kBound.m_kCenter.x == -2 &&
           lod.m_kBound.m_kCenter.y == -1 && !lod.m_kBound.m_kCenter.z);
    lod.UpdateWorldData(&node);
    assert(node.requests == 1 && lod.m_kWorldBound.m_kCenter.x == 2 &&
           !lod.m_kWorldBound.m_kCenter.y && lod.m_kWorldBound.m_fRadius == 3);
    lod.m_kBound = static_cast<NiScreenLODData*>(clone.m_pObject)->m_kBound;
    checkLODLinks(lod);
    checkLODStreams();
    checkLODIdentity();
    checkBSPNode();
    checkBillboardNode();
    checkSkinData();
    checkSkinPartition();
    checkSkinInstance();
    checkAccumulators();
    checkAGDStreams();
    checkAGDObjects();
    checkSwitchFactories();
    checkLODVisibility();
    checkSwitchTraversal();
    checkSwitchChildren();
    auto* original = lod.m_pfProportions;
    lod.SetProportionCount(2);
    assert(original == lod.m_pfProportions);
    lod.SetProportionCount(4);
    assert(!FnvMemory::Size(original) && !std::memcmp(lod.m_pfProportions, levels, 8));
    lod.SetProportionCount(1);
    assert(lod.m_pfProportions[0] == 0.5f);
    lod.SetProportionCount(0);
    assert(!lod.m_pfProportions && !lod.m_uiProportionCount);
    std::puts("Win32 screen LOD: factory, payload, clone and projection passed");
}
}
