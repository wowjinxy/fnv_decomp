#include "fnv_win32_hk_attribute_cleanup.inl"
#include "hkxNode.h"

static_assert(sizeof(hkxNode) == 0x48 && sizeof(SceneObjectRef) == 4);
static_assert(sizeof(SceneMatrix) == 64 && sizeof(SceneAnnotation) == 8);
static_assert(offsetof(SceneAnnotation, description) == 4);
static_assert(offsetof(hkxNode, m_name) == 0x14 && offsetof(hkxNode, m_object) == 0x18);
static_assert(offsetof(hkxNode, m_keyFrames) == 0x1c && offsetof(hkxNode, m_children) == 0x28);
static_assert(offsetof(hkxNode, m_annotations) == 0x34 && offsetof(hkxNode, m_userProperties) == 0x40);
static_assert(offsetof(hkxNode, m_selected) == 0x44);

template<> inline hkArray<SceneAnnotation>::~hkArray() {
    HkAttributes::destroyArray(*this);
}
template<> inline hkArray<SceneMatrix>::~hkArray() {
    HkAttributes::destroyArray(*this);
}
template<> inline hkArray<hkxNode*>::~hkArray() {
    auto& heap = hkMemoryRouter::getInstance().heap();
    auto** children = m_data;
    const int count = m_iElementCount;
    for (int i = 0; i < count; ++i) {
        if (children[i])
            children[i]->removeReference();
        children[i] = nullptr;
    }
    m_iElementCount = 0;
    if (!(m_iCapacityState & 0x80000000u))
        heap.bufFree(m_data, getCapacity() * sizeof(hkxNode*));
    m_data = nullptr;
    m_iCapacityState = 0x80000000u;
}

// @fnv 0x00e3ed80
// Reverse declaration order: strings, annotations, children, keys, object,
// name and finally the group storage owned by hkxAttributeHolder.
hkxNode::~hkxNode() throw() {
}
