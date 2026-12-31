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

void partitionFixture(OrderedStreamIO& input, unsigned version, unsigned rows, bool optional)
{
    unsigned n = 0;
    auto put = [&](auto v) {
        assert(n + sizeof(v) <= sizeof(input.bytes));
        std::memcpy(input.bytes + n, &v, sizeof(v));
        n += sizeof(v);
    };
    auto word = [&](unsigned short x) { put(x); };
    const bool old = version < 0x0a000112;
    if (version < 0x0a010072)
        put(0xffffffffu);
    put(rows);
    for (unsigned row = 0; row < rows; ++row) {
        const bool strips = row != 0;
        word(3); word(1); word(2); word(strips ? 2 : 0); word(2);
        word(0x1234); word(0x5678);
        if (!old) put(optional);
        if (old || optional) {
            word(4); word(3); word(2);
        }
        if (!old) put(optional);
        if (old || optional)
            for (float weight : {0.f, 1.f, .25f, .75f, .5f, .5f})
                put(weight);
        if (strips) {
            word(3); word(2);
        }
        if (!old) put(optional);
        if (old || optional) {
            word(0); word(1); word(2);
            if (strips) {
                word(2); word(1);
            }
        }
        put(optional && strips);
        if (optional && strips)
            for (unsigned i = 0; i < 6; ++i)
                put(static_cast<unsigned char>(i & 1));
    }
    input.arrays = true;
    input.limit = n;
}

void readPartition(NiObject* api, OrderedStreamIO& input, unsigned version)
{
    NiStream stream;
    stream.m_uiNifFileVersion = version;
    stream.m_pkIstr = &input;
    try {
        api->LoadBinary(stream);
    } catch (...) {
        stream.m_pkIstr = nullptr;
        throw;
    }
    stream.m_pkIstr = nullptr;
    assert(input.GetPosition() == input.limit);
}

