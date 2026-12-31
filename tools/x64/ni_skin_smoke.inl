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
}
