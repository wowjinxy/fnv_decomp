// The Win32 NiNode unit provides these two nonvirtual parent calls.
// Keep the existing fastcall signatures for range and switch callers.

// @fnv 0x00a5e1f0
void __fastcall NiNode_UpdateRigidDownwardPass(NiNode* node, int, NiUpdateData& data, unsigned flags)
{
    const char saved = data.pad1;
    data.pad1 = (node->m_uFlags >> 3) & 1;
    node->UpdateTimeControllers(data, true);
    data.pad1 = saved;
    if (node->m_uFlags & 4)
        node->UpdateWorldData(data);
    flags |= node->m_uFlags & 1;
    const unsigned count = node->m_kChildren.m_usSize;
    for (unsigned i = 0; i < count; ++i) {
        auto* child = node->m_kChildren.m_pBase[i].m_pObject;
        if (child && (child->m_uFlags & 2))
            child->UpdateRigidDownwardPass(data, flags);
    }
}

namespace fnv_00a5e280 {
// @fnv 0x00a5e280
void __fastcall UpdateChildControllers(NiNode* node, int, NiUpdateData& data)
{
    node->UpdateTimeControllers(data, true);
    const unsigned count = node->m_kChildren.m_usSize;
    for (unsigned i = 0; i < count; ++i) {
        if (auto* child = node->m_kChildren.m_pBase[i].m_pObject)
            child->UpdateControllers(data);
    }
}
}
