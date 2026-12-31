// The test is single threaded: instrument acquisition and use the native
// release. This does not exercise contention or the physics runtime.
#include "ni_collision_fixture.inl"
#include "fnv_win32_assign_collision.inl"
#include "fnv_win32_clone_properties.inl"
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

void checkCloneAttachments()
{
    const auto live = NiRefObject::ms_lObjectCount;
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
