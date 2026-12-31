#include "fnv_win32_value_node.inl"
#include "fnv_win32_value_viewer.inl"

void checkValueNode()
{
    const auto live = NiRefObject::ms_lObjectCount;
    const char* key = "BSValueNode";
    assert(!FnvNif::FindFactory(key));
    assert(!NiStream::RegisterObjectLoader(key, BSValueNode_CreateObject));
    auto factory = FnvNif::FindFactory(key);
    assert(factory == BSValueNode_CreateObject && !FnvValue::IsValue(nullptr));
    {
        BSOrderedNode other;
        assert(!FnvValue::IsValue(&other) && !FnvValue::Cast(&other));
    }

    for (unsigned version : {24u, 25u, 34u}) {
        NiPointer<NiObject> owner(factory());
        auto* node = static_cast<BSValueNode*>(owner.m_pObject);
        assert(FnvValue::IsValue(node) && !node->value && !node->fieldB4);
        assert(FnvValue::Cast(node) == node);
        assert(node->GetRTTI()->m_pkBaseRTTI == &cellBSNodeType);
        OrderedStreamIO input, output, expected;
        auto fill = [](OrderedStreamIO& io, unsigned ver, unsigned char flags) {
            unsigned pos = io.record(ver, false) - 17; // Replace the ordered-node tail.
            const int value = -17;
            std::memcpy(io.bytes + pos, &value, 4);
            pos += 4;
            if (ver > 24)
                io.bytes[pos++] = flags;
            io.bytes[pos] = 0x7d;
            return pos;
        };
        node->flags = 0x92;
        const unsigned size = fill(input, version, 0xa5);
        NiStream load;
        load.m_uiNifFileVersion = 0x14020007;
        load.m_BSStreamHeader.uiVersion = version;
        load.m_pkIstr = &input;
        owner->LoadBinary(load);
        load.m_pkIstr = nullptr;
        assert(input.GetPosition() == size && FnvValue::Read(node) == -17);
        assert(node->flags == (version == 24 ? 0x92 : 0xa5));
        const unsigned saved = fill(expected, 34, node->flags);
        NiStream save;
        save.m_BSStreamHeader.uiVersion = version;
        save.m_pkOstr = &output;
        owner->SaveBinary(save);
        save.m_pkOstr = nullptr;
        assert(output.GetPosition() == saved && !std::memcmp(expected.bytes, output.bytes, saved));

        node->fieldB4 = 0x87654321;
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        NiPointer<NiObject> clone(owner->MakeClone(context));
        auto* copy = static_cast<BSValueNode*>(clone.m_pObject);
        assert(copy != node && !copy->fieldB4 && map.entries[0].m_val == copy);
        assert(owner->IsEqual(copy) && copy->flags == node->flags && copy->value == -17);
        copy->flags ^= 0x80;
        assert(!owner->IsEqual(copy));
        copy->flags ^= 0x80;
        ++copy->value;
        assert(!owner->IsEqual(copy));

        NiUpdateData update;
        auto& r = node->m_kLocal.m_Rotate.m_pEntry;
        r[0][0] = r[1][1] = 0;
        r[0][1] = 1;
        r[1][0] = -1;
        node->UpdateWorldData(update);
        const bool billboard = node->flags & 1;
        assert(node->m_kWorld.m_Rotate.m_pEntry[0][0] == (billboard ? 1.f : 0.f));
        assert(node->m_kWorld.m_Translate.y == 2 && node->m_kWorld.m_fScale == 2);
        NiViewerStringsArray lines(0, 2);
        owner->GetViewerStrings(&lines);
        const auto tail = lines.m_usSize - (billboard ? 3 : 2);
        for (int i = 0; i < tail; ++i)
            _NiFree_00aa10f0(const_cast<char*>(lines.m_pBase[i]));
        checkViewerText(lines.m_pBase[tail], "--- BSValueNode ---");
        checkViewerText(lines.m_pBase[tail + 1], "Value = -17");
        if (billboard)
            checkViewerText(lines.m_pBase[tail + 2], "Billboard = true");

        auto parse = [&](const char* name, bool found, int value) {
            node->SetName(NiFixedString(name));
            assert(node->ParseNameForValue() == found && node->value == value);
        };
        parse("Door42", true, 42);
        parse("Door#42", true, 0);
        parse("Door67@3", true, 67);
        parse("Door", false, 0);
    }
    NiStream::UnregisterObjectLoader(key);
    assert(!FnvNif::FindFactory(key) && NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 BSValueNode: factory, records, clones, billboard, viewer and suffix passed");
}
