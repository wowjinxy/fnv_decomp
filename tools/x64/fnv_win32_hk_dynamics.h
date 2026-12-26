#pragma once
#include "fnv_win32_hk_job_storage.h"

// D01E50 passes the job's context at +1C, the queue, and the original
// in/out slot. The local typed records used by the handlers are prefixes.
using FnvDynamicsJob = int __cdecl(void*, void*, void*);
FnvDynamicsJob hkCpuAgentSectorJob;
FnvDynamicsJob hkCpuPostCollideJob;
FnvDynamicsJob hkCpuBuildAccumulatorsJob;
FnvDynamicsJob hkpSingleThreadedJobsOnIsland_cpuFireJacobianSetupCallbackJob;
FnvDynamicsJob hkCpuBuildJacobiansJob;
FnvDynamicsJob hkCpuSolveApplyGravityJob;
FnvDynamicsJob hkCpuSolveIntegrateVelocitiesJob;
FnvDynamicsJob hkCpuSolveExportResultsJob;
FnvDynamicsJob hkCpuIntegrateMotionJob;
namespace fnv_00d94570 { FnvDynamicsJob hkCpuSolveConstraintBatchJob; }
namespace fnv_00d94340 { FnvDynamicsJob hkCpuSplitSimulationIslandJob; }
