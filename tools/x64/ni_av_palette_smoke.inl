#include "archive_processed_map_test.h"
#include "menu_av_palette_bodies.inl"

namespace {
void checkAVPalette()
{
    const auto live = NiRefObject::ms_lObjectCount;
    const char* name = "NiDefaultAVObjectPalette";
    assert(!FnvNif::FindFactory(name));
    assert(NiStream::RegisterObjectLoader(name, NiDefaultAVObjectPalette_CreateObject) == 0);
    auto factory = FnvNif::FindFactory(name);
    assert(factory == NiDefaultAVObjectPalette_CreateObject);
    {
        NiPointer<NiObject> instance(factory());
        auto* read = static_cast<NiDefaultAVObjectPalette*>(instance.m_pObject);
        assert(!read->GetScene() && read->m_kObjectMap.m_uiHashSize == 37);
        assert(read->GetRTTI() == &NiDefaultAVObjectPalette::ms_RTTI);
        assert(read->GetRTTI()->m_pkBaseRTTI == &NiAVObjectPalette::ms_RTTI);
        assert(NiAVObjectPalette::ms_RTTI.m_pkBaseRTTI == &NiObject::ms_RTTI);
        NiPointer<NiNode> root(new NiNode(0)), child(new NiNode(0)), other(new NiNode(0));
        const NiFixedString x("x"), y("y"), z("z");
        FnvNif::AssignFixedString(root->m_kName, x);
        FnvNif::AssignFixedString(child->m_kName, y);
        root->AddObjectAt(3, child.m_pObject);
        assert(root->m_kChildren.m_usSize == 4 && child->m_uiRefCount == 2);

        // Force collisions and exercise replacement, interior removal and reset.
        NiPointer<NiDefaultAVObjectPalette> palette(new NiDefaultAVObjectPalette(root.m_pObject, 1));
        auto* p = palette.m_pObject;
        NiAVObjectPalette* api = p;
        assert(api->FindAVObject(x) == root.m_pObject && api->FindAVObject(y) == child.m_pObject);
        assert(!api->FindAVObject(z) && !api->FindAVObject(NiFixedString()));
        assert(p->m_kObjectMap.m_kItemCount.m_uiCount == 2);
        api->AddNamedAVObject(x, other.m_pObject);
        assert(api->FindAVObject(x) == other.m_pObject && other->m_uiRefCount == 1);
        api->AddNamedAVObject(x, nullptr);
        assert(!api->FindAVObject(x) && api->FindAVObject(y) == child.m_pObject);
        p->SetScene(nullptr);
        p->ResetAndFillFromScenegraph();
        assert(api->FindAVObject(y) == child.m_pObject);
        p->SetScene(root.m_pObject);
        assert(!api->FindAVObject(x));
        p->ResetAndFillFromScenegraph();
        RecurseAndRemoveObjectsFromPalette(root.m_pObject, p);
        assert(!p->m_kObjectMap.GetFirstPos());
        AddObjectToPalette(root.m_pObject, p);
        assert(root->m_uiRefCount == 1 && child->m_uiRefCount == 2);
        NiViewerStringsArray strings(0, 2);
        p->GetViewerStrings(&strings);
        const auto n = strings.m_usSize;
        assert(n >= 5 && !std::strcmp(strings.m_pBase[n - 3], "m_pkScene = x"));
        assert(!std::strcmp(strings.m_pBase[n - 2], "y") && !std::strcmp(strings.m_pBase[n - 1], "x"));

        CloneTestTable destinations;
        TrackProcessed processed;
        CloningProcess context{&destinations, nullptr, NiObjectNET::COPY_NONE, '#'};
        auto* table = static_cast<TrackProcessMap*>(&processed);
        std::memcpy(&context.m_pProcessMap, &table, sizeof(table));
        NiPointer<NiObject> copy(api->MakeClone(context));
        auto* clone = static_cast<NiDefaultAVObjectPalette*>(copy.m_pObject);
        assert(!clone->GetScene() && !clone->m_kObjectMap.GetFirstPos());
        root->NiObject::CopyMemberData(other.m_pObject, context);
        api->ProcessClone(context);
        assert(processed.bucket && processed.processed.m_key == api && processed.processed.m_val);
        assert(clone->GetScene() == other.m_pObject && clone->FindAVObject(x) == other.m_pObject);
        assert(!clone->FindAVObject(y) && !api->IsEqual(clone));
        clone->AddNamedAVObject(y, other.m_pObject);
        assert(api->IsEqual(clone) && other->m_uiRefCount == 1);

        NiStream stream;
        stream.m_uiNifFileVersion = 0x14020007;
        assert(stream.RegisterSaveObject(root.m_pObject) && stream.RegisterSaveObject(child.m_pObject));
        OrderedStreamIO output;
        stream.m_pkOstr = &output;
        api->SaveBinary(stream);
        stream.m_pkOstr = nullptr;
        const unsigned char expected[] = {
            0,0,0,0, 2,0,0,0, 1,0,0,0, 'y',1,0,0,0, 1,0,0,0, 'x',0,0,0,0
        };
        assert(output.GetPosition() == sizeof(expected) && !std::memcmp(output.bytes, expected, sizeof(expected)));
        OrderedStreamIO input;
        std::memcpy(input.bytes, expected, sizeof(expected));
        input.limit = sizeof(expected);
        stream.m_pkIstr = &input;
        instance->LoadBinary(stream);
        stream.m_pkIstr = nullptr;
        assert(input.GetPosition() == sizeof(expected) && read->GetScene() == root.m_pObject);
        assert(read->FindAVObject(y) == child.m_pObject && read->IsEqual(api));
        FnvNif::AssignFixedString(child->m_kName, z);
        instance->LinkObject(stream);
        assert(!read->FindAVObject(y) && read->FindAVObject(z) == child.m_pObject);
        assert(read->FindAVObject(x) == root.m_pObject && !read->IsEqual(api));
    }
    NiStream::UnregisterObjectLoader(name);
    assert(!FnvNif::FindFactory(name) && NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 AV palette: sparse scene, map collisions, clone, NIF links, renames and cleanup passed");
}
}
