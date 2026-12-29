// Link diagnostics only. Never include in a game build. These are the
// port's unresolved adapters, not the original functions behind them.
#if !defined(_M_IX86) || !defined(FNV_WIN32_LINK_PROBE)
#error Only the Win32 decomp link probe may compile this file.
#endif

#include "fnv_startup_world.h"
#include "fnv_native_havok_types.h"
#include <cstdlib>

class TESFile;
class TESObjectCELL;
class TESObjectREFR;

// Never let a missing initializer or loader appear to run successfully.
namespace FnvStartup {
void CreateWorldSaveServices() { std::abort(); }
void InitializeWorldSky(Sky*) { std::abort(); }
void InstallWorldActivationCallback() { std::abort(); }
void InstallWorldCollisionCallbacks() { std::abort(); }
LoadedAreaBound* CreateLoadedAreaBound(float, float, float, float) { std::abort(); }
TESWaterSystem* CreateWorldWater() { std::abort(); }
void ShutdownWorld(TES&) { std::abort(); }
void ClearAllDeviceOcclusionQueries() { std::abort(); }
void InvalidateCanopyShadowMasksForDeviceReset() { std::abort(); }
void ReinitializeWaterForDeviceReset() { std::abort(); }
}

namespace FnvReferenceRuntime {
void ClearForDeletedRecord(TESObjectREFR&) { std::abort(); }
bool LoadExtraChunk(TESObjectREFR&, TESFile&) { std::abort(); }
void ValidatePatrolScript(TESObjectREFR&) { std::abort(); }
void ParentCellChanged(TESObjectREFR&, TESObjectCELL*) { std::abort(); }
void ResetLoadedData(TESObjectREFR&, bool) { std::abort(); }
void DestroyReference(TESObjectREFR&) { std::abort(); }
}

namespace FnvCellScene {
void ReferenceAdded(TESObjectCELL&, TESObjectREFR&, bool) { std::abort(); }
void ReferenceRemoved(TESObjectCELL&, TESObjectREFR&) { std::abort(); }
}

namespace FnvHavok {
hkReferencedObject* CreateVersionPatchManager() { std::abort(); }
hkReferencedObject* CreateDebugDisplay() { std::abort(); }
ReflectionCatalog RetailGameReflection() { std::abort(); }
}
