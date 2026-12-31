#include "clear_z_bodies.inl"

// The isolated clone check does not enter culling or the renderer.
void BSClearZNode::OnVisible(NiCullingProcess&) { std::abort(); }

void checkClearZNode()
{
    static_assert(sizeof(BSClearZNode) == 0xb8);
    const auto live = NiRefObject::ms_lObjectCount;
    {
        NiPointer<NiObject> owner(new BSClearZNode);
        auto* node = static_cast<BSClearZNode*>(owner.m_pObject);
        auto defaults = [](BSClearZNode* p) {
            const auto* bytes = reinterpret_cast<const unsigned char*>(p);
            float planes[2];
            std::memcpy(planes, bytes + 0xb0, sizeof(planes));
            assert(!bytes[0xac] && !bytes[0xad]);
            assert(planes[0] == 283840.f && planes[1] == 100.f);
        };
        defaults(node);
        auto* bytes = reinterpret_cast<unsigned char*>(node);
        bytes[0xac] = bytes[0xad] = 1;
        const float changed[] = {500.f, 3.f};
        std::memcpy(bytes + 0xb0, changed, sizeof(changed));
        node->m_kLocal.m_fScale = 7.f;
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        NiPointer<NiObject> result(owner->MakeClone(context));
        assert(result.m_pObject != node && result->GetRTTI() == node->GetRTTI());
        assert(result->GetRTTI()->m_pkBaseRTTI == &NiNode::ms_kRTTI);
        auto* copy = static_cast<BSClearZNode*>(result.m_pObject);
        assert(copy->m_kLocal.m_fScale == 7.f && map.entries[0].m_val == copy);
        defaults(copy);
        assert(bytes[0xac] && bytes[0xad] && !std::memcmp(bytes + 0xb0, changed, sizeof(changed)));
    }
    assert(live == NiRefObject::ms_lObjectCount);
    std::puts("Win32 clear-Z: new frustum, parent clone and cleanup passed");
}
