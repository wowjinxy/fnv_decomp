// Only geometry submission is recorded. These untested geometry slots
// must never be reached. No renderer/device or default property SDM here.
#include "NiGeometryData.h"
#include "ni_accumulator_bodies.inl"
NiPropertyState::NiPropertyState() throw() : m_aspProps{} {}
#define UNUSED_GEOM_SLOT(signature) signature { std::abort(); }
UNUSED_GEOM_SLOT(void NiGeometry::LoadBinary(NiStream&))
UNUSED_GEOM_SLOT(void NiGeometry::LinkObject(NiStream&))
UNUSED_GEOM_SLOT(void NiGeometry::ProcessClone(CloningProcess&))
UNUSED_GEOM_SLOT(void NiGeometry::SetSelectiveUpdateFlags(bool&, bool, bool&))
UNUSED_GEOM_SLOT(void NiGeometry::UpdatePropertiesDownwardPass(NiPropertyState*))
UNUSED_GEOM_SLOT(void NiGeometry::UpdateWorldBound())
UNUSED_GEOM_SLOT(void NiGeometry::OnVisible(NiCullingProcess&))
UNUSED_GEOM_SLOT(void NiGeometry::PurgeRendererData(NiRenderer*))
UNUSED_GEOM_SLOT(void NiGeometry::RenderImmediate(NiRenderer*))
UNUSED_GEOM_SLOT(void NiGeometry::RenderWithRenderer(NiRenderer*))
UNUSED_GEOM_SLOT(void NiGeometry::ReplaceModelData(NiGeometryData*))
UNUSED_GEOM_SLOT(void NiGeometry::CalculateNormals())
UNUSED_GEOM_SLOT(void NiGeometry::CalculateConsistency(bool))
UNUSED_GEOM_SLOT(const NiRTTI* NiGeometry::GetRTTI() const)
UNUSED_GEOM_SLOT(bool NiGeometry::RegisterStreamables(NiStream&))
UNUSED_GEOM_SLOT(void NiGeometry::SaveBinary(NiStream&))
UNUSED_GEOM_SLOT(bool NiGeometry::IsEqual(NiObject*) const)
UNUSED_GEOM_SLOT(void NiGeometry::GetViewerStrings(NiViewerStringsArray*))
UNUSED_GEOM_SLOT(void NiGeometry::ApplyTransform(const NiMatrix3&, const NiPoint3&, bool))
#undef UNUSED_GEOM_SLOT

