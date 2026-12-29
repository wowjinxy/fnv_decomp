// Native Win32 00636BD0 / 00636ED0. These routines borrow the weather
// models. Only the two scene roots and the temporary lookup own references.
#include "fnv_win32_model_queue.h"
#include "fnv_startup_scene.h"
#include "fnv_win32_av_flags.h"
#include "PlayerCharacter.h"
#include "TESObjectCELL.h"
#include "TESWeather.h"
#include "TESSaveLoadGame.h"
#include "Sky.h"
#include "NiGeometry.h"
#include "NiTriBasedGeomData.h"
#include "NiShadeProperty.h"
#include <cstring>

extern PlayerCharacter* _g_thePlayer;
extern TESSaveLoadGame* g_TESSaveLoadGame;
void AddToGlobal(float); // 006377C0

struct RainResource
{
    void* ptr;
    RainResource(int);
    ~RainResource();
};
struct RainManager
{
    bool ModelLoader_FindModel(const char*, RainResource*);
    void ModelLoader_ReleaseFile(const char*);
};

static_assert(offsetof(TESModel, m_kModelFilePath) == 4);
static_assert(offsetof(TESWeather, precipNIF) == 0xc8);
static_assert(offsetof(Sky, pCurrentWeather) == 0x10);
static_assert(offsetof(Sky, pLastWeather) == 0x14);
static_assert(offsetof(Sky, fCurrentWeatherPct) == 0xf4);
static_assert(offsetof(Sky, eMode) == 0xf8);
static_assert(offsetof(Sky, flags) == 0x118);
static_assert(offsetof(NiShadeProperty, iShaderPropertyType) == 0x1c);
static_assert(offsetof(NiGeometry, m_spModelData) == 0xb8);
static_assert(offsetof(NiGeometryData, m_usVertices) == 8);
static_assert(offsetof(NiTriBasedGeomData, m_usTriangles) == 0x40);
static_assert(offsetof(NiNode, m_kChildren) == 0x9c);

static unsigned ModelLength(TESModel* model)
{
    return model->m_kModelFilePath.Length(); // 0048CEE0 -> 004048E0
}

// @fnv 0x00636bd0
void Precipitation::QueuePrecipitationObject(TESModel* model)
{
    if (spLastPrecipRoot.m_pObject)
        return;
    if (model && ModelLength(model))
    {
        const char* path = model->GetModelFilePath();
        reinterpret_cast<QueueHelper*>(g_modelLoader)->ModelLoader_QueueModel_00444040(
            reinterpret_cast<int>(path), 0, 0, 0, false, false, false);
        pQueuedModel = model;
    }
    else
        Load(nullptr);
}

// NiGeometryData and NiTriBasedGeomData still call these slots vf35,
// vf41 and vf42. Preserve the retail thiscall ABI until their declarations
// can be corrected for all subclasses.
static void SetActiveRain(NiTriBasedGeomData* data, unsigned short trianglesPerParticle,
                          unsigned short particles)
{
    using Count = unsigned short (__thiscall*)(NiTriBasedGeomData*);
    using Set = void (__thiscall*)(NiTriBasedGeomData*, int);
    void** table;
    std::memcpy(&table, data, sizeof(table));
    const unsigned active = static_cast<unsigned>(trianglesPerParticle) * particles;
    if (static_cast<unsigned short>(active) == reinterpret_cast<Count>(table[42])(data))
        return;
    reinterpret_cast<Set>(table[41])(data, active);
    reinterpret_cast<Set>(table[35])(data, particles ? data->m_usVertices : 0);
}

static int RainInstances(NiShadeProperty* prop)
{
    int count;
    std::memcpy(&count, reinterpret_cast<const unsigned char*>(prop) + 0x60, sizeof(count));
    return count; // 005F5F80
}

