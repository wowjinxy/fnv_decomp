// Isolated scene: use the production light hierarchy, clone code, pool and
// stream. No renderer or property/collision attachments in this fixture.
#include "NiCollisionObject.h"
#include "NiDirectionalLight.h"
#include "NiRenderer.h"
#include "menu_light_bodies.inl"
#define FnvWin32InterlockedIncrement _InterlockedIncrement
#include "fnv_win32_dynamic_effect.inl"
#undef FnvWin32InterlockedIncrement
#include "fnv_win32_directional_light.inl"

NiRenderer* NiRenderer::ms_pRenderer = nullptr;
void NiAVObject::NiAVObject_CloneProperties(NiAVObject*, void*, CloningProcess&) { std::abort(); }
void NiAVObject::AssignCollisionObject(NiCollisionObject*) { std::abort(); }

void checkLightVariants()
{
    using namespace FnvLightTypes;
    const struct {
        const NiRTTI* type;
        NiObject* (__cdecl* create)();
        unsigned tag, revision;
    } cases[] = {
        {&Ambient, NiAmbientLight_CreateObject, 0, 1},
        {&Point, NiPointLight_CreateObject, 2, 2},
        {&Spot, NiSpotLight_CreateObject, 4, 3}
    };
    for (const auto& item : cases) {
        const char* name = item.type->m_pcName;
        assert(!FnvNif::FindFactory(name));
        assert(NiStream::RegisterObjectLoader(name, item.create) == 0);
        auto factory = FnvNif::FindFactory(name);
        assert(factory == item.create);
        for (unsigned version : {0x14020004u, 0x14020005u}) {
            const bool spot = item.type == &Spot;
            const bool legacy = spot && version < 0x14020005;
            NiPointer<NiObject> owner(factory());
            auto* p = static_cast<NiLight*>(owner.m_pObject);
            assert(p->GetRTTI() == item.type && p->effectType == item.tag);
            auto* point = dynamic_cast<NiPointLight*>(p);
            auto* cone = dynamic_cast<NiSpotLight*>(p);
            assert(bool(point) == (item.tag != 0) && bool(cone) == spot);
            if (point)
                assert(point->GetConstantAttenuation() == 0 && point->GetLinearAttenuation() == 1 &&
                       point->GetQuadraticAttenuation() == 0);
            if (cone) {
                assert(cone->m_kWorldDir.x == 1 && cone->m_f0108 == 0 && cone->m_f010c == 0 && cone->m_f0110 == 1);
                cone->m_f010c = 6.5f; // an old record must not overwrite this
            }
            OrderedStreamIO input;
            input.record(34, false);
            unsigned pos = 76;
            input.bytes[pos++] = 1;
            auto put = [&](auto v) {
                std::memcpy(input.bytes + pos, &v, sizeof(v));
                pos += sizeof(v);
            };
            put(0u);
            for (unsigned i = 1; i <= (point ? 13u : 10u); ++i)
                put(i * .25f);
            if (spot) {
                put(34.f);
                if (!legacy)
                    put(4.5f);
                put(11.f);
            }
            input.limit = pos;
            NiStream load;
            load.m_BSStreamHeader.uiVersion = 34;
            load.m_uiNifFileVersion = version;
            load.m_pkIstr = &input;
            owner->LoadBinary(load);
            load.m_pkIstr = nullptr;
            owner->LinkObject(load);
            assert(input.GetPosition() == pos && p->m_fDimmer == .25f && p->m_kSpec.b == 2.5f);
            if (point)
                assert(point->GetConstantAttenuation() == 2.75f && point->GetLinearAttenuation() == 3.f &&
                       point->GetQuadraticAttenuation() == 3.25f);
            if (cone)
                assert(cone->m_f0108 == 34 && cone->m_f010c == (legacy ? 6.5f : 4.5f) && cone->m_f0110 == 11);
            OrderedStreamIO output;
            load.m_pkOstr = &output;
            owner->SaveBinary(load);
            load.m_pkOstr = nullptr;
            if (legacy) {
                pos -= 4;
                put(6.5f);
                put(11.f);
            }
            assert(output.GetPosition() == pos && !std::memcmp(input.bytes, output.bytes, pos));
            NiUpdateData update;
            p->m_kLocal.m_Rotate.m_pEntry[2][0] = -.75f;
            p->UpdateWorldData(update);
            assert(p->revID == item.revision);
            CloneTestTable map;
            CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
            NiPointer<NiObject> copy(owner->MakeClone(context));
            assert(copy.m_pObject != p && copy->GetRTTI() == item.type && copy->IsEqual(p));
            if (cone) {
                auto* clone = static_cast<NiSpotLight*>(copy.m_pObject);
                assert(cone->m_kWorldDir.z == -.75f && clone->m_kWorldDir.z == -.75f);
                clone->m_f0110 = 0;
                assert(!clone->IsEqual(p));
            }
            NiViewerStringsArray lines(0, 2);
            owner->GetViewerStrings(&lines);
            const int title = int(lines.m_usSize) - (spot ? 5 : point ? 4 : 1);
            assert(title >= 0 && std::strstr(lines.m_pBase[title], name));
        }
        NiStream::UnregisterObjectLoader(name);
        assert(!FnvNif::FindFactory(name));
    }
    std::puts("Win32 ambient, point, spot: registration, clone, revision, NIF version boundary, viewer and bytes passed");
}

