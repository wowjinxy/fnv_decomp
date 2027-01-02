// The test is single threaded: instrument acquisition and use the native
// release. This does not exercise contention or the physics runtime.
#include "ni_collision_fixture.inl"
#include "fnv_win32_assign_collision.inl"
#include "fnv_win32_clone_properties.inl"
#include "fnv_win32_remove_property.inl"
RecursiveSpinLock g_scenePropertyLock;
void RecursiveSpinLock::Lock(const char* name)
{
    assert(!name && this == &g_scenePropertyLock && !m_uiOwningThreadID);
    m_uiOwningThreadID = m_uiRecursionCount = 1;
}

namespace {
struct CloneProbe final : NiProperty {
    bool rejected = false;
    unsigned calls = 0;
    NiProperty* result = this;
    enum NiProperty::Type GetType() const override { return rejected ? COUNT : SHADE; }
    NiObject* MakeClone(CloningProcess&) override {
        assert(g_scenePropertyLock.m_uiRecursionCount == 1);
        ++calls;
        return result;
    }
};
struct CollisionProbe final : NiCollisionObject {
    unsigned calls = 0;
    void SetSceneObject(NiAVObject* node) override {
        assert(node && node->m_spCollisionObject.m_pObject == this);
        ++calls;
        NiCollisionObject::SetSceneObject(node);
    }
};
}

static void checkRemoveProperty()
{
    struct Probe final : NiProperty {
        NiAVObject* owner;
        mutable unsigned calls = 0;
        mutable bool prepend = false;
        bool* released = nullptr;
        explicit Probe(NiAVObject* scene) : owner(scene) {}
        enum NiProperty::Type GetType() const override {
            assert(GetRefCount() >= 2); // list + temporary, even with no outside hold
            ++calls;
            if (prepend) {
                prepend = false;
                AddPropertyLink(*owner, *const_cast<Probe*>(this));
            }
            return SHADE;
        }
        ~Probe() override {
            if (released) {
                auto& list = owner->m_kPropertyList;
                assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);
                *released = true;
            }
        }
    };

    NiPointer<NiAVObject> scene(new NiAVObject);
    auto& list = scene->m_kPropertyList;
    NiPointer<Probe> older(new Probe(scene.m_pObject)), newer(new Probe(scene.m_pObject));
    NiPointer<NiAlphaProperty> alpha(new NiAlphaProperty);
    scene->RemoveProperty(NiProperty::SHADE);
    AddPropertyLink(*scene.m_pObject, *older.m_pObject);
    AddPropertyLink(*scene.m_pObject, *newer.m_pObject);
    AddPropertyLink(*scene.m_pObject, *alpha.m_pObject);
    scene->RemoveProperty(NiProperty::COUNT);
    assert(!newer->calls && !older->calls);
    scene->RemoveProperty(NiProperty::FOG);
    assert(!newer->calls && !older->calls);
    scene->RemoveProperty(NiProperty::SHADE);
    assert(newer->calls == 1 && !older->calls && newer->GetRefCount() == 1);
    assert(list.m_kItemCount.m_uiCount == 2 && list.m_pkHead->m_pkNext == list.m_pkTail);
    assert(list.m_pkTail->m_pkPrev == list.m_pkHead && list.m_pkTail->m_element.m_pObject == older.m_pObject);
    list.m_pkHead->m_element = nullptr;
    scene->RemoveProperty(NiProperty::SHADE);
    assert(older->calls == 1 && older->GetRefCount() == 1);
    assert(list.m_pkHead == list.m_pkTail && !list.m_pkTail->m_pkNext && list.m_kItemCount.m_uiCount == 1);
    list.m_pkHead->m_element = alpha.m_pObject;
    scene->RemoveProperty(NiProperty::MATERIAL);
    assert(list.m_kItemCount.m_uiCount == 1 && alpha->GetRefCount() == 2);
    AddPropertyLink(*scene.m_pObject, *older.m_pObject);
    auto* before = list.m_pkHead;
    older->prepend = true;
    scene->RemoveProperty(NiProperty::SHADE);
    assert(list.m_pkHead == before && !before->m_pkPrev && list.m_kItemCount.m_uiCount == 2);
    scene->RemoveProperty(NiProperty::SHADE);
    assert(!list.m_pkHead->m_pkPrev && list.m_pkHead == list.m_pkTail);
    scene->RemoveProperty(NiProperty::ALPHA);
    assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);
    bool released = false;
    auto* last = new Probe(scene.m_pObject);
    last->released = &released;
    AddPropertyLink(*scene.m_pObject, *last);
    scene->RemoveProperty(NiProperty::SHADE);
    assert(released);
    std::puts("Win32 property removal: identity, list order, virtual reentry and release passed");
}

