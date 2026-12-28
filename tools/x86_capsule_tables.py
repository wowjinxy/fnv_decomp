"""Use the real Win32 capsule/triangle callbacks, not no-argument overloads."""
from x86_doors import edit

CAPSULE = 'src/havok/physics/collide/agent/convexagent/capsuletriangle/hkpcapsuletriangleagent'
DIRECT = CAPSULE + '_gs_ehsc_nogs_noehsc_variant.cpp'
REVERSE = CAPSULE + '.cpp'
REGISTER = CAPSULE + '_rtm_variant.cpp'

FORWARD = '''
#include "fnv_win32_capsule_table.h"
extern "C" void* __cdecl CreateObjectFromFactory(int, int*, int, int);
struct Body;
struct Input;
struct PenetrationCollector;
void __cdecl Object_CollectPenetratingBodyPair(Body*, Body*, Input*, PenetrationCollector*);
struct IterativeSweep_hkpCdBody;
struct IterativeSweep_hkpLinearCastCollisionInput;
struct IterativeSweep_hkpCdPointCollector;
void Object_ProcessEntries_00daf8e0(const IterativeSweep_hkpCdBody*, const IterativeSweep_hkpCdBody*,
    const IterativeSweep_hkpLinearCastCollisionInput*, IterativeSweep_hkpCdPointCollector*,
    IterativeSweep_hkpCdPointCollector*);

// @fnv 0x00d3ab60
void Object_InitializeAgentFunctionTable_00d3ab60(void* table)
{
    FnvCapsuleTriangle::fill(table, &CreateObjectFromFactory, &Object_CollectPenetratingBodyPair,
        &hkpCapsuleTriangleAgent::staticGetClosestPoints, &Object_ProcessEntries_00daf8e0, false);
}
'''
FLIPPED = '''
#include "fnv_win32_capsule_table.h"
// @fnv 0x00d3ab90
void __cdecl Hkpcapsuletriangleagent_UpdateState_00d3ab90(void** table)
{
    FnvCapsuleTriangle::fill(table, &hkpCapsuleTriangleAgent_createTriangleCapsuleAgent,
        &fnv_00d3b1a0::hkpSymmetricAgentLinearCast_hkpCapsuleTriangleAgent_staticGetPenetrations,
        &hkpSymmetricAgentLinearCast_hkpCapsuleTriangleAgent_staticGetClosestPoints,
        static_cast<void (__cdecl *)(unsigned, unsigned, const MotionPacket*, unsigned, unsigned)>(
            &Object_UpdateFields_00d3ac80), true);
}
'''


def capsule_tables(text, path):
    if path == REGISTER:
        # Keep both registration paths and their calls to the shared initializers.
        start = text.index('typedef void(__cdecl* FnA_d3a280)')
        end = text.index('// @fnv 0x00d3abc0', start)
        return text[:start] + text[end:]
    if path == DIRECT:
        # Only this unit declares the complete hkpCapsuleTriangleAgent.
        start = text.index('void CreateObjectFromFactory();')
        end = text.index('void Object_InitializeAgentFunctionTable_00d3ab60(', start)
        text = edit(text[:start] + text[end:], 'void __cdecl Object_ProcessEntries_00daf8e0();', '')
        start = text.index('extern "C" void __cdecl Object_ProcessEntries_00daf8e0(')
        return text[:start] + text[text.index(';', start)+1:] + FORWARD
    if path == REVERSE:
        # The symmetric implementations are defined later in this file.
        # Keep the separate multisphere registrations and their own imports.
        start = text.index('void CreateObjectFromFactory();')
        end = text.index('void __cdecl hkpMultiSphereTriangleAgent_createTriangleMultiSphereAgent();', start)
        return text[:start] + 'void Object_CollectPenetratingBodyPair();\n' + text[end:] + FLIPPED
    return text