namespace {
struct DrawTrace {
    NiGeometry* order[8]{};
    unsigned count = 0;
    NiRenderer* expected = nullptr;
    NiVisibleArray* redirect = nullptr;
    NiGeometry** replacement = nullptr;
};

struct DrawProbe final : NiGeometry {
    DrawTrace& trace;
    NiAlphaProperty alpha;
    NiBound bound;
    explicit DrawProbe(DrawTrace& log) : trace(log)
    {
        m_PropertyState.m_aspProps[0] = &alpha;
        alpha.m_uFlags = 1;
        m_kWorldBound = reinterpret_cast<FourComponentFloatVector*>(&bound);
        m_uFlags = 0;
    }
    ~DrawProbe() override
    {
        m_kWorldBound = nullptr;
        m_PropertyState.m_aspProps[0] = nullptr;
    }
    void RenderImmediate(NiRenderer* renderer) override
    {
        assert(renderer == trace.expected && trace.count < 8);
        trace.order[trace.count++] = this;
        if (trace.redirect) {
            trace.redirect->items = trace.replacement;
            trace.redirect->count = 1;
            trace.redirect = nullptr;
            NiRenderer::ms_pRenderer = nullptr;
        }
    }
};

void checkAccumulators()
{
    static_assert(std::is_abstract_v<NiAccumulator>);
    const auto live = NiRefObject::ms_lObjectCount;
    assert(!NiRenderer::ms_pRenderer);
    for (const char* name : {"NiAlphaAccumulator", "NiClusterAccumulator"}) {
        assert(!FnvNif::FindFactory(name));
        assert(!NiStream::RegisterObjectLoader(name, CreateNiAlphaAccumulator));
        auto factory = FnvNif::FindFactory(name);
        assert(factory == CreateNiAlphaAccumulator);
        NiPointer<NiObject> owner(factory());
        auto* alpha = static_cast<NiAlphaAccumulator*>(owner.m_pObject);
        NiAccumulator* api = alpha;
        assert(api->GetRTTI() == &NiAlphaAccumulator::ms_kRTTI);
        assert(!alpha->m_pkCamera && !alpha->m_kItemsToSortAndRender && !alpha->m_ppkItems);
        assert(!alpha->m_iMaxItems && !alpha->m_iNumItems && !alpha->m_pfDepths);
        assert(alpha->m_bObserveNoSortHint && !alpha->m_bSortByClosestPoint && !alpha->m_bInterfaceSort);
        assert(api->vf9c(19));
        api->vfa0();
        NiCamera camera;
        camera.m_kWorld.m_Rotate.m_pEntry[1][0] = 2;
        camera.m_kWorld.m_Rotate.m_pEntry[2][0] = -1;
        camera.m_kWorld.m_Translate.x = 500;
        api->StartAccumulating(&camera);
        DrawTrace log;
        DrawProbe first(log), second(log), third(log);
        first.bound.m_kCenter.Set(4, 2, 3);
        first.bound.m_fRadius = 6;
        second.bound.m_kCenter.Set(-3, 3, 0);
        second.bound.m_fRadius = 1;
        third.bound.m_kCenter.Set(1, 0, 4);
        third.bound.m_fRadius = 4;
        first.m_kWorld.m_Translate.y = 15;
        second.m_kWorld.m_Translate.y = -4;
        third.m_kWorld.m_Translate.y = 6;
        auto& list = alpha->m_kItems;
        first.alpha.m_uFlags = 0;
        assert(api->RegisterObject(&first) && log.count == 1 && log.order[0] == &first);
        first.alpha.m_uFlags = 0x2001;
        assert(api->RegisterObject(&first) && log.count == 2);
        alpha->m_bObserveNoSortHint = false;
        first.m_uFlags = 0x40;
        assert(api->RegisterObject(&first) && log.count == 3);
        first.m_uFlags = 0;
        assert(api->RegisterObject(&first) && log.count == 3);
        NiGeometry* items[] = {&second, &third};
        NiVisibleArray visible{items, 2};
        api->RegisterObjectArray(&visible);
        assert(list.m_kItemCount.m_uiCount == 3 && list.m_pkHead->m_element == &first);
        assert(list.m_pkTail->m_element == &third && list.m_pkTail->m_pkPrev->m_element == &second);
        assert(!first.m_uiRefCount && !third.m_uiRefCount && !camera.m_uiRefCount);
        alpha->m_iCurrItem = 77;
        api->FinishAccumulating();
        assert(alpha->m_pkCamera == &camera && !alpha->m_ppkItems && alpha->m_iCurrItem == 77);
        alpha->Sort();
        assert(alpha->m_iMaxItems == 3 && alpha->m_iNumItems == 3);
        auto** sorted = alpha->m_ppkItems;
        auto* depth = alpha->m_pfDepths;
        assert(sorted[0] == &third && sorted[1] == &second && sorted[2] == &first);
        assert(depth[0] == -3 && depth[1] == 3 && depth[2] == 5);
        alpha->m_bSortByClosestPoint = true;
        alpha->Sort();
        assert(sorted[0] == &third && sorted[1] == &first && sorted[2] == &second);
        assert(depth[0] == -7 && depth[1] == -1 && depth[2] == 2);
        alpha->m_bInterfaceSort = true;
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        NiPointer<NiObject> clone(api->MakeClone(context));
        auto* copy = static_cast<NiAlphaAccumulator*>(clone.m_pObject);
        assert(copy != alpha && map.assigned == 1 && map.entries[0].m_val == copy);
        assert(!copy->m_bObserveNoSortHint && copy->m_bSortByClosestPoint && !copy->m_bInterfaceSort);
        assert(!copy->m_pkCamera && !copy->m_kItems.m_pkHead && !copy->m_ppkItems && copy->IsEqual(alpha));
        log.count = 0;
        log.expected = NiRenderer::ms_pRenderer = reinterpret_cast<NiRenderer*>(&log);
        api->FinishAccumulating();
        assert(log.count == 3 && log.order[0] == &first && log.order[1] == &third && log.order[2] == &second);
        assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount && !alpha->m_pkCamera);
        assert(alpha->m_iNumItems == 3 && alpha->m_iCurrItem == 0 && alpha->m_kItemsToSortAndRender == &list);
        assert(depth[0] == -4 && depth[1] == 6 && depth[2] == 15);
        NiBackToFrontAccumulator back;
        NiAccumulator* base = &back;
        assert(!base->RegisterObject(&first));
        base->StartAccumulating(&camera);
        base->RegisterObjectArray(&visible);
        assert(back.m_kItems.m_kItemCount.m_uiCount == 2);
        back.Sort();
        assert(back.m_pfDepths[0] == -3 && back.m_pfDepths[1] == 3);
        alpha->m_kItemsToSortAndRender = &back.m_kItems;
        api->StartAccumulating(&camera);
        api->RegisterObject(&first);
        api->FinishAccumulating();
        assert(!list.m_pkHead && alpha->m_kItemsToSortAndRender == &back.m_kItems);
        assert(back.m_kItems.m_kItemCount.m_uiCount == 2 && back.m_kItems.m_pkHead->m_element == &second);
        assert(alpha->m_ppkItems == sorted && alpha->m_pfDepths == depth && alpha->m_iMaxItems == 3);
        assert(log.count == 5 && log.order[3] == &third && log.order[4] == &second);
        log.redirect = &visible;
        NiGeometry* alternate[] = {&first, &first};
        log.replacement = alternate;
        first.alpha.m_uFlags = second.alpha.m_uFlags = 0;
        api->RegisterObjectArray(&visible);
        assert(!NiRenderer::ms_pRenderer && log.count == 7 && log.order[5] == &second && log.order[6] == &first);
        assert(!list.m_pkHead && !first.m_uiRefCount && !second.m_uiRefCount);
        owner = static_cast<NiObject*>(nullptr);
        assert(!FnvMemory::Size(sorted) && !FnvMemory::Size(depth));
        assert(back.m_kItems.m_pkHead->m_element == &second);
        NiStream::UnregisterObjectLoader(name);
        assert(!FnvNif::FindFactory(name));
    }
    assert(live == NiRefObject::ms_lObjectCount);
    std::puts("Win32 accumulator: both names, clone flags, queue, three sort modes, dispatch and ownership passed");
}
}