void checkCloneAttachments()
{
    const auto live = NiRefObject::ms_lObjectCount;
    checkRemoveProperty();
    assert(live == NiRefObject::ms_lObjectCount);
    {
        NiPointer<NiAVObject> src(new NiAVObject), dest(new NiAVObject);
        NiPointer<NiAlphaProperty> alpha(new NiAlphaProperty);
        NiPointer<CloneProbe> leading(new CloneProbe);
        NiPointer<CloneProbe> middle(new CloneProbe), invalid(new CloneProbe), badCopy(new CloneProbe);
        invalid->rejected = true;
        badCopy->result = invalid.m_pObject;
        AddPropertyLink(*src.m_pObject, *alpha.m_pObject);
        AddPropertyLink(*src.m_pObject, *invalid.m_pObject);
        AddPropertyLink(*src.m_pObject, *middle.m_pObject);
        AddPropertyLink(*src.m_pObject, *badCopy.m_pObject);
        AddPropertyLink(*src.m_pObject, *alpha.m_pObject);
        AddPropertyLink(*src.m_pObject, *leading.m_pObject);
        AddPropertyLink(*src.m_pObject, *middle.m_pObject);
        src->m_kPropertyList.m_pkHead->m_element = nullptr;
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        assert(!treeCloneActive);
        treeCloneActive = 1;
        src->CopyMembers_00a5ac90(dest.m_pObject, context);
        treeCloneActive = 0;
        assert(!g_scenePropertyLock.m_uiRecursionCount && !g_scenePropertyLock.m_uiOwningThreadID);
        assert(map.assigned == 2 && map.entries[0].m_val == dest.m_pObject);
        auto& list = dest->m_kPropertyList;
        assert(list.m_kItemCount.m_uiCount == 4);
        assert(list.m_pkHead->m_element.m_pObject == leading.m_pObject && leading->calls == 1);
        auto* first = list.m_pkHead->m_pkNext->m_element.m_pObject;
        assert(first && first != alpha.m_pObject && first == map.entries[1].m_val);
        assert(list.m_pkTail->m_element.m_pObject == first && first->GetRefCount() == 2);
        assert(list.m_pkTail->m_pkPrev->m_element.m_pObject == middle.m_pObject);
        assert(middle->calls == 1 && invalid->calls == 0 && badCopy->calls == 1);
        assert(middle->GetRefCount() == 3 && alpha->GetRefCount() == 3);
        dest = nullptr;
        assert(middle->GetRefCount() == 2);
        NiPointer<CollisionProbe> c(new CollisionProbe);
        src->AssignCollisionObject(c.m_pObject);
        src->AssignCollisionObject(c.m_pObject);
        assert(c->calls == 1 && c->GetRefCount() == 2 && c->m_pkSceneObject == src.m_pObject);
        src->AssignCollisionObject(nullptr);
        assert(c->calls == 1 && c->GetRefCount() == 1 && c->m_pkSceneObject == src.m_pObject);
    }
    assert(live == NiRefObject::ms_lObjectCount);
    std::puts("Win32 clone attachments: ordering, filters, remap, collision ownership and release passed");
}
