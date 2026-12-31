// Exercise the actual sort-node methods with a culler that replaces its list.
namespace {
struct SortTestCuller : NiCullingProcess
{
    explicit SortTestCuller(NiSortAdjustNode* root) : NiCullingProcess(nullptr), node(root)
    {
        m_pkVisibleSet = &before;
    }
    NiSortAdjustNode* node;
    NiAVObject* items[3]{};
    SortVisiblePrefix before{nullptr, 1};
    SortVisiblePrefix after{items, 1};
    void Process(NiAVObject* child) override
    {
        node->m_eSortingMode ^= 1;
        assert(after.count < 3);
        m_pkVisibleSet = &after;
        items[after.count++] = child;
    }
};

void checkSortAdjustNode()
{
    const auto live = NiRefObject::ms_lObjectCount;
    const char* name = "NiSortAdjustNode";
    assert(!FnvNif::FindFactory(name));
    assert(NiStream::RegisterObjectLoader(name, NiSortAdjustNode_CreateObject) == 0);
    auto factory = FnvNif::FindFactory(name);
    assert(factory == NiSortAdjustNode_CreateObject);
    {
        NiPointer<NiObject> object(factory());
        auto* node = static_cast<NiSortAdjustNode*>(object.m_pObject);
        assert(node->GetRTTI()->m_pkBaseRTTI == &NiNode::ms_kRTTI);
        assert(!node->m_eSortingMode && !node->GetNumChildren());
        node->m_eSortingMode = -3;
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        NiPointer<NiObject> copy(object->MakeClone(context));
        assert(map.assigned == 1 && map.entries[0].m_val == copy.m_pObject);
        assert(copy.m_pObject != node && copy->IsEqual(node));
        node->m_eSortingMode = 1;
        assert(!copy->IsEqual(node));
        node->EnsureWorldBound();
        reinterpret_cast<NiBound*>(node->m_kWorldBound)->m_fRadius = 1.f;
        NiPointer<NiAVObject> child(new NiAVObject);
        node->AddObjectAt(0, child.m_pObject);
        for (int mode : {0, 1, -1, 2}) {
            SortTestCuller culler(node);
            culler.items[0] = node;
            node->m_eSortingMode = mode;
            const unsigned flags = mode == 1 ? 0x8000eu : 0x8004eu;
            node->m_uFlags = child->m_uFlags = flags;
            node->OnVisible(culler);
            assert(culler.after.count == 2 && culler.items[1] == child.m_pObject);
            assert(node->m_uFlags == flags && child->m_uFlags == (flags ^ 0x40u));
        }
    }
    for (unsigned version : {0x14000003u, 0x14000004u, 0x14020007u}) {
        for (int mode : {-7, 0, 1, 2, 0x7fffffff}) {
            const bool oldLink = version < 0x14000004;
            OrderedStreamIO input;
            input.record(34, false);
            // Parent is 84 bytes. Legacy empty names use length 0, not a table ID.
            if (version < 0x14010001)
                std::memset(input.bytes, 0, 4);
            std::memcpy(input.bytes + 84, &mode, 4);
            std::memset(input.bytes + 88, 0xff, 4);
            NiPointer<NiObject> object(factory());
            NiStream load;
            load.m_uiNifFileVersion = version;
            load.m_BSStreamHeader.uiVersion = 34;
            load.m_pkIstr = &input;
            object->LoadBinary(load);
            load.m_pkIstr = nullptr;
            assert(input.GetPosition() == (oldLink ? 92u : 88u));
            object->LinkObject(load);
            assert(load.m_uiLinkBlockIndex == 4 && load.m_uiLinkIndex == (oldLink ? 3u : 2u));
            const int expectedMode = mode >= 2 ? 0 : mode;
            assert(static_cast<NiSortAdjustNode*>(object.m_pObject)->m_eSortingMode == expectedMode);
            OrderedStreamIO output, expected;
            expected.record(34, false);
            std::memcpy(expected.bytes + 84, &expectedMode, 4);
            NiStream save;
            save.m_BSStreamHeader.uiVersion = 34;
            save.m_pkOstr = &output;
            object->SaveBinary(save);
            save.m_pkOstr = nullptr;
            assert(output.GetPosition() == 88 && !std::memcmp(output.bytes, expected.bytes, 88));
        }
    }
    NiStream::UnregisterObjectLoader(name);
    assert(!FnvNif::FindFactory(name) && NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 sort adjust: clone, equality, visible list replacement, version gate and bytes passed");
}
}
