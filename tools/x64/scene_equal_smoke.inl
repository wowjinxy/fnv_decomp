// Test the production Win32 scene comparisons using real nodes and lists.
// Leaf methods expose ordering and short-circuit behavior to the test.
#include <limits>
#include "NiCollisionObject.h"
#include "NiRTTI.h"
#include "menu_collision_equal.inl"

// Only the real collision equality method is under test. The isolated
// scene binary does not load the physics or collision streaming providers.
NiCollisionObject::NiCollisionObject() : m_pkSceneObject(nullptr) {}
const NiRTTI* NiCollisionObject::GetRTTI() const {
    static const NiRTTI type("NiCollisionObject", &NiObject::ms_RTTI);
    return &type;
}
void NiCollisionObject::LoadBinary(NiStream&) { std::abort(); }
void NiCollisionObject::LinkObject(NiStream&) { std::abort(); }
void NiCollisionObject::SaveBinary(NiStream&) { std::abort(); }
bool NiCollisionObject::RegisterStreamables(NiStream&) { std::abort(); }
void NiCollisionObject::GetViewerStrings(NiViewerStringsArray*) { std::abort(); }
void NiCollisionObject::AddViewerStrings(NiViewerStringsArray*) { std::abort(); }
void NiCollisionObject::SetSceneObject(NiAVObject*) { std::abort(); }
void NiCollisionObject::Unk_24(NiUpdateData&) { std::abort(); }
void NiCollisionObject::Unk25() { std::abort(); }
void NiCollisionObject::vf38() { std::abort(); }
void NiCollisionObject::vf39() { std::abort(); }

namespace {
struct ComparisonExtra final : NiExtraData {
    int id;
    explicit ComparisonExtra(int value) : id(value) {}
    bool IsGeometryController() override { return id >= 0; }
    bool IsEqual(NiObject* other) const override {
        return id == static_cast<ComparisonExtra*>(other)->id;
    }
};

struct ComparisonControl final : NiTimeController {
    int id;
    mutable unsigned calls = 0;
    explicit ComparisonControl(int value) : id(value) {}
    bool IsEqual(NiObject* other) const override {
        ++calls;
        return id == static_cast<ComparisonControl*>(other)->id;
    }
};

struct ComparisonProperty final : NiProperty {
    int id;
    mutable unsigned calls = 0;
    explicit ComparisonProperty(int value) : id(value) {}
    enum NiProperty::Type GetType() const override { return SHADE; }
    bool IsEqual(NiObject* other) const override {
        ++calls;
        return id == static_cast<ComparisonProperty*>(other)->id;
    }
};

void checkSceneEquality()
{
    NiPointer<NiNode> left(new NiNode(0)), right(new NiNode(3));
    auto& a = *left.m_pObject;
    auto& b = *right.m_pObject;
    auto same = [&] { return static_cast<NiObject&>(a).IsEqual(&b); };
    assert(!a.IsEqual(nullptr) && same());
    b.m_uFlags ^= 0x40;
    b.m_kWorld.m_fScale = 2;
    assert(same());
    b.m_uFlags ^= 1;
    assert(!same());
    b.m_uFlags ^= 1;
    for (auto& row : b.m_kLocal.m_Rotate.m_pEntry)
        for (auto& cell : row) {
            float old = cell;
            cell += 1;
            assert(!same());
            cell = old;
        }
    auto& xyz = b.m_kLocal.m_Translate;
    for (auto* v : {&xyz.x, &xyz.y, &xyz.z, &b.m_kLocal.m_fScale}) {
        float old = *v;
        *v = std::numeric_limits<float>::quiet_NaN();
        assert(!same() && !b.IsEqual(&b));
        *v = old;
    }
    xyz.y = -0.0f;
    assert(same());
    a.SetName(NiFixedString("scene equality"));
    assert(!same());
    b.SetName(NiFixedString("scene equality"));
    assert(same());

    auto extra = [](NiNode& node, int value) {
        auto* item = new ComparisonExtra(value);
        item->NiRefObject::IncRefCount();
        node.m_ppkExtra[node.m_usExtraDataSize++] = item;
        return item;
    };
    assert(a.SetExtraDataSize(3) && b.SetExtraDataSize(3));
    auto* first = extra(a, 1);
    extra(b, -1);
    assert(!same()); // left index 0 is selected, right has no selected item
    auto* other = extra(b, 1);
    assert(same());
    extra(a, -1);
    extra(a, 2);
    auto* last = extra(b, 2);
    assert(same());
    std::swap(other->id, last->id);
    assert(!same());
    std::swap(other->id, last->id);
    assert(first->NiRefObject::GetRefCount() == 1);

    auto controller = [](NiNode& node) {
        auto* head = new ComparisonControl(1);
        head->NiRefObject::IncRefCount();
        node.m_spControllers = head;
        return head;
    };
    auto* ca = controller(a);
    auto* cb = controller(b);
    ca->m_spNext = new ComparisonControl(2);
    assert(!same() && ca->calls == 0);
    auto* tail = new ComparisonControl(3);
    cb->m_spNext = tail;
    assert(!same() && ca->calls == 1);
    tail->id = 2;
    assert(same());

    auto* shared = new ComparisonProperty(1);
    a.AttachProperty(static_cast<NiObject*>(shared));
    assert(!same());
    b.AttachProperty(static_cast<NiObject*>(shared));
    assert(same() && shared->calls == 1);
    a.AttachProperty(static_cast<NiObject*>(new ComparisonProperty(2)));
    auto* prop = new ComparisonProperty(3);
    b.AttachProperty(static_cast<NiObject*>(prop));
    assert(!same());
    prop->id = 2;
    assert(same());
    a.m_kPropertyList.m_pkHead->m_element = nullptr;
    assert(!same());
    b.m_kPropertyList.m_pkHead->m_element = nullptr;
    assert(same());

    a.m_spCollisionObject = new NiCollisionObject;
    assert(!same() && !b.IsEqual(&a));
    b.m_spCollisionObject = new NiCollisionObject;
    assert(!same());
    // 00A81060 tests the left owner against the right *object*, not its owner.
    a.m_spCollisionObject->m_pkSceneObject = &a;
    assert(same() && !b.IsEqual(&a));
    b.m_spCollisionObject->m_pkSceneObject = &b;
    assert(same() && b.IsEqual(&a));

    NiPointer<NiNode> child(new NiNode(0)), match(new NiNode(0));
    a.AddObjectAt(2, child.m_pObject);
    assert(!same());
    b.AddObjectAt(2, match.m_pObject);
    assert(same());
    match->m_kLocal.m_fScale = 3;
    assert(a.NiAVObject::IsEqual(&b) && !same());
    match->m_kLocal.m_fScale = 1;
    assert(same() && shared->NiRefObject::GetRefCount() == 2);
}
}