void checkSkinPartition()
{
    const auto live = NiRefObject::ms_lObjectCount;
    const char* name = "NiSkinPartition";
    assert(!FnvNif::FindFactory(name));
    assert(!NiStream::RegisterObjectLoader(name, NiSkinPartition_CreateObject));
    auto factory = FnvNif::FindFactory(name);
    assert(factory == NiSkinPartition_CreateObject);
    for (auto version : {0x0a000111u, 0x0a000112u, 0x14020007u})
    for (bool full : {false, true}) {
        if (!full && version < 0x0a000112)
            continue;
        NiPointer<NiObject> api(factory());
        auto* skin = static_cast<NiSkinPartition*>(api.m_pObject);
        assert(!skin->m_pPartitions && skin->GetRTTI()->m_pkBaseRTTI == &NiObject::ms_RTTI);
        OrderedStreamIO input, output, expected;
        partitionFixture(input, version, 2, full);
        readPartition(api.m_pObject, input, version);
        auto* p = skin->m_pPartitions;
        assert(skin->m_uiPartitionCount == 2 && p[0].m_pusBones[1] == 0x5678);
        assert(!p[0].m_pusStripLengths && !p[0].m_pucBonePalette && p[1].GetStripLengthSum() == 5);
        assert(bool(p[0].m_pfWeights) == full && bool(p[1].m_pucBonePalette) == full);
        assert(bool(p[1].m_pusVertexMap) == full && bool(p[1].m_pusTriList) == full && !p[1].m_pkBuffData);
        NiStream save;
        output.arrays = true;
        save.m_pkOstr = &output;
        api->SaveBinary(save);
        save.m_pkOstr = nullptr;
        partitionFixture(expected, 0x14020007, 2, full);
        assert(output.GetPosition() == expected.limit && !std::memcmp(output.bytes, expected.bytes, expected.limit));
        if (full) {
            NiPointer<NiObject> copy(factory());
            readPartition(copy.m_pObject, expected, 0x14020007);
            assert(copy->IsEqual(skin) && skin->IsEqual(copy.m_pObject));
            p[1].m_pusTriList[4]++;
            assert(!copy->IsEqual(skin));
            p[1].m_pusTriList[4]--;
            p[0].m_pfWeights[0] = -0.f;
            assert(!copy->IsEqual(skin));
            p[0].m_pfWeights[0] = 0.f;
            p[1].m_pucBonePalette[5] ^= 1;
            assert(!copy->IsEqual(skin));
        }
        auto& row = p[1];
        void* fields[] = {row.m_pusBones, row.m_pfWeights, row.m_pusVertexMap, row.m_pucBonePalette,
                          row.m_pusTriList, row.m_pusStripLengths, reinterpret_cast<char*>(p) - 4};
        for (auto* ptr : fields)
            assert(!ptr || FnvMemory::Size(ptr));
        api = static_cast<NiObject*>(nullptr);
        for (auto* ptr : fields)
            assert(!ptr || !FnvMemory::Size(ptr));
    }
    for (unsigned rows : {0u, 2u}) {
        NiPointer<NiObject> api(factory());
        OrderedStreamIO input;
        partitionFixture(input, 0x14020007, rows, true);
        if (rows)
            --input.limit;
        bool failed = false;
        try { readPartition(api.m_pObject, input, 0x14020007); }
        catch (const std::runtime_error&) { failed = true; }
        assert(failed == bool(rows));
    }
    NiStream::UnregisterObjectLoader(name);
    assert(!FnvNif::FindFactory(name) && NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 skin partition: factory, strips, legacy, sparse, bytes, equality, truncation and release passed");
}

void checkDismemberSkin(NiSkinInstance& base, NiStream& stream)
{
    using Skin = BSDismemberSkinInstance;
    const char* name = "BSDismemberSkinInstance";
    assert(!FnvNif::FindFactory(name));
    assert(!NiStream::RegisterObjectLoader(name, BSDismemberSkinInstance_CreateObject));
    auto factory = FnvNif::FindFactory(name);
    assert(factory == BSDismemberSkinInstance_CreateObject);
    auto* data = static_cast<NiSkinData*>(base.m_pSkinData.m_pObject);
    const auto refs = data->m_uiRefCount;
    {
        auto** bones = new NiAVObject*[2]{base.m_ppBones[0], base.m_ppBones[1]};
        auto* rows = new Skin::Partition[1]{};
        NiPointer<NiObject> decal(new Skin(data, base.m_pRootParent, bones, rows, 1));
        auto* skin = static_cast<Skin*>(decal.m_pObject);
        assert(skin->bVisiblePartitions == 1 && skin->GetField38() == rows);
        assert(skin->m_ppBones == bones && skin->m_pRootParent == base.m_pRootParent);
        assert(!skin->m_pkSkinMeshPartition.m_pObject && data->m_uiRefCount == refs + 1);
        decal = static_cast<NiObject*>(nullptr);
        assert(!FnvMemory::Size(bones) && !FnvMemory::Size(rows) && data->m_uiRefCount == refs);
    }
    for (unsigned n : {0u, 2u}) {
        NiPointer<NiObject> instance(factory());
        auto* skin = static_cast<Skin*>(instance.m_pObject);
        assert(!skin->uiPartitionDataArraySize && !skin->pPartitionDataArray);
        assert(skin->GetRTTI()->m_pkBaseRTTI == &NiObject::ms_RTTI);
        OrderedStreamIO input, output;
        const unsigned wire[] = {0, 1, 2, 2, 3, 4, n, 0x12340101, 0x56780002};
        input.limit = 28 + n * 4;
        std::memcpy(input.bytes, wire, input.limit);
        input.dismemberRows = true;
        NiStream load;
        load.m_uiNifFileVersion = 0x14020007;
        for (unsigned i = 0; i < 5; ++i)
            assert(load.RegisterSaveObject(stream.m_kObjects.m_pBase[i].m_pObject));
        load.m_pkIstr = &input;
        instance->LoadBinary(load);
        load.m_pkIstr = nullptr;
        assert(!input.dismemberRows && input.GetPosition() == input.limit);
        instance->LinkObject(load);
        instance->PostLinkObject(load);
        assert(skin->m_pSkinData.m_pObject == data && skin->m_ppBones[0] == base.m_ppBones[0]);
        assert(skin->uiPartitionDataArraySize == n && skin->bVisiblePartitions == (n ? 3 : 0));
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        NiPointer<NiObject> clone(instance->MakeClone(context));
        auto* copy = static_cast<Skin*>(clone.m_pObject);
        assert(copy != skin && map.allocated == 1 && copy->m_ppBones != skin->m_ppBones);
        assert(copy->m_pRootParent == skin->m_pRootParent && copy->bVisiblePartitions == skin->bVisiblePartitions);
        assert(copy->IsEqual(skin) && !copy->IsEqual(&base));
        copy->bVisiblePartitions ^= 1;
        assert(copy->IsEqual(skin));
        if (n) {
            assert(copy->GetField38() != skin->pPartitionDataArray);
            copy->GetField38()[1].unk01 = 1;
            assert(!skin->IsEqual(copy) && !skin->GetField38()[1].unk01);
        } else
            assert(!copy->GetField38());
        NiViewerStringsArray lines(0, 2);
        instance->GetViewerStrings(&lines);
        assert(lines.m_usSize == 18 + n);
        assert(!std::strcmp(lines.m_pBase[15], "--- BSDismemberSkinInstance ---"));
        if (n)
            assert(!std::strcmp(lines.m_pBase[18], "--- 0 = BodyPart 4660 [Enabled, State Change] ---"));
        for (unsigned i = 0; i < lines.m_usSize; ++i)
            _NiFree_00aa10f0(const_cast<char*>(lines.m_pBase[i]));
        output.arrays = true;
        stream.m_pkOstr = &output;
        instance->SaveBinary(stream);
        assert(output.GetPosition() == input.limit && !std::memcmp(output.bytes, wire, input.limit));
        if (n) {
            stream.m_bSaveLittleEndian = false;
            output.m_uiAbsoluteCurrentPos = 0;
            instance->SaveBinary(stream);
            const unsigned char reversed[] = {0x34,0x12,1,1, 0x78,0x56,0,2};
            assert(!std::memcmp(output.bytes + 28, reversed, 8));
            output.m_uiAbsoluteCurrentPos = 0;
            output.limit = 35;
            bool failed = false;
            try { instance->SaveBinary(stream); }
            catch (const std::runtime_error&) { failed = true; }
            assert(failed && output.GetPosition() == output.limit);
            stream.m_bSaveLittleEndian = true;
            assert(!std::memcmp(skin->GetField38(), wire + 7, 8));
        }
        stream.m_pkOstr = nullptr;
        auto* rows = skin->GetField38();
        instance = static_cast<NiObject*>(nullptr);
        assert(!rows || !FnvMemory::Size(rows));
    }
    assert(data->m_uiRefCount == refs);
    NiStream::UnregisterObjectLoader(name);
    std::puts("Win32 dismember skin: factory, visibility, deep clone, viewer and byte order passed");
}

void checkSkinInstance()
{
    const auto live = NiRefObject::ms_lObjectCount;
    const char* name = "NiSkinInstance";
    assert(!FnvNif::FindFactory(name));
    assert(!NiStream::RegisterObjectLoader(name, NiSkinInstance_CreateObject));
    auto factory = FnvNif::FindFactory(name);
    assert(factory == NiSkinInstance_CreateObject);
    for (auto version : {0x0a010064u, 0x0a010065u, 0x14020007u}) {
        NiPointer<NiObject> api(factory()), dataOwner(NiSkinData_CreateObject()), part(NiSkinPartition_CreateObject());
        OrderedStreamIO partitions;
        partitionFixture(partitions, 0x14020007, 2, true);
        readPartition(part.m_pObject, partitions, 0x14020007);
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
        if (version == 0x14020007)
            checkDismemberSkin(*skin, stream);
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
        assert(lines.m_usSize == 15);
        assert(!std::strcmp(lines.m_pBase[3], "--- NiSkinInstance ---"));
        assert(!std::strcmp(lines.m_pBase[4], "Root Parent = Root"));
        assert(!std::strcmp(lines.m_pBase[5], "Hardware partitions = 2"));
        assert(!std::strcmp(lines.m_pBase[12], "--- NiSkinPartition ---"));
        assert(!std::strcmp(lines.m_pBase[14], "--- Partition 1 = 2 bones ---"));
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
