void checkTextKeys()
{
    const auto live = NiRefObject::ms_lObjectCount;
    constexpr auto name = "NiTextKeyExtraData";
    assert(!FnvNif::FindFactory(name));
    assert(NiStream::RegisterObjectLoader(name, NiTextKeyExtraData_CreateObject) == 0);
    auto factory = FnvNif::FindFactory(name);
    assert(factory == NiTextKeyExtraData_CreateObject);
    const unsigned payload[] = {0, 2, 0x3fa00000, 1, 0xc0000000, 1};
    for (bool legacy : {false, true}) {
        NiFixedString label("track"), word("hit");
        NiPointer<NiObject> owner(factory());
        auto* p = static_cast<NiTextKeyExtraData*>(owner.m_pObject);
        assert(p && p->GetRTTI() == &NiTextKeyExtraData::ms_RTTI && !std::strcmp(p->GetRTTI()->m_pcName, name));
        assert(p->GetRTTI()->m_pkBaseRTTI == p->NiExtraData::GetRTTI());
        unsigned count = 17;
        assert(!p->GetKeys(count) && count == 0);
        OrderedStreamIO input;
        NiStream read;
        read.m_uiNifFileVersion = legacy ? 0x14010000 : 0x14010001;
        if (!legacy) {
            assert(read.RegisterFixedString(label) && read.RegisterFixedString(word));
            std::memcpy(input.bytes, payload, sizeof(payload));
            input.limit = sizeof(payload);
        } else {
            input.m_pfnRead = [](NiBinaryStream* s, void* dst, unsigned n, unsigned* widths, unsigned fields) {
                auto& io = *static_cast<OrderedStreamIO*>(s);
                assert(fields == 1 && (widths[0] == 1 || widths[0] == 4) && io.GetPosition() + n <= io.limit);
                std::memcpy(dst, io.bytes + io.GetPosition(), n);
                return n;
            };
            unsigned pos = 0;
            auto put = [&](unsigned n) { std::memcpy(input.bytes + pos, &n, 4); pos += 4; };
            put(5); std::memcpy(input.bytes + pos, "track", 5); pos += 5;
            put(2);
            for (unsigned i : {2u, 4u}) {
                put(payload[i]); put(3);
                std::memcpy(input.bytes + pos, "hit", 3); pos += 3;
            }
            input.limit = pos;
        }
        read.m_pkIstr = &input;
        owner->LoadBinary(read);
        read.m_pkIstr = nullptr;
        auto* keys = p->GetKeys(count);
        assert(input.GetPosition() == input.limit && count == 2 && p->m_kName.m_kHandle == label.m_kHandle);
        assert(reinterpret_cast<unsigned*>(keys)[-1] == 2 && keys[0].GetTime() == 1.25f && keys[1].GetTime() == -2.f);
        assert(keys[0].GetText() == word.m_kHandle && keys[1].GetText() == word.m_kHandle);
        OrderedStreamIO output;
        NiStream save;
        save.m_pkOstr = &output;
        assert(owner->RegisterStreamables(save) && !owner->RegisterStreamables(save));
        assert(save.m_kFixedStrings.m_uiSize == 2);
        owner->SaveBinary(save);
        save.m_pkOstr = nullptr;
        assert(output.GetPosition() == sizeof(payload) && !std::memcmp(payload, output.bytes, sizeof(payload)));
        auto references = [&] {
            return *reinterpret_cast<unsigned*>(NiGlobalStringTable::GetRealBufferStart(word.m_kHandle));
        };
        const unsigned before = references();
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        void* cookie;
        {
            NiPointer<NiObject> cloned(owner->MakeClone(context));
            auto* copy = static_cast<NiTextKeyExtraData*>(cloned.m_pObject);
            assert(copy && copy != p && map.allocated == 1 && map.entries[0].m_val == copy);
            assert(copy->m_kName.m_kHandle == label.m_kHandle && copy->m_pKeys != keys && p->IsEqual(copy));
            assert(references() == before + 2);
            cookie = reinterpret_cast<unsigned*>(copy->m_pKeys) - 1;
            assert(FnvMemory::Size(cookie) >= 20);
            copy->SetName(word);
            assert(p->IsEqual(copy) && !p->IsEqual(nullptr));
            copy->m_pKeys[1].m_fTime = 5;
            assert(!p->IsEqual(copy) && keys[1].m_fTime == -2.f);
            copy->m_pKeys[1].m_fTime = -2.f;
            FnvNif::AssignFixedString(copy->m_pKeys[0].m_kText, label);
            assert(!p->IsEqual(copy) && keys[0].GetText() == word.m_kHandle);
        }
        assert(!FnvMemory::Size(cookie) && references() == before);
        if (!legacy) {
            // A failed second key must release the first key's handle.
            OrderedStreamIO truncated;
            std::memcpy(truncated.bytes, payload, sizeof(payload));
            truncated.limit = sizeof(payload) - 1;
            read.m_pkIstr = &truncated;
            NiTextKeyExtraData failed;
            bool rejected = false;
            try { failed.LoadBinary(read); }
            catch (const std::runtime_error&) { rejected = true; }
            read.m_pkIstr = nullptr;
            assert(rejected && !failed.m_uiNumKeys && !failed.m_pKeys && references() == before);
        }
        NiViewerStringsArray lines(0, 2);
        owner->GetViewerStrings(&lines);
        assert(lines.m_usSize == 6);
        checkViewerText(lines.m_pBase[0], "--- NiExtraData ---");
        checkViewerText(lines.m_pBase[1], "m_pcName = track");
        checkViewerText(lines.m_pBase[2], "--- NiTextKeyExtraData ---");
        checkViewerText(lines.m_pBase[3], "m_uiNumKeys = 2");
        checkViewerText(lines.m_pBase[4], "TextKey = Time = 1.25 : Text = hit");
        checkViewerText(lines.m_pBase[5], "TextKey = Time = -2 : Text = hit");
    }
    NiStream::UnregisterObjectLoader(name);
    assert(!FnvNif::FindFactory(name) && NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 text keys: registry, both stream formats, clone, viewer and cleanup passed");
}
