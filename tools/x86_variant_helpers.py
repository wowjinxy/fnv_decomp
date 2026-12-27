"""Exclude repeated helpers from narrow Win32 variant builds."""
from x86_curve_owners import definition


TRACK = 'src/havok/animation/animation/animation/util/hkatrackanalysis'
SIMULATION = 'src/havok/physics/dynamics/world/simulation/continuous/hkpcontinuoussimulation'
SOLVER = (
    '__declspec(noinline) __declspec(nothrow) void PartitionMotionPairs(',
    '__declspec(noinline) __declspec(nothrow) void hkLs_toiActivateConstraintsLinkingActivatedEntities(',
    '__declspec(noinline) __declspec(nothrow) BoolFlag hkLs_toiCheckFinalValidityOfCriticalConstraints(',
)
COUNTERS = (
    '__declspec(noinline) void __cdecl Analyze(',
    '__declspec(noinline) void __cdecl CountTail(',
)
# Base files own these helpers. Each variant still provides all its
# mapped functions. No overload with a different signature moves.
COPIES = {
    # Keep the PC virtual +0x214 dispatch and controller +0x410 field
    # in middlehighprocess.cpp. The variant owns acquisition at 0091B700.
    'src/fallout/ai/middlehighprocess_gs_nogs_rtm_variant.cpp': (
        'bool PackageProcessView::MiddleHighProcess_CheckforNewPackage(',
        'void MiddleHighProcessExt::MiddleHighProcess_LoadSitSleepIdle(',
        'bool ActProcess::MiddleHighProcess_ProcessActivate(',
        'bool UseProcess::MiddleHighProcess_ProcessEscortOneHour(',
    ),
    # All six references are in the base solver. Keep its memory-router
    # and step views together, distinct from the mapped raw-pointer APIs.
    SIMULATION + '_ehsc_noehsc_variant.cpp': SOLVER,
    SIMULATION + '_rtm_variant.cpp': SOLVER + (
        '__declspec(noinline) int __cdecl hkLs_localizedSolveToi(const EventQuery&',
    ),
    TRACK + '_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': COUNTERS,
    TRACK + '_rtm_variant.cpp': COUNTERS + (
        '__declspec(noinline) void hkaTrackAnalysis_calcDynamicStatsQsTransform(',
    ),
    'src/havok/common/serialize/data/hkdataobject_rtm_variant.cpp': (
        'void __thiscall ValueHolder::SetValue(',
        'ObjectValue::ObjectValue(void* value) : object(value)',
        '__declspec(noinline) DataClassResult* DataClassResult::SetField00(',
    ),
    'src/staging/blk_005e0000_od_ctx_variant.cpp': (
        'FUN_005eee10::~FUN_005eee10()',
        'void BGSEntryPointFunction_MultiplyValueFunction(',
        'Derived* Derived::UpdateState_005e63f0()',
        'Holder* Holder::BGSEntryPointFunctionData_BGSEntryPointFunctionData()',
    ),
}


def variant_helpers(text, path):
    for signature in COPIES.get(path, ()):
        text = text.replace(definition(text, signature), '', 1)
    return text