void checkLights()
{
    const auto live = NiRefObject::ms_lObjectCount;
    checkLightVariants();
    assert(NiRefObject::ms_lObjectCount == live);
    constexpr auto name = "NiDirectionalLight";
    assert(!FnvNif::FindFactory(name));
    assert(NiStream::RegisterObjectLoader(name, CreateNiDirectionalLight) == 0);
    auto factory = FnvNif::FindFactory(name);
    assert(factory == CreateNiDirectionalLight);
    {
        NiPointer<NiNode> first(new NiNode(0)), last(new NiNode(0));
        {
            NiPointer<NiObject> light(factory());
            auto* loaded = static_cast<NiDirectionalLight*>(light.m_pObject);
            OrderedStreamIO io;
            io.record(34, false);
            unsigned pos = 76; // NiObjectNET(12), flags(4), local(52), properties and collision(8)
            io.bytes[pos++] = 0;
            auto put = [&](auto value) {
                std::memcpy(io.bytes + pos, &value, sizeof(value));
                pos += sizeof(value);
            };
            put(3u); put(0u); put(0xffffffffu); put(1u);
            for (int i = 1; i <= 10; ++i)
                put(i * .125f);
            io.limit = pos;
            NiStream read;
            read.m_uiNifFileVersion = 0x14020007;
            read.m_BSStreamHeader.uiVersion = 34;
            assert(read.RegisterSaveObject(first.m_pObject) && read.RegisterSaveObject(last.m_pObject));
            read.m_pkIstr = &io;
            light->LoadBinary(read);
            read.m_pkIstr = nullptr;
            assert(io.GetPosition() == pos && !loaded->switchState && loaded->m_fDimmer == .125f);
            assert(loaded->m_kAmb.r == .25f && loaded->m_kDiff.r == .625f && loaded->m_kSpec.b == 1.25f);
            assert(loaded->m_kDirection.x == 1 && loaded->m_kDirection.y == 0);
            light->LinkObject(read);
            auto& list = loaded->unaffectedNodes;
            assert(list.m_kItemCount.m_uiCount == 2 && !loaded->affectedNodes.m_kItemCount.m_uiCount);
            assert(list.m_pkHead->m_element == last.m_pObject && list.m_pkTail->m_element == first.m_pObject);
            assert(list.m_pkHead->m_pkNext == list.m_pkTail && list.m_pkTail->m_pkPrev == list.m_pkHead);
            assert(first->m_uiRefCount == 2 && last->m_uiRefCount == 2);
            OrderedStreamIO output;
            read.m_pkOstr = &output;
            light->SaveBinary(read);
            read.m_pkOstr = nullptr;
            assert(output.GetPosition() == pos - 4 && !std::memcmp(output.bytes, io.bytes, 77));
            const unsigned ids[] = {2, 0, 1};
            assert(!std::memcmp(output.bytes + 77, ids, sizeof(ids)));
            assert(!std::memcmp(output.bytes + 89, io.bytes + 93, 40));
            NiViewerStringsArray lines(0, 3);
            light->GetViewerStrings(&lines);
            const auto n = lines.m_usSize;
            assert(n >= 7 && !std::strcmp(lines.m_pBase[n - 1], "--- NiDirectionalLight ---"));
            PrependNode(loaded->affectedNodes, first.m_pObject);
            NiViewerStringsArray more(0, 3);
            light->GetViewerStrings(&more);
            assert(more.m_usSize == n + 3 && std::strstr(more.m_pBase[n - 6], "affected node[0]"));
            assert(std::strstr(more.m_pBase[n - 4], "unaffected node[2]"));
        }
        assert(first->m_uiRefCount == 1 && last->m_uiRefCount == 1);
    }
    {
        NiPointer<NiObject> owner(factory());
        auto* p = static_cast<NiDirectionalLight*>(owner.m_pObject);
        assert(p && p->GetRTTI() == &FnvLightTypes::Directional && p->effectType == 3);
        assert(p->switchState && p->revID == 1 && !p->pushCount && !p->m_pMaterialData);
        assert(p->m_kDirection.x == 1 && p->m_kDirection.y == 0 && p->m_kDirection.z == 0);
        assert(p->m_kAmb.r == 1 && p->m_fDimmer == 1 && p->m_kDiff.g == 1 && p->m_kSpec.b == 1);
        NiUpdateData update;
        auto& matrix = p->m_kLocal.m_Rotate.m_pEntry;
        matrix[0][0] = 0; matrix[1][0] = 1; matrix[0][1] = -1; matrix[1][1] = 0;
        p->UpdateWorldData(update);
        p->UpdateWorldData(update);
        assert(p->m_kDirection.x == 0 && p->m_kDirection.y == 1 && p->m_kDirection.z == 0 && p->revID == 3);
        p->m_fDimmer = .5f;
        p->m_kAmb.g = .75f;
        p->m_kSpec.r = .875f;
        p->m_kDiff.b = .125f;
        p->pushCount = 37;
        p->switchState = false;
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        NiPointer<NiObject> clone(owner->MakeClone(context));
        auto* copy = static_cast<NiDirectionalLight*>(clone.m_pObject);
        assert(copy != p && copy->iIndex == p->iIndex + 1 && copy->GetRTTI() == p->GetRTTI());
        assert(copy->m_kDirection.y == 1 && copy->revID == 3 && copy->pushCount == 37 && !copy->switchState);
        assert(copy->m_fDimmer == .5f && copy->m_kDiff.b == .125f && copy->m_kSpec.r == .875f && copy->m_kAmb.g == .75f);
        assert(owner->IsEqual(copy));
    }
    NiStream::UnregisterObjectLoader(name);
    assert(!FnvNif::FindFactory(name) && NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 directional light: registry, stream, borrowed links, viewers, world column, revision, clone and lifetime passed");
}
