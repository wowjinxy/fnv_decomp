// Exercise the native destructor and list operations on the real scene graph.
// No renderer, world file, weather simulation or audio device is needed here.
#define FNV64_NIPOINTER_INLINE_BODIES
#ifdef FNV_TEST_SCENE_PACK
struct BeforeSceneHeaders { void* pointer; };
#endif
#include "NiStream.h"
#include "NiNode.h"
#include "NiGeometry.h"
#include "NiTexture.h"
#ifdef FNV_TEST_SCENE_PACK
struct AfterSceneHeaders { void* pointer; };
static_assert(alignof(BeforeSceneHeaders) == FNV_TEST_SCENE_PACK, "test packing");
static_assert(alignof(AfterSceneHeaders) == FNV_TEST_SCENE_PACK, "scene headers leaked packing");
#endif
#include "fnv_native_sky_lifetime.inl"
#include "fnv_native_weather_sound.h"
#include "fnv_native_weather_values.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <initializer_list>

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "sky line %d: %s\n", __LINE__, #expr); std::exit(1); } } while (false)

namespace {
unsigned stops, releases, liveHandles, order;
struct Component final : SkyObject
{
    unsigned id;
    explicit Component(unsigned value) : id(value) {}
    ~Component() override { order = order * 10 + id; }
};
}

// Only the dependencies under observation are replaced in this test binary.
NiColor::NiColor() : r(0), g(0), b(0) {}
// As in watershader.cpp, both directions use NiRefObject. /Od retains
// the increment branch even for a default-constructed NiPointer.
void NiTexture::IncRefCount() { NiRefObject::IncRefCount(); }
void NiTexture::DecRefCount() { NiRefObject::DecRefCount(); }
Sky::Sky() : pAtmosphere(nullptr), pStars(nullptr), pSun(nullptr), pClouds(nullptr),
             pMasser(nullptr), pSecunda(nullptr), pPrecip(nullptr), pSkySoundList(new FnvSky::Sounds) {}
SkyObject::SkyObject() = default;
SkyObject::~SkyObject() = default;
NiNode* SkyObject::GetRoot() { return spRoot.m_pObject; }
#if defined(_M_IX86) && !defined(FNV_TEST_SCENE_PACK)
#include "sky_initialize.inl"
#else
void SkyObject::Initialize(NiNode*) { std::abort(); }
#endif
void SkyObject::Update(Sky*, float) { std::abort(); }
Clouds::~Clouds() { order = order * 10 + 3; }
void Clouds::Initialize(NiNode*) { std::abort(); }
void Clouds::Update(Sky*, float) { std::abort(); }
#ifdef _M_IX86
#include "fnv_win32_precipitation.inl"
#ifndef FNV_TEST_SCENE_PACK
#include "Atmosphere.h"
#include "Stars.h"
#include "fnv_win32_sky_components.inl"
Atmosphere::~Atmosphere() = default;
void Atmosphere::Update(Sky*, float) { std::abort(); }
void Atmosphere::Init2(NiNode*, int) { std::abort(); }
Stars::~Stars() = default;
void Stars::Initialize(NiNode*) { std::abort(); }
void Stars::Update(Sky*, float) { std::abort(); }
#endif
#else
Precipitation::Precipitation() = default;
#endif
Precipitation::~Precipitation() { order = order * 10 + 7; }
BSSoundHandle::BSSoundHandle(unsigned id) : iSoundID(id), bAssumeSuccess(true), eState(ASSUMED_STATE_PLAYING)
{ ++liveHandles; }
BSSoundHandle::BSSoundHandle(const BSSoundHandle& h)
    : iSoundID(h.iSoundID), bAssumeSuccess(h.bAssumeSuccess), eState(h.eState) { ++liveHandles; }
BSSoundHandle::~BSSoundHandle() { --liveHandles; }
bool BSSoundHandle::IsPlaying() { return eState == ASSUMED_STATE_PLAYING; }
bool BSSoundHandle::Stop() { ++stops; eState = ASSUMED_STATE_STOPPED; return true; }
bool BSSoundHandle::Release() { ++releases; return true; }

