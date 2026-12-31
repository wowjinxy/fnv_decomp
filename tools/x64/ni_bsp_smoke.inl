#include "fnv_win32_bsp_node.inl"

namespace {
void checkBSPNode()
{
    const auto live = NiRefObject::ms_lObjectCount;
    const char* name = "NiBSPNode";
    assert(!FnvNif::FindFactory(name));
    assert(!NiStream::RegisterObjectLoader(name, NiBSPNode_CreateObject));
    auto factory = FnvNif::FindFactory(name);
    assert(factory == NiBSPNode_CreateObject);
    {
        NiPointer<NiObject> object(factory());
        auto* node = static_cast<NiBSPNode*>(object.m_pObject);
        assert(node->GetRTTI()->m_pkBaseRTTI == &NiNode::ms_kRTTI);
        assert(!node->m_kChildren.m_usSize && node->m_kChildren.m_usMaxSize == 2);
        assert(!node->m_kChildren.m_usGrowBy);
        const float zero[4]{};
        auto& model = node->m_kModelPlane;
        auto& world = node->m_kWorldPlane;
        assert(!std::memcmp(&model, zero, 16) && !std::memcmp(&world, zero, 16));
        OrderedStreamIO input, output;
        input.record(34, false);
        const float fields[4] = {-1.5f, 2.f, 3.f, 7.25f};
        std::memcpy(input.bytes + 84, fields, 16);
        NiStream load;
        load.m_uiNifFileVersion = 0x14020007;
        load.m_BSStreamHeader.uiVersion = 34;
        load.m_pkIstr = &input;
        object->LoadBinary(load);
        load.m_pkIstr = nullptr;
        assert(input.GetPosition() == 100);
        object->LinkObject(load);
        assert(node->m_kChildren.m_usMaxSize == 2 && !node->m_kChildren.m_usSize);
        assert(!std::memcmp(&model, fields, 16) && !std::memcmp(&world, zero, 16));
        world.m_fConstant = -1;
        NiStream save;
        save.m_BSStreamHeader.uiVersion = 34;
        save.m_pkOstr = &output;
        object->SaveBinary(save);
        save.m_pkOstr = nullptr;
        assert(output.GetPosition() == 100 && !std::memcmp(output.bytes, input.bytes, 100));

        NiViewerStringsArray lines(0, 2);
        node->GetViewerStrings(&lines);
        assert(lines.m_usSize >= 3);
        unsigned i = lines.m_usSize - 3;
        for (unsigned j = 0; j < i; ++j)
            _NiFree_00aa10f0(const_cast<char*>(lines.m_pBase[j]));
        checkViewerText(lines.m_pBase[i++], "--- NiBSPNode ---");
        checkViewerText(lines.m_pBase[i++], "(-1.5,2,3), 7.25");
        checkViewerText(lines.m_pBase[i++], "(0,0,0), -1");

        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        NiPointer<NiObject> copy(object->MakeClone(context));
        assert(copy.m_pObject != node && map.assigned == 1 && map.entries[0].m_val == copy.m_pObject);
        assert(copy->IsEqual(node) && !static_cast<NiBSPNode*>(copy.m_pObject)->m_kWorldPlane.m_fConstant);
        model.z += 1;
        assert(!copy->IsEqual(node));
    }
    {
        struct Culler : NiCullingProcess {
            Culler() : NiCullingProcess(nullptr) {}
            NiAVObject* items[2]{};
            unsigned count = 0;
            void Process(NiAVObject* child) override {
                assert(count < 2);
                items[count++] = child;
            }
        } culler;
        NiCamera eye;
        culler.m_pkCamera = &eye;
        NiBSPNode node;
        auto& plane = node.m_kWorldPlane;
        plane.m_kNormal = 1;
        plane.m_fConstant = 2;
        eye.m_kWorld.m_Translate.Set(2, 0, 0);
        node.OnVisible(culler);
        assert(!culler.count);
        auto* a = new NiAVObject;
        auto* b = new NiAVObject;
        node.ReplaceNthObject(0, a);
        node.ReplaceNthObject(1, b);
        a->m_uFlags = b->m_uFlags = 0;
        for (float x : {1.f, 2.f, 3.f}) {
            eye.m_kWorld.m_Translate.x = x;
            eye.m_kWorld.m_Rotate.m_pEntry[0][0] = 1;
            culler.count = 0;
            node.OnVisible(culler);
            // Exact tie uses column 0 as a point: 1 - 2 is still negative.
            assert(culler.count == 2 && culler.items[0] == (x > 2 ? a : b));
            assert(culler.items[1] == (x > 2 ? b : a));
        }
        a->m_uFlags |= 1;
        culler.count = 0;
        node.OnVisible(culler);
        assert(culler.count == 1 && culler.items[0] == b);
    }
    {
        struct Child : NiAVObject {
            NiMatrix3 rotation;
            NiPoint3 shift;
            unsigned calls = 0;
            void ApplyTransform(const NiMatrix3& r, const NiPoint3& t, bool left) override {
                assert(left);
                ++calls;
                rotation = r;
                shift = t;
            }
        };
        NiBSPNode node;
        auto* child = new Child;
        node.ReplaceNthObject(1, child);
        auto& local = node.m_kLocal;
        const float turn[3][3] = {{0,-1,0}, {1,0,0}, {0,0,1}};
        std::memcpy(local.m_Rotate.m_pEntry, turn, sizeof turn);
        local.m_Translate.Set(1, 2, 3);
        local.m_fScale = 2;
        auto& model = node.m_kModelPlane;
        auto& world = node.m_kWorldPlane;
        model.m_kNormal = 3;
        model.y = 2;
        model.z = 4;
        model.m_fConstant = 5;
        NiUpdateData data{};
        node.UpdateWorldData(data);
        assert(world.m_kNormal == -2 && world.y == 3 && world.z == 4 && world.m_fConstant == 26);

        NiMatrix3 stretch;
        const float scale[3][3] = {{2,0,0}, {0,3,0}, {0,0,4}};
        std::memcpy(stretch.m_pEntry, scale, sizeof scale);
        node.ApplyTransform(stretch, local.m_Translate, true);
        assert(child->calls == 1 && child->rotation.m_pEntry[0][0] == 3 &&
               child->rotation.m_pEntry[1][1] == 2 && child->rotation.m_pEntry[2][2] == 4);
        assert(child->shift.x == 3 && child->shift.y == -1 && child->shift.z == 6);
        assert(model.m_kNormal == 1 && model.y == 1 && model.z == 1 && model.m_fConstant == 13);
        // When Inverse fails the game still applies its output, the adjugate.
        stretch.m_pEntry[2][2] = 0;
        node.ApplyTransform(stretch, local.m_Translate, false);
        assert(child->calls == 2 && child->rotation.m_pEntry[2][2] == 0);
        assert(model.m_kNormal == 0 && model.y == 0 && model.z == 6 && model.m_fConstant == 31);
    }
    NiStream::UnregisterObjectLoader(name);
    assert(!FnvNif::FindFactory(name) && NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 BSP: factory, plane stream, viewer, clone, transforms and visibility passed");
}
}
