#include "fnv_win32_billboard_factory.inl"
#include "billboard_bodies.inl"
#include "fnv_win32_billboard.inl"

namespace {
void checkBillboardNode()
{
    const auto live = NiRefObject::ms_lObjectCount;
    const char* name = "NiBillboardNode";
    assert(!FnvNif::FindFactory(name));
    assert(!NiStream::RegisterObjectLoader(name, NiBillboardNode_CreateObject));
    auto factory = FnvNif::FindFactory(name);
    assert(factory == NiBillboardNode_CreateObject);
    {
        NiPointer<NiObject> object(factory());
        auto* node = static_cast<NiBillboardNode*>(object.m_pObject);
        assert(node->GetRTTI()->m_pkBaseRTTI == &NiNode::ms_kRTTI);
        assert(node->m_usFlags == 9 && node->m_fSavedTime == 0);
        node->m_usFlags = 0xe00c;
        node->m_fSavedTime = 42;
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        NiPointer<NiObject> copy(object->MakeClone(context));
        auto* clone = static_cast<NiBillboardNode*>(copy.m_pObject);
        assert(map.assigned == 1 && map.entries[0].m_val == clone && clone != node);
        assert(clone->m_usFlags == 0xe00c && !clone->m_fSavedTime);
        clone->m_usFlags = 4;
        assert(copy->IsEqual(node));
        node->SetMode_0051d000(1);
        assert(node->m_usFlags == 0xe009 && !copy->IsEqual(node));
        NiViewerStringsArray lines(0, 2);
        object->GetViewerStrings(&lines);
        assert(lines.m_usSize >= 2);
        unsigned i = lines.m_usSize - 2;
        for (unsigned j = 0; j < i; ++j)
            _NiFree_00aa10f0(const_cast<char*>(lines.m_pBase[j]));
        checkViewerText(lines.m_pBase[i++], "--- NiBillboardNode ---");
        checkViewerText(lines.m_pBase[i++], "m_eMode = ROTATE_ABOUT_UP");
    }
    for (unsigned version : {0x0a000101u, 0x0a000102u, 0x14020007u}) {
        const bool legacy = version < 0x0a000102;
        OrderedStreamIO input, output;
        input.record(34, false);
        if (version < 0x14010001)
            std::memset(input.bytes, 0, 4);
        unsigned short flags = 0xa105;
        std::memcpy(input.bytes + (legacy ? 12 : 84), &flags, 2);
        const unsigned group = version < 0x0a010072 ? 4 : 0;
        if (group) {
            std::memmove(input.bytes + group, input.bytes, 86);
            std::memset(input.bytes, 0xff, group);
        }
        NiPointer<NiObject> object(factory());
        NiStream load;
        load.m_uiNifFileVersion = version;
        load.m_BSStreamHeader.uiVersion = 34;
        load.m_pkIstr = &input;
        object->LoadBinary(load);
        load.m_pkIstr = nullptr;
        assert(input.GetPosition() == group + (legacy ? 84u : 86u));
        object->LinkObject(load);
        const unsigned short expected = (legacy ? (flags >> 6) : flags) | 8;
        assert(static_cast<NiBillboardNode*>(object.m_pObject)->m_usFlags == expected);
        NiStream save;
        save.m_BSStreamHeader.uiVersion = 34;
        save.m_pkOstr = &output;
        object->SaveBinary(save);
        save.m_pkOstr = nullptr;
        assert(output.GetPosition() == 86 && !std::memcmp(output.bytes + 84, &expected, 2));
    }
    {
        struct Child : NiAVObject {
            unsigned calls = 0;
            float time = 0;
            int enable = -1;
            void UpdateDownwardPass(NiUpdateData& update, unsigned flags) override {
                assert(!flags && !(update.pad2 | update.pad3 | update.pad4 | update.pad5));
                ++calls;
                time = update.fTime;
                enable = update.pad1;
            }
        };
        struct Culler : NiCullingProcess {
            Culler() : NiCullingProcess(nullptr) {}
            unsigned seen = 0;
            void Process(NiAVObject* object) override {
                auto* child = static_cast<Child*>(object);
                assert(child->calls == seen + 1);
                ++seen;
            }
        } culler;
        NiCamera eye;
        culler.m_pkCamera = &eye;
        NiBillboardNode node;
        node.UpdateWorldBound();
        assert(!node.m_kWorldBound);
        auto* child = new Child;
        node.ReplaceNthObject(1, child);
        node.m_kWorld.m_Translate.Set(3, 4, 0);
        node.UpdateWorldBound();
        auto& bound = node.GetBoundingVolume();
        assert(bound.m_kCenter.x == 3 && bound.m_kCenter.y == 4 && bound.m_fRadius == 5);
        node.UpdateWorldBound();
        assert(bound.m_fRadius == 5);
        node.m_fSavedTime = 13;
        const auto& r = node.m_kWorld.m_Rotate.m_pEntry;
        eye.m_kWorld.m_Translate.Set(-1, 0, 0);
        for (unsigned mode : {0, 1, 2, 3, 4, 5, 6, 7}) {
            node.m_usFlags = mode | ((mode & 1) ? 8 : 0);
            node.OnVisible(culler);
            assert(culler.seen == mode + 1 && child->time == 13 && child->enable == (mode & 1));
            if (mode < 5)
                assert(r[0][2] == -1 && r[1][1] == 1 && r[2][0] == 1);
            else if (mode == 5)
                assert(r[0][1] == -1 && r[1][0] == -1 && r[2][2] == 1);
            else
                assert(r[0][0] == 1 && r[1][1] == 1 && r[2][2] == 1);
        }
        eye.m_kWorld.m_Translate.Set(0, 5, 0);
        node.m_usFlags = 1;
        node.OnVisible(culler);
        assert(r[0][0] == 1 && r[2][2] == 1);
        node.m_usFlags = 4;
        node.OnVisible(culler);
        // The quarter turn includes sin/cos and a rounded (1 - cos) + cos.
        const float quarter[3][3] = {{0,1,0}, {0,0,1}, {1,0,0}};
        for (unsigned i = 0; i < 3; ++i)
            for (unsigned j = 0; j < 3; ++j)
                assert(std::fabs(r[i][j] - quarter[i][j]) < 1.e-6f);
        eye.m_kWorld.m_Translate.Set(0, 0, 0);
        node.OnVisible(culler);
        assert(r[0][0] == 1 && r[1][1] == 1 && r[2][2] == 1);
    }
    {
        NiNode parent(0);
        auto* node = new NiBillboardNode;
        parent.ReplaceNthObject(0, node);
        const float turn[3][3] = {{0,-1,0}, {1,0,0}, {0,0,1}};
        std::memcpy(parent.m_kWorld.m_Rotate.m_pEntry, turn, sizeof turn);
        parent.m_kWorld.m_Translate.Set(1, 2, 3);
        parent.m_kWorld.m_fScale = 2;
        node->m_kLocal.m_Translate.Set(2, 1, 3);
        node->m_kLocal.m_fScale = 3;
        NiCamera eye;
        eye.m_kWorld.m_Translate.Set(-1, 7, 9);
        const auto& t = node->m_kWorld.m_Translate;
        const auto& r = node->m_kWorld.m_Rotate.m_pEntry;
        node->m_usFlags = 1;
        node->RotateToCamera(&eye);
        assert(t.x == -1 && t.y == 6 && t.z == 9 && node->m_kWorld.m_fScale == 6);
        assert(r[1][2] == 1 && r[0][1] == -1 && r[2][0] == -1);
        node->m_usFlags = 5;
        node->RotateToCamera(&eye);
        assert(r[0][0] == -1 && r[1][1] == 1 && r[2][2] == 1);
    }
    {
        NiBillboardNode node;
        NiUpdateData data{};
        data.fTime = 21;
        data.pad1 = 0;
        node.UpdateDownwardPass(data, 0);
        assert(node.m_usFlags == 1 && node.m_fSavedTime == 21);
        data.fTime = 22;
        data.pad1 = 1;
        node.UpdateSelectedDownwardPass(data, 0);
        assert(data.pad1 == 1 && node.m_usFlags == 1 && node.m_fSavedTime == 22);
        data.fTime = 23;
        node.UpdateRigidDownwardPass(data, 0);
        assert(data.pad1 == 1 && node.m_usFlags == 1 && node.m_fSavedTime == 23);
        node.UpdateDownwardPass(data, 0);
        assert(node.m_usFlags == 9 && node.m_fSavedTime == 23);
    }
    NiStream::UnregisterObjectLoader(name);
    assert(!FnvNif::FindFactory(name) && NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 billboard: loader, clone, flags, viewer, 8 modes, bounds and child replay passed");
}
}
