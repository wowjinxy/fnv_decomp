// Exercise the loader on the scene stream with the game's allocator and
// compiled matrix and sphere providers. Record warnings instead of opening UI.
#include "skin_stream_bodies.inl"
NiMessageBoxCallback g_niMessageBox = nullptr;

namespace {
void checkSkinData()
{
    const auto live = NiRefObject::ms_lObjectCount;
    const char* name = "NiSkinData";
    assert(!FnvNif::FindFactory(name));
    assert(!NiStream::RegisterObjectLoader(name, NiSkinData_CreateObject));
    auto factory = FnvNif::FindFactory(name);
    assert(factory == NiSkinData_CreateObject);
    for (unsigned version : {0x04000000u, 0x04000001u, 0x04010009u, 0x0401000du,
                             0x0a010064u, 0x0a010065u, 0x14020007u}) {
        const bool linked = version == 0x04000001 || version == 0x04010009 ||
                            version == 0x0401000d || version == 0x0a010064;
        const bool group = version == 0x0a010064 || version == 0x0a010065;
        const bool weighted = version != 0x0401000d;
        OrderedStreamIO input;
        unsigned size = 0;
        auto put = [&](auto v) {
            assert(size + sizeof(v) < sizeof(input.bytes));
            std::memcpy(input.bytes + size, &v, sizeof(v));
            size += sizeof(v);
        };
        if (group)
            put(0xffffffffu);
        for (int i = 1; i <= 13; ++i)
            put(float(-i));
        put(1u);
        if (linked)
            put(0u);
        if (version >= 0x0401000d)
            put(static_cast<unsigned char>(weighted));
        for (int i = 1; i <= 17; ++i)
            put(float(i));
        put(static_cast<unsigned short>(weighted ? 2 : 0));
        if (weighted) {
            put(static_cast<unsigned short>(0xbeef)); put(.25f);
            put(static_cast<unsigned short>(2)); put(.75f);
        }
        if (version == 0x04010009)
            put(static_cast<unsigned char>(1));
        input.limit = size;
        NiPointer<NiObject> partition(new NiNode(0));
        NiPointer<NiObject> api(factory());
        auto* skin = static_cast<NiSkinData*>(api.m_pObject);
        assert(!skin->m_pBoneData && !skin->m_spPartition.m_pObject);
        assert(api->GetRTTI()->m_pkBaseRTTI == &NiObject::ms_RTTI);
        NiStream stream;
        stream.m_uiNifFileVersion = version;
        stream.m_uiNifFileUserDefinedVersion = 11;
        assert(stream.RegisterSaveObject(partition.m_pObject));
        stream.m_pkIstr = &input;
        api->LoadBinary(stream);
        stream.m_pkIstr = nullptr;
        assert(input.GetPosition() == size && !stream.m_uiLastError);
        assert(stream.m_kLinkIDs.m_uiUsed == unsigned(linked) && !stream.m_uiLinkIndex);
        assert(skin->m_uiBoneCount == 1 && !skin->m_spPartition.m_pObject);
        assert(skin->m_kSkinTransform.m_fScale == -13 && skin->m_kSkinTransform.m_Translate.y == -11);
        const auto refs = partition->m_uiRefCount;
        api->LinkObject(stream);
        assert(stream.m_uiLinkIndex == unsigned(linked));
        assert(skin->m_spPartition.m_pObject == (linked ? partition.m_pObject : nullptr));
        assert(partition->m_uiRefCount == refs + unsigned(linked));
        auto& bone = skin->m_pBoneData[0];
        assert(bone.m_kSkinToBoneTransform.m_fScale == 13 && bone.m_kBound.m_fRadius == 17);
        assert(bool(bone.m_pkVertexWeights) == weighted);
        if (weighted) {
            assert(bone.m_usVertexWeightCount == 2);
            assert(bone.m_pkVertexWeights[0].m_usBoneIndex == 0xbeef);
            assert(bone.m_pkVertexWeights[1].m_fWeight == .75f);
        }
        OrderedStreamIO output;
        NiStream save;
        save.m_pkOstr = &output;
        api->SaveBinary(save);
        save.m_pkOstr = nullptr;
        assert(output.GetPosition() == (weighted ? 139u : 127u));
        if (version == 0x14020007)
            assert(size == 139 && !std::memcmp(input.bytes, output.bytes, size));
        NiPointer<NiObject> copy(factory());
        save.m_pkIstr = &output;
        output.m_uiAbsoluteCurrentPos = 0;
        copy->LoadBinary(save);
        save.m_pkIstr = nullptr;
        assert(copy->IsEqual(skin) && skin->IsEqual(copy.m_pObject));
        assert(!skin->IsEqual(partition.m_pObject));
        ++bone.m_kBound.m_fRadius;
        assert(!copy->IsEqual(skin));
        --bone.m_kBound.m_fRadius;
        if (weighted) {
            bone.m_pkVertexWeights[1].m_fWeight = .5f;
            assert(!copy->IsEqual(skin));
            auto* p = bone.m_pkVertexWeights;
            skin->FreeWeights();
            assert(!bone.m_pkVertexWeights && !FnvMemory::Size(p));
        }
        auto* p = skin->m_pBoneData;
        api = static_cast<NiObject*>(nullptr);
        assert(!FnvMemory::Size(p) && partition->m_uiRefCount == refs);
    }
    {
        static unsigned warnings;
        warnings = 0;
        g_niMessageBox = [](const char* text, const char* title, int flags) {
            assert(!std::strcmp(title, "Old Version") && !flags);
            assert(!std::strcmp(text, "Tester: Model.nif contains old skin info and needs to be re-exported."));
            ++warnings;
            return 0;
        };
        NiStream old;
        old.m_uiNifFileUserDefinedVersion = 10;
        std::memcpy(old.m_BSStreamHeader.pAuthor, "Tester", 7);
        const char rat[] = "meshes\\creatures\\rat\\MANGE.nif";
        std::memcpy(old.m_acFileName, rat, sizeof(rat));
        CheckSkinVersion(old, 1);
        assert(!old.m_uiLastError && !warnings);
        std::memcpy(old.m_acFileName, "Model.nif", 10);
        CheckSkinVersion(old, 0);
        CheckSkinVersion(old, 1);
        CheckSkinVersion(old, 1);
        assert(old.m_uiLastError == 3 && warnings == 1);
        g_niMessageBox = nullptr;
    }
    NiStream::UnregisterObjectLoader(name);
    assert(!FnvNif::FindFactory(name) && NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 skin data: factory, links, seven versions, weights, equality, warnings and release passed");
}

// Keep the partition test double confined to its +08 count and the normal
// NiObject virtuals. The real NiSkinPartition loader is a separate unit.
struct SkinTestPartition : NiObject { unsigned count = 7; };
static_assert(offsetof(SkinTestPartition, count) == 8);

void checkSkinInstance()
{
    const auto live = NiRefObject::ms_lObjectCount;
    const char* name = "NiSkinInstance";
    assert(!FnvNif::FindFactory(name));
    assert(!NiStream::RegisterObjectLoader(name, NiSkinInstance_CreateObject));
    auto factory = FnvNif::FindFactory(name);
    assert(factory == NiSkinInstance_CreateObject);
    for (auto version : {0x0a010064u, 0x0a010065u, 0x14020007u}) {
        NiPointer<NiObject> api(factory()), dataOwner(NiSkinData_CreateObject()), part(new SkinTestPartition);
        NiPointer<NiAVObject> root(new NiNode(0)), left(new NiNode(0)), right(new NiNode(0));
        auto* data = static_cast<NiSkinData*>(dataOwner.m_pObject);
        auto* skin = static_cast<NiSkinInstance*>(api.m_pObject);
        assert(api->GetRTTI() == &NiSkinInstance::ms_kRTTI && api->GetRTTI()->m_pkBaseRTTI == &NiObject::ms_RTTI);
        assert(skin->unk18 == -1 && !skin->unk1C && !skin->unk20 && !skin->unk24 && !skin->unk28 && !skin->unk30);
        data->m_uiBoneCount = 2;
        data->m_pBoneData = AllocateSkinRecords<SkinBoneData>(2);
        std::memset(&data->m_kSkinTransform, 0, sizeof(data->m_kSkinTransform));
        std::memset(data->m_pBoneData, 0, 2 * sizeof(SkinBoneData));
        root->SetName(NiFixedString("Root"));
        left->SetName(NiFixedString("Zed"));
        right->SetName(NiFixedString("Alpha"));
        const bool legacy = version < 0x0a010065;
        if (legacy)
            data->m_spPartition = part;
        NiStream stream;
        stream.m_uiNifFileVersion = version;
        for (auto* p : {dataOwner.m_pObject, part.m_pObject, static_cast<NiObject*>(root.m_pObject),
                        static_cast<NiObject*>(left.m_pObject), static_cast<NiObject*>(right.m_pObject)})
            assert(stream.RegisterSaveObject(p));
        const auto rootRefs = root->m_uiRefCount, boneRefs = left->m_uiRefCount;
        const auto dataRefs = data->m_uiRefCount, partRefs = part->m_uiRefCount;
        OrderedStreamIO input, output;
        unsigned words[7], n = 0;
        if (version < 0x0a010072)
            words[n++] = 0xffffffffu;
        words[n++] = 0;
        if (!legacy)
            words[n++] = 1;
        for (auto id : {2u, 2u, 3u, 4u})
            words[n++] = id;
        input.limit = n * 4;
        std::memcpy(input.bytes, words, input.limit);
        stream.m_pkIstr = &input;
        api->LoadBinary(stream);
        stream.m_pkIstr = nullptr;
        assert(input.GetPosition() == input.limit && stream.m_kLinkIDBlocks.m_uiUsed == 1);
        assert(stream.m_kLinkIDs.m_uiUsed == (legacy ? 4u : 5u) && !stream.m_uiLinkIndex);
        api->LinkObject(stream);
        assert(stream.m_uiLinkIndex == stream.m_kLinkIDs.m_uiUsed && stream.m_uiLinkBlockIndex == 1);
        assert(skin->m_pSkinData.m_pObject == data && skin->m_pRootParent == root.m_pObject);
        assert(skin->m_ppBones[0] == left.m_pObject && skin->m_ppBones[1] == right.m_pObject);
        assert(skin->m_pkSkinMeshPartition.m_pObject == (legacy ? nullptr : part.m_pObject));
        api->PostLinkObject(stream);
        assert(!data->m_spPartition.m_pObject && skin->m_pkSkinMeshPartition.m_pObject == part.m_pObject);
        assert(root->m_uiRefCount == rootRefs && left->m_uiRefCount == boneRefs);
        assert(data->m_uiRefCount == dataRefs + 1 && part->m_uiRefCount == partRefs + !legacy);
        stream.m_pkOstr = &output;
        api->SaveBinary(stream);
        stream.m_pkOstr = nullptr;
        const unsigned expected[] = {0, 1, 2, 2, 3, 4};
        assert(output.GetPosition() == sizeof(expected) && !std::memcmp(output.bytes, expected, sizeof(expected)));
        {
            NiStream save;
            assert(api->RegisterStreamables(save) && !api->RegisterStreamables(save));
            assert(save.GetLinkIDFromObject(data) == 1 && save.GetLinkIDFromObject(part.m_pObject) == 2);
            assert(save.GetLinkIDFromObject(root.m_pObject) == 3);
            assert(save.GetLinkIDFromObject(right.m_pObject) > save.GetLinkIDFromObject(left.m_pObject));
        }
        NiViewerStringsArray lines(0, 2);
        api->GetViewerStrings(&lines);
        assert(lines.m_usSize == 12);
        assert(!std::strcmp(lines.m_pBase[3], "--- NiSkinInstance ---"));
        assert(!std::strcmp(lines.m_pBase[4], "Root Parent = Root"));
        assert(!std::strcmp(lines.m_pBase[5], "Hardware partitions = 7"));
        assert(!std::strcmp(lines.m_pBase[6], "Bone Count = 2"));
        assert(std::strstr(lines.m_pBase[7], "0 = Alpha (") && std::strstr(lines.m_pBase[8], "1 = Zed ("));
        for (unsigned j = 0; j < lines.m_usSize; ++j)
            _NiFree_00aa10f0(const_cast<char*>(lines.m_pBase[j]));
        for (bool remapRoot : {true, false}) {
            CloneTestTable map;
            CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
            assert(api->MakeClone(context) == skin && !map.allocated);
            auto* key = remapRoot ? root.m_pObject : left.m_pObject;
            key->NiObject::CopyMemberData(remapRoot ? right.m_pObject : nullptr, context);
            NiPointer<NiObject> clone(api->MakeClone(context));
            auto* copy = static_cast<NiSkinInstance*>(clone.m_pObject);
            assert(copy != skin && map.assigned == 2 && map.entries[1].m_val == copy);
            assert(copy->m_pRootParent == (remapRoot ? right.m_pObject : root.m_pObject));
            auto** bones = copy->m_ppBones;
            assert(bones != skin->m_ppBones && bones[0] == (remapRoot ? left.m_pObject : nullptr));
            assert(bones[1] == right.m_pObject && left->m_uiRefCount == boneRefs);
            assert(clone->IsEqual(skin) && api->IsEqual(copy) && !api->IsEqual(data));
            copy->m_pkSkinMeshPartition = static_cast<NiObject*>(nullptr);
            assert(!clone->IsEqual(skin) && !api->IsEqual(copy));
            clone = static_cast<NiObject*>(nullptr);
            assert(!FnvMemory::Size(bones) && data->m_uiRefCount == dataRefs + 1);
        }
        auto** bones = skin->m_ppBones;
        api = static_cast<NiObject*>(nullptr);
        assert(!FnvMemory::Size(bones) && data->m_uiRefCount == dataRefs);
        assert(part->m_uiRefCount == partRefs - legacy && root->m_uiRefCount == rootRefs);
    }
    NiStream::UnregisterObjectLoader(name);
    assert(!FnvNif::FindFactory(name) && NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 skin instance: loader, bone links, shared owners, clone map, viewer and release passed");
}
}
