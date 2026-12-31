#include "fnv_win32_agd_object.inl"
#include "fnv_win32_agd_packed.inl"
#include "fnv_win32_agd_buffers.inl"

namespace {
// Local Win32 renderer ABI recorder for slots 75..78 only.
struct PackedBufferTrace {
    void** table;
    char trace[32]{};
    unsigned count = 0;
    unsigned allocations = 0;
    void* expected = nullptr;
    unsigned expectedBytes = 0;

    static char* __fastcall allocate(PackedBufferTrace* self, void*, unsigned size)
    {
        self->trace[self->count++] = 'A';
        self->allocations++;
        return new char[size];
    }
    static void __fastcall lock(PackedBufferTrace* self, void*, void* data, unsigned size)
    {
        assert(data && size);
        if (self->expected)
            assert(self->expected == data && size == self->expectedBytes);
        self->trace[self->count++] = 'L';
    }
    static void __fastcall unlock(PackedBufferTrace* self, void*, void* data, unsigned size)
    {
        assert(self->expected == data && size == self->expectedBytes);
        self->trace[self->count++] = 'U';
    }
    static void __fastcall release(PackedBufferTrace* self, void*, char* data)
    {
        assert(data && self->allocations > 0);
        self->trace[self->count++] = 'F';
        --self->allocations;
        delete[] data;
    }
};

void checkAGDObjects()
{
    const auto live = NiRefObject::ms_lObjectCount;
    assert(!NiRenderer::ms_pRenderer);
    void* methods[79]{};
    methods[75] = reinterpret_cast<void*>(PackedBufferTrace::allocate);
    methods[76] = reinterpret_cast<void*>(PackedBufferTrace::lock);
    methods[77] = reinterpret_cast<void*>(PackedBufferTrace::unlock);
    methods[78] = reinterpret_cast<void*>(PackedBufferTrace::release);

    for (bool packed : {false, true}) {
        auto factory = packed ? BSPackedAdditionalGeometryData_CreateObject : NiAdditionalGeometryData_CreateObject;
        const char* name = packed ? "BSPackedAdditionalGeometryData" : "NiAdditionalGeometryData";
        assert(!FnvNif::FindFactory(name));
        assert(!NiStream::RegisterObjectLoader(name, factory));
        assert(FnvNif::FindFactory(name) == factory);

        for (unsigned n : {63u, 64u}) {
            PackedBufferTrace trace{methods};
            if (packed)
                NiRenderer::ms_pRenderer = reinterpret_cast<NiRenderer*>(&trace);
            OrderedStreamIO streamBytes;
            streamBytes.arrays = true;
            unsigned pos = 0;
            auto put = [&](auto v) {
                assert(pos + sizeof(v) < sizeof(streamBytes.bytes));
                std::memcpy(streamBytes.bytes + pos, &v, sizeof(v));
                pos += sizeof(v);
            };
            put(static_cast<unsigned short>(n));
            put(1u);
            for (unsigned field : {21u, 1u, n, 1u, 1u, 0u})
                put(field);
            put(static_cast<unsigned char>(0xa3));
            put(2u);
            put(false);
            put(true);
            for (unsigned field : {n, 1u, 0u, 1u, 1u})
                put(field);
            for (unsigned i = 0; i < n; ++i)
                put(static_cast<unsigned char>(i + 1));
            if (packed) {
                put(73u);
                put(0xc001c0deu);
            }
            streamBytes.limit = pos;
            {
                NiPointer<NiObject> api(FnvNif::FindFactory(name)());
                auto* obj = static_cast<NiAdditionalGeometryData*>(api.m_pObject);
                assert(obj->IsPacked() == packed && !obj->m_uiRevID && !obj->m_uiD3DStream);
                assert(!obj->m_aDataStreamEntries && obj->m_aDataBlocks.GetSize() == 0);
                const auto* rtti = obj->GetRTTI();
                assert(rtti == (packed ? &BSPackedAdditionalGeometryData::ms_RTTI : &NiAdditionalGeometryData::ms_RTTI));
                assert(rtti->m_pkBaseRTTI == (packed ? &NiAdditionalGeometryData::ms_RTTI : &NiObject::ms_RTTI));
                NiStream io;
                io.m_uiNifFileVersion = 0x14020007;
                readPartition(obj, streamBytes, 0x14020007);
                auto& blocks = obj->m_aDataBlocks;
                assert(blocks.GetSize() == 2 && !blocks.GetAt(0) && blocks.GetEffectiveSize() == 1);
                NiAGDDataBlock* block = blocks.GetAt(1);
                assert(block && block->size == n && block->data[0] == 1 && block->data[n - 1] == n);
                assert(block->smallBuffer == (n < 64) && block->owned);
                if (packed) {
                    assert(!std::strcmp(trace.trace, n < 64 ? "A" : "AL"));
                    trace.expected = block->data;
                    trace.expectedBytes = n;
                    block->Unlock(nullptr, 0);
                    char local[3]{};
                    trace.expected = local;
                    trace.expectedBytes = 3;
                    block->Lock(local, 3);
                    block->Unlock(local, 3);
                    assert(!std::strcmp(trace.trace, n < 64 ? "A" : "ALULU"));
                    trace.expected = nullptr;
                }

                OrderedStreamIO output;
                output.arrays = true;
                io.m_pkOstr = &output;
                api->SaveBinary(io);
                io.m_pkOstr = nullptr;
                assert(output.GetPosition() == pos && !std::memcmp(output.bytes, streamBytes.bytes, pos));
                NiPointer<NiObject> copy(factory());
                output.limit = pos;
                output.m_uiAbsoluteCurrentPos = 0;
                readPartition(copy.m_pObject, output, 0x14020007);
                assert(api->IsEqual(copy.m_pObject));
                ++block->data[0];
                assert(!api->IsEqual(copy.m_pObject));
                --block->data[0];
                if (packed) {
                    auto* extension = static_cast<BSPackedAdditionalGeometryData*>(obj);
                    assert(extension->m_uiShaderDeclarationIndex == 73 && extension->m_uiUnknownValue == 0xc001c0deu);
                    extension->m_uiShaderDeclarationIndex++;
                    assert(!api->IsEqual(copy.m_pObject));
                    extension->m_uiShaderDeclarationIndex--;
                    extension->m_uiUnknownValue++;
                    assert(!api->IsEqual(copy.m_pObject));
                    extension->m_uiUnknownValue--;
                }
                assert(api->IsEqual(copy.m_pObject));
                NiViewerStringsArray lines(0, 2);
                api->GetViewerStrings(&lines);
                assert(lines.GetSize() == (packed ? 24 : 22));
                assert(std::strstr(lines.GetAt(3), "NiAdditionalGeometryData"));
                assert(std::strstr(lines.GetAt(7), "AGD_NITYPE_BYTE1"));
                assert(std::strstr(lines.GetAt(14), "MUTABLE"));
                if (packed)
                    assert(std::strstr(lines.GetAt(23), "m_uiShaderDeclarationIndex = 73"));
                for (unsigned i = 0; i < lines.GetSize(); ++i)
                    _NiFree_00aa10f0(const_cast<char*>(lines.GetAt(i)));

                obj->SetDataStreamCount(2);
                assert(obj->m_aDataStreamEntries[1].flags == 2);
                assert(!obj->RemoveDataBlock(2, true) && !obj->RemoveDataBlock(0, true));
                assert(obj->RemoveDataBlock(1, true) && !obj->RemoveDataBlock(1, true));
                const auto& r = obj->m_aDataStreamEntries[0];
                assert(r.flags == 0xa3 && !r.block && !r.type && !r.stride && !r.unitSize && !r.totalSize && !r.offset);
                assert(blocks.GetSize() == 2 && !blocks.GetEffectiveSize());
            }
            assert(!trace.allocations);
            if (packed)
                assert(!std::strcmp(trace.trace, n < 64 ? "AAFF" : "ALULUALFF"));

            streamBytes.limit = pos - (packed ? 9 : 1);
            streamBytes.m_uiAbsoluteCurrentPos = 0;
            bool rejected = false;
            {
                NiPointer<NiObject> broken(factory());
                try { readPartition(broken.m_pObject, streamBytes, 0x14020007); }
                catch (const std::runtime_error&) { rejected = true; }
            }
            assert(rejected && !trace.allocations);
            NiRenderer::ms_pRenderer = nullptr;
        }
        NiStream::UnregisterObjectLoader(name);
    }
    assert(NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 AGD factories: sparse blocks, packed renderer, boundary, flags, viewer and release passed");
}
}
