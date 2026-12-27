"""Exclude repeated helpers from three narrow Win32 variant builds."""
from x86_curve_owners import definition


TRACK = 'src/havok/animation/animation/animation/util/hkatrackanalysis'
COUNTERS = (
    '__declspec(noinline) void __cdecl Analyze(',
    '__declspec(noinline) void __cdecl CountTail(',
)
# Base files own these helpers. Each variant still provides its own
# single mapped function. No overload with a different signature moves.
COPIES = {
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
