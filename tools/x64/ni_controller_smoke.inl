// Win32 test only. The scene stream provides the RTTI getter and all the
// dispatch methods under test. No animation assets or controller I/O here.
#include "NiTimeController.h"
#include "NiAVObjectPropertyLink.h"

NiTimeController::NiTimeController() = default;
NiTimeController::~NiTimeController() = default;
void NiTimeController::LoadBinary(NiStream&) { std::abort(); }
void NiTimeController::LinkObject(NiStream&) { std::abort(); }
bool NiTimeController::RegisterStreamables(NiStream&) { std::abort(); }
#ifdef FNV_WIN32_TIME_CONTROLLER_IO
void NiTimeController::SaveBinary(NiStream&) { std::abort(); }
bool NiTimeController::IsEqual(NiObject*) const { std::abort(); }
#endif
void NiTimeController::ProcessClone(CloningProcess&) { std::abort(); }
void NiTimeController::Start(float) { std::abort(); }
void NiTimeController::Stop() { std::abort(); }
void NiTimeController::Update(NiUpdateData&) { std::abort(); }
void NiTimeController::SetTarget(NiObjectNET*) { std::abort(); }
#ifndef FNV_WIN32_TIME_CONTROLLER_IO
void NiTimeController::SetGeometry(Mesh53*) { std::abort(); }
void NiTimeController::Unk_28() { std::abort(); }
void NiTimeController::Unk_2B() { std::abort(); }
#endif
float NiTimeController::ComputeScaledTime(float) { std::abort(); }
#ifdef FNV_WIN32_TIME_CONTROLLER_IO
void NiTimeController::OnPreDisplay() { std::abort(); }
#else
void NiTimeController::Unk_2A() { std::abort(); }
void NiTimeController::Unk_2C() { std::abort(); }
#endif

namespace {
static_assert(offsetof(NiObjectNET, m_spControllers) == 0xc);
static_assert(offsetof(NiTimeController, m_spNext) == 0x30);
static_assert(offsetof(NiUpdateData, pad1) == 4 && offsetof(NiUpdateData, pad2) == 5);

struct ControllerTrace {
    NiUpdateData data, before;
    char expectedGate;
    std::string events;

