#include "fnv_startup_world.h"
#include "BSTempNode.h"
#include "fnv_native_clear_z_node.h"
#include "BSCullingProcess.h"
#include "BSShaderAccumulator.h"
#include "NiRTTI.h"
#include "NiUpdateData.h"

namespace {
const NiRTTI tempNodeManagerRTTI("BSTempNodeManager", &NiNode::ms_kRTTI);
const NiRTTI tempNodeRTTI("BSTempNode", &NiNode::ms_kRTTI);
const NiRTTI clearZRTTI("BSClearZNode", &NiNode::ms_kRTTI);
}

// 0x004505f0, 0x00c44e20. The base owns the scene children.
BSTempNodeManager::BSTempNodeManager() : NiNode(0), lastUpdate(0.0f) {}
BSTempNodeManager::~BSTempNodeManager() = default;
const NiRTTI* BSTempNodeManager::GetRTTI() const { return &tempNodeManagerRTTI; }
const NiRTTI* BSTempNode::GetRTTI() const { return &tempNodeRTTI; }

// 0x00c44ed0. Track update time on the manager and remaining time on
// each temporary child. Iterate backward because slots can be removed.
void BSTempNodeManager::RemoveExpired(float time)
{
    const float elapsed = lastUpdate == 0.0f ? 0.0f : time - lastUpdate;
    lastUpdate = time;
    for (unsigned index = GetNumChildren(); index != 0;)
    {
        --index;
        auto* temp = dynamic_cast<BSTempNode*>(GetChildAt(index));
        if (temp)
        {
            temp->fTime -= elapsed;
            if (temp->fTime <= 0.0f)
                RemoveNthObject(index);
        }
    }
}

void BSTempNodeManager::UpdateDownwardPass(NiUpdateData& data, unsigned flags)
{
    RemoveExpired(data.GetTime());
    NiNode::UpdateDownwardPass(data, flags);
}

void BSTempNodeManager::UpdateSelectedDownwardPass(NiUpdateData& data, unsigned flags)
{
    RemoveExpired(data.GetTime());
    NiNode::UpdateSelectedDownwardPass(data, flags);
}

void BSTempNodeManager::UpdateRigidDownwardPass(NiUpdateData& data, unsigned flags)
{
    RemoveExpired(data.GetTime());
    NiNode::UpdateRigidDownwardPass(data, flags);
}

void ExteriorCellLoader_Release();
TES::~TES()
{
    FnvStartup::CancelWorldFiles();
    FnvStartup::ShutdownWorld(*this);
    ExteriorCellLoader_Release();
    FnvStartup::StopWorldLoadingServices();
}

// 0x00451530 is the aggregate of both cell-test flags.
bool TES::IsTraveling() { return bRunningCellTests || bRunningCellTests2; }

BSClearZNode::BSClearZNode()
    : NiNode(0), useCustomFrustum(false), clearEnabled(false), farPlane(283840.0f), nearPlane(100.0f)
{
}

#ifdef _M_IX86
// BC29E0 restores both flags and planes before NiNode releases its children.
BSClearZNode::~BSClearZNode()
{
    nearPlane = 100.0f;
    farPlane = 283840.0f;
    clearEnabled = useCustomFrustum = false;
}
#endif

const NiRTTI* BSClearZNode::GetRTTI() const { return &clearZRTTI; }

// 0x00bc2ae0. This branch marks its children as LOD for accumulation.
void BSClearZNode::OnVisible(NiCullingProcess& culler)
{
    auto* bsCuller = dynamic_cast<BSCullingProcess*>(&culler);
    auto* accumulator = bsCuller
        ? dynamic_cast<BSShaderAccumulator*>(bsCuller->m_acRendererDataA.m_pObject) : nullptr;
    if (accumulator)
    {
        accumulator->bAccumulate = false;
        accumulator->eAccumulationMode = BSShaderAccumulator::BSSA_ACCUMLOD;
    }
    NiNode::OnVisible(culler);
    if (accumulator)
    {
        accumulator->bAccumulate = true;
        accumulator->eAccumulationMode = BSShaderAccumulator::BSSA_ACCUMNORMAL;
    }
}

// 0x00450c50 is called after Main publishes g_TES; the water constructor
// attaches its root to that world.
void TES::InitializeWater()
{
    AutoMemContext memory(0x1d, true, __FILE__, __LINE__);
    pWaterSystem = FnvStartup::CreateWorldWater();
}
