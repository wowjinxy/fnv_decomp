// Native implementation of BSSceneGraph (0x00c517b0) and SceneGraph (0x00878610).
#include <cstdio>
#include "fnv_startup_scene.h"
#include "fnv_scene_projection.h"
#include "fnv_setting_globals.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#include "SceneGraph.h"
#include "BSCullingProcess.h"
#include "NiRTTI.h"
#include "NiRenderer.h"
#include "NiRenderTargetGroup.h"
#include "Ni2DBuffer.h"
#include "NiUpdateData.h"
#include "TES.h"
#include "TESObjectCELL.h"
#include "TESWorldSpace.h"
#include "BGSTerrainManager.h"
#include "Sky.h"
#include "MemoryManager.h"

extern TES* g_TES;
extern MemoryManager g_memoryManager;
#include "fnv_screen_size.h"

namespace {
void SetGraphName(NiAVObject& object, const char* graph, const char* part)
{
    char name[512];
    _snprintf_s(name, sizeof(name), _TRUNCATE, "%s%s", graph, part);
    object.NiObjectNET::SetName(NiFixedString(static_cast<const char*>(name)));
}

NiPointer<SceneGraph> g_011deb7c;
// The shader manager holds a reference independent of the graph's reference.
NiPointer<NiCamera> g_011f95d8;
}

const NiRTTI BSSceneGraph::ms_kRTTI("BSSceneGraph", &NiNode::ms_kRTTI);
const NiRTTI SceneGraph::ms_kRTTI("SceneGraph", &BSSceneGraph::ms_kRTTI);
const NiRTTI* BSSceneGraph::GetRTTI() const { return &ms_kRTTI; }
const NiRTTI* SceneGraph::GetRTTI() const { return &ms_kRTTI; }

BSSceneGraph::BSSceneGraph(const char* name, bool menu, NiCamera* inputCamera)
    : NiNode(0), culler(new BSCullingProcess(static_cast<NiVisibleArray*>(nullptr))), menuSceneGraph(menu)
{
    SetGraphName(*this, name, "Root Node");
    NiPointer<NiNode> root = new NiNode(0);
    SetGraphName(*root, name, "Root CameraNode");
    AttachChildInAvailableSlot(static_cast<NiAVObject*>(root.m_pObject), true);

    camera = inputCamera;
    if (!camera)
    {
        camera = new NiCamera;
        SetGraphName(*camera, name, "Root Camera");
        camera->m_kPort = FnvStartup::WorldViewport;
        auto& rotate = camera->m_kLocal.m_Rotate.m_pEntry;
        rotate[0][0] = 0.0f; rotate[0][1] = 0.0f; rotate[0][2] = 1.0f;
        rotate[1][0] = 1.0f; rotate[1][1] = 0.0f; rotate[1][2] = 0.0f;
        rotate[2][0] = 0.0f; rotate[2][1] = 1.0f; rotate[2][2] = 0.0f;
        camera->m_fMinNearPlaneDist = 1.0f;
        const auto nearDistance = *g_01203144.Float();
        if (nearDistance > 0.0f)
            camera->m_fMaxFarNearRatio = GetFarDistance() / nearDistance;
        SetCameraFOV(*g_01203150.Float(), true, nullptr, false);
    }
    SetCameraScene();
    NiAVObject_SetAlwaysDraw(true);
    FnvStartup::SetSceneBits(m_uFlags, 0x2000, true);
}

BSSceneGraph::~BSSceneGraph()
{
    camera = nullptr;
    culler.reset();
    if (extraSceneData)
        FnvStartup::DestroySceneExtraData(extraSceneData);
}

SceneGraph::SceneGraph(const char* name, bool menu, NiCamera* inputCamera) : BSSceneGraph(name, menu, inputCamera) {}
NiCamera* SceneGraph::GetCamera() { return BSSceneGraph::GetCamera(); }
NiCamera* BSSceneGraph::GetCamera() { return camera.m_pObject; }
NiNode* BSSceneGraph::GetCameraRoot()
{
    return m_kChildren.m_usSize ? static_cast<NiNode*>(m_kChildren.m_pBase[0].m_pObject) : nullptr;
}
BSCullingProcess* BSSceneGraph::GetCullingProcess() const { return culler.get(); }

void BSSceneGraph::SetCameraScene()
{
    auto* root = GetCameraRoot();
    if (root && camera && camera->m_pkParent != root)
    {
        if (auto* old = camera->m_pkParent)
            old->RemoveObject(camera.m_pObject);
        root->AttachChildInAvailableSlot(static_cast<NiAVObject*>(camera.m_pObject), true);
        NiUpdateData data(0.0f, false, false);
        camera->NiAVObject::Update(data);
    }
}

float BSSceneGraph::GetFarDistance()
{
    if (menuSceneGraph)
        return 20480.0f; // PC 0x01083c64
    const float nearLOD = *g_01203120.Float();
    const float farLOD = *g_0120312c.Float();
    return nearLOD + (farLOD - nearLOD) * *g_01203138.Float();
}

