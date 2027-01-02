// Link the actual BSShader.lib factory, string members and NiStream.
// Only the texture manager is observed instead of fetching external assets.
#include "BSShaderManager.h"
#include "BSShaderTextureSet.h"
#include "NiTexture.h"
#include "texture_refcount_bodies.inl"

NiObject* __cdecl BSShaderTextureSet_CreateObject();

namespace {
const char* requestedTexture;
bool requestedEnvironment;
unsigned requestCount;
}

void BSShaderManager::GetTexture(const char* name, bool disk, NiPointer<NiTexture>& result,
                                 bool mipmaps, bool environment)
{
    assert(disk && mipmaps && !result.m_pObject);
    requestedTexture = name;
    requestedEnvironment = environment;
    ++requestCount;
}

static void checkShaderTextureSet()
{
    const auto live = NiRefObject::ms_lObjectCount;
    const char* name = "BSShaderTextureSet";
    assert(!FnvNif::FindFactory(name));
    assert(!NiStream::RegisterObjectLoader(name, BSShaderTextureSet_CreateObject));
    {
        auto factory = FnvNif::FindFactory(name);
        assert(factory == BSShaderTextureSet_CreateObject);
        auto* raw = factory();
        assert(raw && !raw->GetRefCount());
        NiPointer<NiObject> owner(raw);
        auto* set = static_cast<BSTextureSet*>(raw);
        auto* type = raw->GetRTTI();
        assert(type == &BSShaderTextureSet::ms_RTTI && !std::strcmp(type->m_pcName, name));
        assert(type->m_pkBaseRTTI == &BSTextureSet::ms_RTTI);
        assert(BSTextureSet::ms_RTTI.m_pkBaseRTTI == &NiObject::ms_RTTI);
        assert(!raw->IsEqual(raw) && !raw->IsEqual(nullptr));
        const char* paths[] = {"diffuse.dds", "normal.dds", "glow.dds", "height.dds", "env.dds", "mask.dds"};
        for (unsigned i = 0; i < 6; ++i) {
            const auto slot = static_cast<BSShaderProperty::TextureTypeEnum>(i);
            assert(!set->GetTexture(slot));
            set->SetTexture(slot, paths[i]);
            assert(!std::strcmp(set->GetTexture(slot), paths[i]));
            assert(set->GetTexture(slot) != paths[i]);
            NiPointer<NiTexture> output;
            const unsigned before = requestCount;
            set->GetTexture(slot, output);
            assert(requestCount == before + 1 && requestedTexture == set->GetTexture(slot));
            assert(requestedEnvironment == (i == 4) && !output.m_pObject);
            requestedTexture = nullptr;
        }
        set->SetTexture(BSShaderProperty::TEXTYPE_HEIGHT, "");
        NiPointer<NiTexture> empty;
        const unsigned before = requestCount;
        set->GetTexture(BSShaderProperty::TEXTYPE_HEIGHT, empty);
        assert(requestCount == before && !set->GetTexture(BSShaderProperty::TEXTYPE_HEIGHT));
        NiStream out;
        out.InsertObject(raw);
        char* bytes = nullptr;
        int size = 0;
        assert(out.Save(bytes, size) && size > 0);
        NiStream input;
        assert(input.Load(bytes, size));
        FnvMemory::Free(bytes);
        assert(input.GetObjectCount() == 1);
        auto* copy = input.GetRootObject(0);
        assert(copy && copy != raw && copy->GetRTTI() == type && !copy->IsEqual(raw));
        auto* reloaded = static_cast<BSTextureSet*>(copy);
        for (unsigned i = 0; i < 6; ++i) {
            const auto slot = static_cast<BSShaderProperty::TextureTypeEnum>(i);
            const char* text = reloaded->GetTexture(slot);
            if (i == 3)
                assert(!text);
            else
                assert(text && text != set->GetTexture(slot) && !std::strcmp(text, paths[i]));
        }
    }
    NiStream::UnregisterObjectLoader(name);
    assert(!FnvNif::FindFactory(name) && NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 shader texture set: factory, RTTI, six slots, manager arguments and NIF round trip passed");
}
