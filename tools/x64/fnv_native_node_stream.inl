// PC 0x00A5DD40 and 0x00A5E9D0: NiNode follows NiAVObject with the
// child array and the old effect array (effects are consumed but not kept).
#include "fnv_native_stream_bytes.h"

NiNode* NiNode::IsSceneNode() const { return const_cast<NiNode*>(this); }

void NiNode::LoadBinary(NiStream& stream)
{
    NiAVObject::LoadBinary(stream);
    stream.ReadLinkArray();
    stream.ReadLinkArray();
    m_uFlags &= ~0x200000u;
}

void NiNode::LinkObject(NiStream& stream)
{
    NiAVObject::LinkObject(stream);
    const unsigned count = stream.GetLinkID();
    if (count > 0xffffu)
        throw std::length_error("NIF child array exceeds the node layout");
#if defined(_M_IX86)
    // A5E9E7: an empty link array keeps the constructor's reserved slots.
    // In particular NiBSPNode reads both slots even with no linked children.
    if (count)
        m_kChildren.SetSize(count);
#else
    m_kChildren.SetSize(count);
#endif
    for (unsigned i = 0; i < count; ++i) {
        auto* reference = stream.GetLoadedObject();
        auto* child = dynamic_cast<NiAVObject*>(reference);
        if (reference && !child)
            throw std::runtime_error("NIF child reference has the wrong type");
        if (child) {
            if (child->m_pkParent)
                throw std::runtime_error("NIF scene child already has a parent");
            for (auto* parent = this; parent; parent = parent->m_pkParent)
                if (parent == child)
                    throw std::runtime_error("NIF scene contains a child cycle");
        }
#if defined(_M_IX86)
        // A5EA0A: virtual slot 62, including nulls. Switch nodes also
        // initialize the revision entry associated with this exact slot.
        ReplaceNthObject(i, child);
#else
        AddObjectAt(i, child);
#endif
    }
    for (unsigned effects = stream.GetLinkID(); effects; --effects)
        stream.GetLoadedObject();
}

bool NiNode::RegisterStreamables(NiStream& stream)
{
    if (!NiAVObject::RegisterStreamables(stream))
        return false;
    for (unsigned i = 0; i < m_kChildren.m_usSize; ++i)
        if (auto* child = m_kChildren.m_pBase[i].m_pObject)
            child->RegisterStreamables(stream);
    return true;
}

void NiNode::SaveBinary(NiStream& stream)
{
    NiAVObject::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, static_cast<unsigned>(m_kChildren.m_usSize));
    for (unsigned i = 0; i < m_kChildren.m_usSize; ++i)
        stream.SaveLinkID(m_kChildren.m_pBase[i].m_pObject);
    FnvStartup::WriteStreamValue(stream, 0U);
}