// SceneGraph's override, 0x008786b0. During construction the base's override
// is selected by C++; world-space/terrain selection applies after initialization.
float SceneGraph::GetFarDistance()
{
    if (menuSceneGraph)
        return BSSceneGraph::GetFarDistance();
    constexpr float farExterior = 353840.0f; // PC 0x010c26d8
#if defined(_M_IX86)
    // 008786E4 / 008786F3: the second world read feeds the terrain query.
    const bool noTerrain = !g_TES || !g_TES->GetParentWorldSpace() ||
        g_TES->GetParentWorldSpace()->GetWorldTerrainManager()->GetHasLOD();
    auto* interior = g_TES ? g_TES->GetInteriorCell() : nullptr;
    auto* sky = interior ? g_TES->GetSky() : nullptr;
#else
    auto* world = g_TES ? g_TES->GetHitSound() : nullptr;
    auto* terrain = world ? world->GetWorldTerrainManager() : nullptr;
    const bool noTerrain = !terrain || terrain->FUN_00454b70();
    auto* interior = g_TES ? g_TES->GetPrevPath() : nullptr;
    auto* sky = interior ? g_TES->GetLogDate() : nullptr;
#endif
    if (!sky || sky->Sky_GetMode() != 1)
        return noTerrain ? farExterior : BSSceneGraph::GetFarDistance();
    const float maxIndoor = noTerrain ? farExterior : *g_0120312c.Float();
    float distance = interior->GetInteriorLightValue();
    if (!(distance > 0.0f && distance <= maxIndoor))
        distance = maxIndoor;
    if (noTerrain)
        return distance;
    const float minimum = *g_01203120.Float();
    return minimum + (distance - minimum) * *g_01203138.Float();
}

void BSSceneGraph::SetCameraFOV(float degrees, bool force, NiCamera* overrideCamera, bool setLODMult)
{
    auto* target = overrideCamera ? overrideCamera : camera.m_pObject;
    if (!target)
        return;
    const float defaultFov = *g_01203150.Float();
    if (!overrideCamera && !force && cameraFov == degrees)
    {
        if (setLODMult && defaultFov > 0.0f)
            target->m_fLODAdjust = degrees / defaultFov;
        return;
    }
    const auto& port = target->m_kPort;
    float width = port.m_fMaximumU - port.m_fMinimumU;
    float height = port.m_fMinimumV - port.m_fMaximumV;
    if (auto* renderer = NiRenderer::ms_pRenderer)
    {
        width *= static_cast<float>(Renderer_GetScreenWidth());
        height *= static_cast<float>(Renderer_GetScreenHeight());
        const auto* current = renderer->GetCurrentRT();
        if (current && current != renderer->GetDefaultRT())
        {
            if (const auto* color = current->GetBuffer_00ee84f0(0))
            {
                width = static_cast<float>(color->GetWidth());
                height = static_cast<float>(color->GetHeight());
            }
        }
    }
    NiFrustum frustum{};
    if (!FnvStartup::BuildSceneFrustum(frustum, degrees, *g_01203144.Float(), GetFarDistance(), width, height,
                                       menuSceneGraph && overrideCamera == nullptr))
        return;
    if (!overrideCamera)
        cameraFov = degrees;
    target->m_fMaxFarNearRatio = frustum.farPlane / frustum.nearPlane;
    target->UpdateViewFrustum(frustum);
    NiUpdateData data(0.0f, false, false);
    target->NiAVObject::Update(data);
    if (setLODMult && defaultFov > 0.0f)
        target->m_fLODAdjust = degrees / defaultFov;
}

void BSSceneGraph::UpdateCameraFOV()
{
#if defined(_M_IX86)
    // 00C52520 resets the camera port to [0,1,1,0] before the FOV call.
    static_assert(offsetof(NiCamera, m_kPort) == 0x100);
    GetCamera()->m_kPort = FnvStartup::WorldViewport;
#endif
    SetCameraFOV(cameraFov, true, nullptr, false);
}

void BSSceneGraph::SetViewDistanceBasedOnFrameRate(float seconds)
{
    if (!camera || !*g_01203188.Bool() || !(seconds > 0.0f) || !std::isfinite(seconds))
        return;
    static float previous = GetFarDistance();
    const auto low = *g_01203194.Int();
    const auto high = *g_012031a0.Int();
    if (low <= 0 || high <= 0 || !(seconds > 1.0 / low || seconds < 1.0 / high))
        return;
    const float blend = static_cast<float>((1.0 / seconds - low) / high);
    const float minimum = static_cast<float>(*g_012031ac.Int());
    const float far = GetFarDistance();
    const float desired = blend > 1.0f ? far : blend > 0.0f ? minimum + (far - minimum) * blend : minimum;
    if (std::fabs(desired - previous) > 10.0f)
    {
        previous += (desired - previous) * seconds;
        auto view = camera->GetViewFrustum();
        view.farPlane = previous;
        camera->UpdateViewFrustum(view);
    }
}

SceneGraph* FnvStartup::WorldScene() noexcept { return g_011deb7c.m_pObject; }
NiNode* FnvStartup::WorldCameraRoot() { return g_011deb7c ? g_011deb7c->GetCameraRoot() : nullptr; }
void FnvStartup::SetWorldScene(SceneGraph* scene) { g_011deb7c = scene; }
void FnvStartup::SetShaderSceneCamera(NiCamera* camera) { g_011f95d8 = camera; }