    void begin(char gate, char skipWorld, char duringControllers)
    {
        data.fTime = 3.5f;
        data.pad1 = gate;
        data.pad2 = skipWorld;
        data.pad3 = 0x27;
        data.pad8 = 0x51;
        before = data;
        expectedGate = duringControllers;
        events.clear();
    }
    void record(char event, NiUpdateData& current)
    {
        assert(&current == &data);
        assert(current.pad1 == (event == 'W' ? before.pad1 : expectedGate));
        events += event;
    }
    void expect(const char* order) const
    {
        assert(events == order);
        assert(!std::memcmp(&before, &data, sizeof(data)));
    }
};

struct TracedTimeController final : NiTimeController {
    ControllerTrace& trace;
    char event;
    bool unlinkNext = false;
    TracedTimeController(ControllerTrace& t, char id) : trace(t), event(id) {}
#ifdef FNV_WIN32_TIME_CONTROLLER_IO
    bool TargetIsRequiredType() const override { std::abort(); }
#endif
    void Update(NiUpdateData& data) override
    {
        trace.record(event, data);
        if (unlinkNext)
            m_spNext = nullptr;
    }
};

struct TracedProperty final : NiProperty {
    ControllerTrace& trace;
    NiTListItem<NiPointer<NiProperty>>* cut = nullptr;
    explicit TracedProperty(ControllerTrace& t) : trace(t) {}
    void Update(NiUpdateData& data) override
    {
        assert(m_spControllers);
        trace.record('P', data);
        if (cut)
            cut->m_pkNext = nullptr;
        NiProperty::Update(data);
    }
};

struct ControllerScene final : NiAVObject {
    ControllerTrace& trace;
    explicit ControllerScene(ControllerTrace& t) : trace(t) {}
    void UpdateWorldData(NiUpdateData& data) override
    {
        trace.record('W', data);
        NiAVObject::UpdateWorldData(data);
    }
    void UpdateWorldBound() override
    {
        trace.events += 'B';
        NiAVObject::UpdateWorldBound();
    }
    // The selected slot must not redispatch through a derived rigid slot.
    void UpdateRigidDownwardPass(NiUpdateData&, unsigned) override { std::abort(); }
};

void checkSceneControllers()
{
    constexpr unsigned cached = 0x40000u;
    const auto live = NiRefObject::ms_lObjectCount;
    {
        ControllerTrace trace;
        ControllerScene scene(trace);
        auto install = [&](NiObjectNET& owner, char id) {
            auto* head = new TracedTimeController(trace, id);
            head->IncRefCount(); // NiObjectNET releases this reference.
            owner.m_spControllers = head;
            return head;
        };
        auto* own = install(scene, 'D');
        NiPointer<NiTimeController> tail(new TracedTimeController(trace, 'E'));
#ifdef FNV_WIN32_TIME_CONTROLLER_IO
        assert(!tail->IsTransformController() && !tail->IsGeometryController());
        assert(tail->CanSaveController());
#endif
        own->m_spNext = tail;

        scene.m_uFlags = 0x8000eu | cached;
        scene.UpdatePropertiesDownwardPass(nullptr);
        assert(scene.m_uFlags == 0x8000eu);
        auto* last = new TracedProperty(trace);
        AddPropertyLink(scene, *last);
        AddPropertyLink(scene, *new TracedProperty(trace)); // No controllers.
        AddPropertyLink(scene, *new TracedProperty(trace));
        scene.m_kPropertyList.m_pkHead->m_element = nullptr; // Null list element.
        scene.UpdatePropertiesDownwardPass(nullptr);
        assert(!(scene.m_uFlags & cached));
        install(*last, 'C');

        // A nonempty chain alone cannot enable the cached property pass.
        trace.begin(0, 0, 0);
        scene.UpdateControllers(trace.data);
        trace.expect("DE");
        scene.UpdatePropertiesDownwardPass(nullptr);
        assert(scene.m_uFlags == (0x8000eu | cached));
        auto* first = new TracedProperty(trace);
        AddPropertyLink(scene, *first);
        auto* start = install(*first, 'A');
        NiPointer<NiTimeController> second(new TracedTimeController(trace, 'B'));
        start->m_spNext = second;
        trace.begin(1, 0, 1);
        scene.UpdateTimeControllers(trace.data, false);
        trace.expect("DE");
        trace.begin(0, 0, 0);
        scene.UpdateControllers(trace.data);
        trace.expect("PABPCDE");

        // The property cursor is saved before its callback, but both
        // controller chains advance using the link left after the callback.
        first->cut = scene.m_kPropertyList.m_pkHead;
        auto* resume = first->cut->m_pkNext;
        start->unlinkNext = own->unlinkNext = true;
        trace.begin(1, 0, 1);
        scene.UpdateControllers(trace.data);
        first->cut->m_pkNext = resume;
        first->cut = nullptr;
        trace.expect("PAPCD");
        assert(second->GetRefCount() == 1 && tail->GetRefCount() == 1);

        trace.begin(0, 0, 0);
        scene.UpdateDownwardPass(trace.data, 0);
        trace.expect("WB");
        trace.begin(1, 1, 1);
        scene.UpdateDownwardPass(trace.data, 0);
        trace.expect("PAPCDWB");

        // The selected/rigid paths temporarily replace byte four with bit 3.
        // Bit 2 and byte five control the world step independently.
        scene.m_uFlags = cached | 4;
        trace.begin(0x5a, 0, 0);
        scene.UpdateSelectedDownwardPass(trace.data, 0);
        trace.expect("PAPCDWB");
        scene.m_uFlags |= 8;
        trace.begin(0, 1, 1);
        scene.NiAVObject::UpdateRigidDownwardPass(trace.data, 0);
        trace.expect("PAPCD");
        trace.begin(0, 1, 0);
        scene.UpdateTransformAndBounds(trace.data);
        trace.expect("WB");
        scene.m_uFlags &= ~4u;
        trace.begin(0, 0, 1);
        scene.UpdateSelectedDownwardPass(trace.data, 0);
        trace.expect("PAPCD");
        trace.begin(0, 0, 0);
        scene.UpdateTransformAndBounds(trace.data);
        trace.expect("");
    }
    assert(NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 controllers: property cache, chain order, link changes, update gates and cleanup passed");
}
}
