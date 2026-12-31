// Included by fnv_native_scene_stream.cpp. The PC constructor uses
// NiAVObject and 0x00869680 (NiTObjectArray with growth 1), not a copied vtable.
#include "fnv_startup_scene.h"
#include "NiRTTI.h"

namespace {
using ChildPointer = NiPointer<NiAVObject>;
using ChildArrayBase = NiTArray<ChildPointer, NiTNewInterface<ChildPointer>>;
}

const NiRTTI FnvStartup::NiAVObjectRTTI("NiAVObject", &FnvStartup::NiObjectNETRTTI);
const NiRTTI NiNode::ms_kRTTI("NiNode", &FnvStartup::NiAVObjectRTTI);
const NiRTTI* NiNode::GetRTTI() const { return &ms_kRTTI; }

template<> ChildArrayBase::NiTArray(unsigned capacity, unsigned growth)
    : m_pBase(nullptr), m_usMaxSize(static_cast<unsigned short>(capacity)),
      m_usSize(0), m_usESize(0), m_usGrowBy(static_cast<unsigned short>(growth))
{
    if (m_usMaxSize)
        m_pBase = new ChildPointer[m_usMaxSize];
}
template<> ChildArrayBase::~NiTArray() { delete[] m_pBase; }
template<> NiTObjectArray<ChildPointer>::NiTObjectArray(unsigned capacity, unsigned growth)
    : ChildArrayBase(capacity, growth) {}

NiNode::NiNode(unsigned short capacity) : m_kChildren(capacity, 1) {}

NiObject* NiNode_CreateObject() { return new NiNode(0); }

NiNode::~NiNode()
{
    for (unsigned i = 0; i < m_kChildren.m_usSize; ++i)
        if (auto* child = m_kChildren.m_pBase[i].m_pObject)
            child->m_pkParent = nullptr;
    // The child array's destructor releases each reference and the allocation.
}

template<> void ChildArrayBase::SetSize(unsigned requested)
{
    if (requested == m_usMaxSize || requested > 0xffffu)
        return;
    const auto capacity = static_cast<unsigned short>(requested);
    const auto size = capacity < m_usSize ? capacity : m_usSize;
    auto* entries = capacity ? new ChildPointer[capacity] : nullptr;
    unsigned short count = 0;
    for (unsigned i = 0; i < size; ++i)
    {
        entries[i] = m_pBase[i];
        if (entries[i].m_pObject)
            ++count;
    }
    delete[] m_pBase;
    m_pBase = entries;
    m_usMaxSize = capacity;
    m_usSize = size;
    m_usESize = count;
}

#if defined(_M_IX86)
#include "fnv_win32_node_children.inl"
#else
void NiNode::AttachChildInAvailableSlot(NiAVObject* child, bool firstAvailable)
{
    if (!child)
        return;
    unsigned index = m_kChildren.m_usSize;
    if (firstAvailable)
        for (unsigned i = 0; i < index; ++i)
            if (!m_kChildren.m_pBase[i].m_pObject)
            {
                index = i;
                break;
            }
    AddObjectAt(index, child);
}

void NiNode::AddObjectAt(unsigned index, NiAVObject* child)
{
    if (index >= 0xffffu)
        return;
    auto& children = m_kChildren;
    if (index >= children.m_usMaxSize)
    {
        const auto step = children.m_usGrowBy ? children.m_usGrowBy : 1u;
        const auto capacity = index + step < 0xffffu ? index + step : 0xffffu;
        children.SetSize(capacity);
    }
    auto* previous = children.m_pBase[index].m_pObject;
    if (previous != child)
    {
        if (previous)
        {
            previous->m_pkParent = nullptr;
            --children.m_usESize;
        }
        if (child)
        {
            child->m_pkParent = this;
            ++children.m_usESize;
        }
        children.m_pBase[index] = child;
    }
    if (index >= children.m_usSize)
        children.m_usSize = static_cast<unsigned short>(index + 1);
}

void NiNode::RemoveObject2(NiAVObject* child, NiAVObject** removed)
{
    if (removed)
        *removed = nullptr;
    if (!child)
        return;
    for (unsigned i = 0; i < m_kChildren.m_usSize; ++i)
        if (m_kChildren.m_pBase[i].m_pObject == child)
        {
            RemoveNthObject2(i, removed);
            return;
        }
}
void NiNode::RemoveObject(NiAVObject* child) { RemoveObject2(child, nullptr); }
void NiNode::RemoveNthObject2(unsigned index, NiAVObject** removed)
{
    if (removed)
        *removed = nullptr;
    auto& children = m_kChildren;
    if (index >= children.m_usSize)
        return;
    if (auto* child = children.m_pBase[index].m_pObject)
    {
        if (removed)
        {
            child->NiRefObject::IncRefCount();
            *removed = child;
        }
        child->m_pkParent = nullptr;
        children.m_pBase[index] = static_cast<NiAVObject*>(nullptr);
        --children.m_usESize;
    }
    while (children.m_usSize && !children.m_pBase[children.m_usSize - 1].m_pObject)
        --children.m_usSize;
}
void NiNode::RemoveNthObject(unsigned index) { RemoveNthObject2(index, nullptr); }
void NiNode::ReplaceNthObject2(unsigned index, NiAVObject* child, NiAVObject** removed)
{
    auto& children = m_kChildren;
    auto* previous = index < children.m_usSize ? children.m_pBase[index].m_pObject : nullptr;
    if (removed)
    {
        if (previous)
            previous->NiRefObject::IncRefCount();
        *removed = previous;
    }
    AddObjectAt(index, child);
}
void NiNode::ReplaceNthObject(unsigned index, NiAVObject* child) { ReplaceNthObject2(index, child, nullptr); }
#endif
