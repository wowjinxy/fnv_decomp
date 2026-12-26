"""Win32: use the single transformed-body walker at CFE1D0."""
import re
from x64_hk_process_agent import MACHINE

NN = MACHINE.replace('_rtm_variant', '')
PROVIDER = NN.replace('.cpp', '_gs_ehsc_nogs_noehsc_variant.cpp')
ONE = NN.replace('/nn/hkpagentnn', '/1n/hkpagent1n')
PROCESS = ONE.replace('.cpp', 'process_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp')
WORLD = 'src/havok/physics/dynamics/world/util/hkpworldagentutil.cpp'
NAME = 'hkAgentMachine_processTransformedShapes'


def port_transformed(s, path):
    if path not in (PROVIDER, NN, MACHINE, ONE, PROCESS, WORLD):
        return s

    def sub(pattern, replacement, expected=1):
        nonlocal s
        s, n = re.subn(pattern, replacement, s)
        if n != expected:
            raise ValueError(f'{path}: {pattern}: expected {expected}, found {n}')

    if path == PROVIDER:
        sub(r'Entry\* __cdecl ' + NAME + r'\(Entry\* cdBody,[^\n]+\)\n\{', '''
const hkpCdBody* __cdecl hkAgentMachine_processTransformedShapes(
    const hkpCdBody* body, hkpCdBody* bodies, hkMotionState* motion,
    unsigned int numSlots, unsigned char* cdBodyHasTransformFlag)
{
    static_assert(sizeof(Entry) == 16 && offsetof(Entry, data) == 8 && offsetof(Entry, parent) == 12);
    static_assert(offsetof(Node, type) == 12 && offsetof(Node, next) == 20 &&
                  offsetof(Node, v20) == 32 && offsetof(Node, rows) == 48 && sizeof(hkVector4) == 16);
    const Entry* cdBody = reinterpret_cast<const Entry*>(body);
    Entry* newCdBodies = reinterpret_cast<Entry*>(bodies);
    hkVector4* newMotionStates = reinterpret_cast<hkVector4*>(motion);''')
        sub(r'    Entry\* parent;\n\};\nstruct Node\n', '    const Entry* parent;\n};\nstruct Node\n')
        sub(r'    return cdBody;\n}', '    return reinterpret_cast<const hkpCdBody*>(cdBody);\n}')
    elif path in (NN, MACHINE):
        sub(r'void\* __cdecl ' + NAME + r'\(void\* cdBody,[^\n]+;', '')
        if path == NN:
            sub(r'FUN_00cfeba0_Result results\[8\];', '''static_assert(sizeof(FUN_00cfeba0_Result) == 16 && sizeof(FUN_00cfeba0_Node) == 176 && alignof(FUN_00cfeba0_Node) == 16);
    FUN_00cfeba0_Result results[8];''')
            sub(NAME + r'\((h[12]), (&results\[\d\]), (&elems\[\d\]), 4, &flag\)',
                r'const_cast<hkpCdBody*>(::' + NAME + r'(static_cast<const hkpCdBody*>(\1), reinterpret_cast<hkpCdBody*>(\2), reinterpret_cast<hkMotionState*>(\3), 4, &flag))', 2)
        else:
            sub(r'LocalM128 motionStatesAStorage\[', '''static_assert(sizeof(hkpCdBody) == 16 && sizeof(hkMotionState) == 176 && alignof(LocalM128) == 16);
        LocalM128 motionStatesAStorage[''')
            sub(r'\(const hkpCdBody\*\)(?:::)?' + NAME + r'\(\(void\*\)(\w+), (\w+), (\w+), 4,\s*&(\w+)\)',
                r'::' + NAME + r'(\1, \2, \3, 4, reinterpret_cast<unsigned char*>(&\4))', 6)
    elif path == PROCESS:
        for name, count in (('GetTransformedCdBody', 4), ('Q43', 2)):
            sub(r'const hkpCdBody\* __cdecl ' + name + r'\([^;]+?cdBodyHasTransformFlag\);', '')
            sub(name + r'\((\*modifiedBody[AB]Ptr),\s*(\w+),\s*(\w+),\s*numSlotsForTransformedCdBodies,\s*(\w+)\)',
                r'::' + NAME + r'(\1, \2, \3, numSlotsForTransformedCdBodies, reinterpret_cast<unsigned char*>(&\4))', count)
        sub(r'const int numSlotsForTransformedCdBodies = 4;',
            '''static_assert(sizeof(hkpCdBody) == 16 && sizeof(hkMotionState) == 176 && alignof(hkMotionState) == 16);
    const int numSlotsForTransformedCdBodies = 4;''', 2)
        sub(r'(\w+<\w+> cdBodyHasTransformFlag = 0;)', r'\1 static_assert(sizeof(cdBodyHasTransformFlag) == 1);', 2)
    elif path == ONE:
        sub(r'const S_00da40e0_CdBody\* __cdecl ' + NAME + r'\([^;]+?cdBodyHasTransformFlag\);',
            '''static_assert(sizeof(S_00da40e0_CdBody) == 16 && sizeof(S_00da40e0_MotionState) == 176 && alignof(S_00da40e0_MotionState) == 16);''')
        sub(NAME + r'\((pBody[AB]), (\w+), (\w+), 4, (\w+)\)',
            r'reinterpret_cast<const S_00da40e0_CdBody*>(::' + NAME + r'(reinterpret_cast<const hkpCdBody*>(\1), reinterpret_cast<hkpCdBody*>(\2), reinterpret_cast<hkMotionState*>(\3), 4, &\4))', 3)
    else:
        sub(r'S_00cc0f40_Coll\* __cdecl ' + NAME + r'\([^\n]+;', '')
        sub(r'unsigned int outB\[16\];', '''unsigned int outB[16];
    // Only the radius at +A0 is stored in the last motion vector.
    static_assert(sizeof(bufA) == 3 * 176 + 0xa4 && sizeof(bufB) == sizeof(bufA));
    static_assert(sizeof(outA) == 64 && sizeof(outB) == 64 && sizeof(flag.v) == 1);''')
        sub(NAME + r'\((coll[AB]), (out[AB]), (buf[AB]), 4, &flag.v\)',
            r'reinterpret_cast<S_00cc0f40_Coll*>(const_cast<hkpCdBody*>(::' + NAME + r'(reinterpret_cast<const hkpCdBody*>(\1), reinterpret_cast<hkpCdBody*>(\2), reinterpret_cast<hkMotionState*>(\3), 4, reinterpret_cast<unsigned char*>(&flag.v))))', 2)
    return '#include "fnv_win32_hk_transformed.h"\n' + s