static void BlendRain(NiPointer<NiNode>& root, float fraction, float& total)
{
    // The original stops at the first null child; it does not skip holes.
    for (unsigned i = 0; ; ++i)
    {
        NiAVObject* child = root.m_pObject->m_kChildren.m_pBase[i].m_pObject;
        if (!child)
            break;
        auto* shade = static_cast<NiShadeProperty*>(child->GetProperty(3));
        if (!shade || shade->iShaderPropertyType != 0x12)
            continue;
        auto* geometry = static_cast<NiGeometry*>(child);
        auto* data = static_cast<NiTriBasedGeomData*>(geometry->m_spModelData.m_pObject);
        const unsigned short perInstance = data->m_usTriangles / RainInstances(shade);
        const unsigned short particles = static_cast<unsigned short>(RainInstances(shade) * fraction);
        SetActiveRain(data, perInstance, particles);
        total += RainInstances(shade) * fraction;
    }
}

static void DetachRain(NiNode* parent, NiPointer<NiNode>& root)
{
    if (root.m_pObject)
    {
        parent->RemoveObject(root.m_pObject);
        root = static_cast<NiNode*>(nullptr);
    }
}

static void CullRain(NiNode* root, bool hidden)
{
    if (root)
        reinterpret_cast<FUN_0043b370_cls*>(root)->NiAVObject_SetBit(hidden, 1);
}

// @fnv 0x00636ed0
void Precipitation::Update(float seconds)
{
    Sky* sky = Sky::GetInstance();
    bool hidden = sky->eMode == 1 || sky->eMode == 0;
    TESWeather* current = sky->pCurrentWeather;
    TESWeather* last = sky->pLastWeather;
    const float blend = sky->fCurrentWeatherPct;
    const float begin = current ? current->GetWeatherData(6, 0.999f, 0.0f) : 0.0f;
    const float end = last ? last->GetWeatherData(7, 1.0f, 0.001f) : 0.001f;
    if (g_TESSaveLoadGame->GetLoading())
    {
        FlushAll();
        if (sky->pLastWeather)
            Load(sky->pLastWeather->precipNIF.GetModelFilePath());
        if (sky->pCurrentWeather)
            Load(sky->pCurrentWeather->precipNIF.GetModelFilePath());
    }
    else if (pQueuedModel)
    {
        TESModel* model = &current->precipNIF;
        if (model && ModelLength(pQueuedModel) == ModelLength(model) &&
            !BSstricmp(pQueuedModel->GetModelFilePath(), model->GetModelFilePath()))
        {
            const char* path = current->precipNIF.GetModelFilePath();
            RainResource resource(0);
            auto* models = reinterpret_cast<RainManager*>(g_modelLoader);
            if (models->ModelLoader_FindModel(path, &resource))
            {
                pQueuedModel = nullptr;
                Load(path);
                reinterpret_cast<RainManager*>(g_modelLoader)->ModelLoader_ReleaseFile(path);
            }
        }
        else
        {
            pQueuedModel = nullptr;
            QueuePrecipitationObject(model);
        }
    }
    else if ((sky->flags & 3) && current)
        QueuePrecipitationObject(&current->precipNIF);

    if (blend >= 1.0f)
        DetachRain(pParent, spLastPrecipRoot);
    fBirthRate = 0.0f;
    if (spCurrentPrecipRoot.m_pObject || spLastPrecipRoot.m_pObject)
    {
        AddToGlobal(seconds);
        if (_g_thePlayer && _g_thePlayer->pParentCell && _g_thePlayer->pParentCell->HasWater() &&
            FnvStartup::WorldCameraRoot()->NiAVObject_GetWorldTranslate().z < _g_thePlayer->GetRelevantWaterHeight())
            hidden = true;
        if (spCurrentPrecipRoot.m_pObject)
            BlendRain(spCurrentPrecipRoot, blend > begin ? (blend - begin) / (1.0f - begin) : 0.0f, fBirthRate);
        if (spLastPrecipRoot.m_pObject)
            BlendRain(spLastPrecipRoot, blend < end ? 1.0f - blend / end : 0.0f, fBirthRate);
    }
    CullRain(spCurrentPrecipRoot.m_pObject, hidden);
    CullRain(spLastPrecipRoot.m_pObject, hidden);
}