static void CheckWeatherRecords()
{
    const unsigned char speeds[4] = {7, 19, 225, 255};
    struct LayerChunk
    {
        int count;
        bool readable;
        bool GetChunkData(int* out) { *out = count; return readable; }
    };
    int layers = 3;
    for (auto chunk : {LayerChunk{5, true}, LayerChunk{-1, true}, LayerChunk{1, false}})
        CHECK(!FnvSky::ReadLayerCount(chunk, layers, speeds) && layers == 3);
    for (auto chunk : {LayerChunk{0, true}, LayerChunk{4, true}})
        CHECK(FnvSky::ReadLayerCount(chunk, layers, speeds) && layers == chunk.count);
    CHECK(FnvSky::CloudSpeed(speeds, 0, 0) == 0x33);
    CHECK(FnvSky::CloudSpeed(speeds, 3, 2) == 225 && FnvSky::CloudSpeed(speeds, 3, 3) == 7);
    CHECK(FnvSky::CloudSpeed(speeds, 5, 4) == 7 && FnvSky::CloudSpeed(speeds, 4, -1) == 7);
    CHECK(FnvSky::WeatherValue(0, 1, 0) == 0 && FnvSky::WeatherValue(255, 1, 0) == 1);
    CHECK(FnvSky::WeatherValue(51, 10, 0) == 2 && FnvSky::WeatherValue(51, 0, 10) == 8);
    struct Chunk
    {
        unsigned length = 8, reads = 0;
        bool swapped = false, readable = true;
        unsigned data[2] = {0x01020304u, 3u};
        unsigned GetChunkSize() const { return length; }
        bool IsEndianConversionRequired() const { return swapped; }
        bool GetChunkData(void* dest, unsigned size)
        {
            ++reads;
            CHECK(size == sizeof(data));
            if (!readable)
                return false;
            std::memcpy(dest, data, size);
            return true;
        }
    } file;
    unsigned remaps = 0;
    auto remap = [&](unsigned& id, Chunk* source) {
        CHECK(source == &file && id == 0x01020304u);
        id |= 0x80000000u;
        ++remaps;
    };
    TESWeather__WeatherSoundList list, copy;
    file.length = 4;
    CHECK(!FnvSky::ReadSound(list, file, remap));
    file.length = 12;
    CHECK(!FnvSky::ReadSound(list, file, remap));
    CHECK(!file.reads && !remaps && !list.m_item);
    file.length = 8;
    file.readable = false;
    CHECK(!FnvSky::ReadSound(list, file, remap) && !list.m_item && !remaps);
    file.readable = true;
    CHECK(FnvSky::ReadSound(list, file, remap));
    file.swapped = true;
    file.data[0] = 0x04030201u;
    file.data[1] = 0x02000000u;
    CHECK(FnvSky::ReadSound(list, file, remap) && remaps == 2);
    CHECK(list.GetItem()->formID == 0x81020304u && list.GetItem()->type == 3);
    CHECK(list.GetNext()->GetItem()->type == 2 && !list.GetNext()->GetNext());
    FnvSky::CopySounds(copy, list);
    FnvSky::CopySounds(copy, copy);
    CHECK(copy.m_item != list.m_item && copy.m_pkNext->m_item != list.m_pkNext->m_item);
    list.ClearWeatherSounds();
    CHECK(!list.m_item && !list.m_pkNext && copy.m_pkNext->m_item->formID == 0x81020304u);
    FnvSky::CopySounds(copy, list);
    CHECK(!copy.m_item && !copy.m_pkNext);
    std::puts("Weather: SNAM length, failed read, byte order, remapping and independent copies passed.");
}

