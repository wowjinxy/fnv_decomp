// The production method reads the NiNode prefix and asks the LOD node to
// refresh its children. Record that request without running an entire scene.
#include "NiPosData.h"
class NiLODNode : public NiNode
{
public:
    NiLODNode() : NiNode(3) {}
    unsigned char switchFields[0x20]{};
    NiPointer<NiLODData> m_spLODData;
    bool RegisterStreamables(NiStream&) override;
    void LinkObject(NiStream&) override;
    void UpdateWorldData(NiUpdateData&) override;
    unsigned requests = 0;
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

namespace {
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