void CheckSkyLifetime()
{
    CheckWeatherRecords();
#if defined(_M_IX86) && !defined(FNV_TEST_SCENE_PACK)
    {
        NiPointer<NiNode> parent(new NiNode(2));
        SkyObject sky;
        sky.Initialize(parent.m_pObject);
        auto* child = sky.GetRoot();
        CHECK(child && child->GetRTTI() == &NiNode::ms_kRTTI);
        CHECK(parent->GetChildAt(0) == child && child->m_pkParent == parent.m_pObject);
        CHECK(child->m_uFlags == 0x8002e && child->m_uiRefCount == 2);
        sky.Initialize(parent.m_pObject);
        CHECK(child->m_uiRefCount == 1 && sky.GetRoot() != child);
        CHECK(parent->GetChildAt(1) == sky.GetRoot() && sky.GetRoot()->m_uiRefCount == 2);
    }
    std::puts("Sky: ordinary node, update bits, attachment and replacement passed.");
#endif
    unsigned draws = 0;
    auto draw = [&]() { ++draws; return 6u; };
    CHECK(!FnvSky::ThunderDue(0, 2, draw) && !FnvSky::ThunderDue(3, 0, draw) && !draws);
    CHECK(FnvSky::ThunderDue(3, 2, draw) && !FnvSky::ThunderDue(4, 2, draw) && draws == 2);
    Sky* world = nullptr;
    FnvStartup::DestroyWorldSky(world);
    CHECK(!Sky::pInstance);
    world = Sky::pInstance = new Sky;
    world->pAtmosphere = new Component(1);
    world->pStars = new Component(2);
    world->pClouds = new Clouds;
    world->pSun = new Component(4);
    world->pMasser = new Component(5);
    world->pSecunda = new Component(6);
    world->pPrecip = new Precipitation;
#ifdef _M_IX86
#ifndef FNV_TEST_SCENE_PACK
    {
        Atmosphere atmosphere;
        Stars stars;
        CHECK(!atmosphere.spAtmosphere.m_pObject && !atmosphere.spFog.m_pObject);
        CHECK(!atmosphere.spSkyQuad.m_pObject && !atmosphere.spSkyQuadNode.m_pObject);
        CHECK(atmosphere.bUpdateFogDistance == 1 && !stars.spStars.m_pObject && stars.fAlpha == 0);
        CHECK(world->pClouds->usNumLayers == 0 && !world->pClouds->bForceUpdate);
        for (unsigned i = 0; i < 4; ++i) {
            const NiColor& c = world->pClouds->pColors[i];
            CHECK(!world->pClouds->spClouds[i].m_pObject && !world->pClouds->spTransTexture[i].m_pObject);
            CHECK(c.r == 0 && c.g == 0 && c.b == 0);
        }
    }
#endif
    CHECK(!world->pPrecip->spCurrentPrecipRoot.m_pObject && !world->pPrecip->spLastPrecipRoot.m_pObject);
    CHECK(!world->pPrecip->pParent && !world->pPrecip->pQueuedModel && world->pPrecip->fBirthRate == 0);
#endif
    world->pClouds->usNumLayers = 3;
    world->fWindSpeed = 3.5f;
    world->fCurrentGameHour = 19.75f;
    world->eMode = Sky::SM_FULL;
    world->fCurrentWeatherPct = 0.75f;
    world->fFlash = 0.1f;
    CHECK(world->pClouds->GetOffset58() == 3 && world->GetFieldCC() == 3.5f);
    CHECK(world->GetFieldEC() == 19.75f && world->Sky_GetMode() == Sky::SM_FULL);
    CHECK(world->Sky_GetCurrentWeatherPct() == 0.75f && world->Sky_GetFlash() == 0.1f);
    NiPointer<NiNode> parent(new NiNode(0)), root(new NiNode(0)), moons(new NiNode(0));
    parent->AddObjectAt(0, root);
    world->spRoot = root.m_pObject;
    world->spMoonsRoot = moons.m_pObject;
    CHECK(root->NiRefObject::GetRefCount() == 3 && moons->NiRefObject::GetRefCount() == 2);
#ifdef _M_IX86
    world->pPrecip->pParent = parent.m_pObject;
    world->pPrecip->spCurrentPrecipRoot = root;
    world->pPrecip->spLastPrecipRoot = moons;
    CHECK(root->NiRefObject::GetRefCount() == 4 && moons->NiRefObject::GetRefCount() == 3);
    CHECK(parent->NiRefObject::GetRefCount() == 1);
#endif

    // These opaque identities are compared only, never dereferenced.
    auto* weather = reinterpret_cast<TESWeather*>(static_cast<uintptr_t>(0x12345678u));
    auto* other = reinterpret_cast<TESWeather*>(static_cast<uintptr_t>(
        sizeof(void*) == 8 ? 0x112345678ull : 0x12345679ull));
    auto* first = new SkySound(BSSoundHandle(1), weather, 1, 0x81000001u);
    world->pCurrentWeather = other;
    CHECK(world->GetAudioBackendData() == other);
    auto* dead = new SkySound(BSSoundHandle(2), other, 3, 2);
    auto* last = new SkySound(BSSoundHandle(3), other, 2, 3);
    world->pSkySoundList->AddHead(first);
    world->pSkySoundList->AddHead(dead);
    world->pSkySoundList->AddHead(last);
    CHECK(world->FindSkySound(0x81000001u, weather) && !world->FindSkySound(0x81000001u, other));
    dead->SkySound_SetNextCheck(77);
    dead->SkySound_FlagToKill();
    CHECK(dead->SkySound_GetNextCheck() == 77);
    dead->SkySound_SetNextCheck(0x80000002u);
    CHECK(dead->SkySound_IsFlaggedToBeKilled() && dead->SkySound_GetNextCheck() == 2);
    FnvSky::thunderCount = 1;
    FnvSky::pendingRemoval = true;
    world->PruneWeatherSounds();
    CHECK(!FnvSky::thunderCount && !FnvSky::pendingRemoval && !world->FindSkySound(2, other));
    CHECK(liveHandles == 2 && releases == 1 && !stops);
    CHECK(world->pSkySoundList->m_item == first && world->pSkySoundList->m_pkNext->m_item == last);
    world->StopPlayingAllWeatherSounds();
    CHECK(stops == 2 && releases == 1);
    world->ClearWeatherSounds();
    world->ClearWeatherSounds();
    CHECK(!world->pSkySoundList->m_item && !world->pSkySoundList->m_pkNext);
    CHECK(stops == 2 && releases == 3 && !liveHandles);
    world->pSkySoundList->AddHead(new SkySound(BSSoundHandle(4), weather, 1, 4));
    world->pSkySoundList->AddHead(new SkySound(BSSoundHandle(5), other, 2, 5));
    FnvStartup::DestroyWorldSky(world);
    FnvStartup::DestroyWorldSky(world);
    CHECK(!world && !Sky::pInstance && order == 1234567);
    CHECK(!root->m_pkParent && !parent->GetChildAt(0));
    CHECK(parent->NiRefObject::GetRefCount() == 1);
    CHECK(root->NiRefObject::GetRefCount() == 1 && moons->NiRefObject::GetRefCount() == 1);
    CHECK(!liveHandles && stops == 2 && releases == 3);
    std::puts("Sky: 7 components in order, root detached, 0 live handles, 2 stops, 3 releases.");
}
