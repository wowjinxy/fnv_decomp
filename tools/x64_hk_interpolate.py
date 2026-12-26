"""Win32 CF1510 call sites; the 1n and nn temporaries each have two poses."""
from x64_hk_relative import SWEEP, COLLIDE
from x64_hk_process_agent import MACHINE, CONTINUOUS
from x64_hk_transformed import NN, ONE

PREDICT = COLLIDE + 'convexagent/gjk/hkppredgskfagent_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'
INIT = ONE.replace('machine.cpp', 'machineprocess.cpp')
INCLUDE = '#include "fnv_win32_hk_interpolate.h"\n'


def port_interpolate(s, path):
    if path not in (SWEEP, MACHINE, PREDICT, INIT, NN, CONTINUOUS):
        return s

    def change(old, new='', count=1):
        nonlocal s
        if s.count(old) != count:
            raise ValueError(f'{path}: recheck {old}')
        s = s.replace(old, new)

    if path == PREDICT:
        change('void __cdecl ComputeTransformAtTime(const hkSweptTransform&sweptTrans,hkTime time,hkTransform&transformOut);')
        change('MotionUtilities::ComputeTransformAtTime(', '::hkSweptTransformUtil_lerp2(', 2)
    elif path == MACHINE:
        change('void __cdecl hkSweptTransformUtil_lerp2(const hkSweptTransform& st, hkReal t, hkTransform& out);')
    elif path == CONTINUOUS:
        start = s.index('struct Se4b0_Transform {')
        end = s.index('void hkAlgorithm_quickSortRecursive_', start)
        s = s[:start] + s[end:]
        change('Se4b0_MotionState motionState;', 'hkMotionState motionState;')
        change('Se4b0_MotionState* ms = &body->motionState;', '''static_assert(offsetof(Se4b0_Body, motionState) == 0xf0 && offsetof(hkMotionState, m_kSweptTransform) == 0x40);
        hkMotionState* ms = &body->motionState;''')
        change('hkSweptTransformUtil_lerp2(ms->swept, time, ms->transform);',
               '::hkSweptTransformUtil_lerp2(ms->m_kSweptTransform, time, ms->m_transform);')
        change('__declspec(nothrow) void hkSweptTransformUtil_lerp2(const hkSweptTransform&,float,hkTransform&) throw();')
    elif path == INIT:
        change('struct DaReceiver\n{\n    void hkTransform_setMulInverseMul(void*, void*);\n};',
               '#include "hkTransform.h"')
        change('void* __cdecl hkSweptTransformUtil_lerp2(void*, float, void*);',
               'static_assert(sizeof(DaDest) == 16 && offsetof(DaSub, unk08) == 8 && offsetof(DaShape, unk50) == 0x50);')
        for side, time, dest in [('unk00', 'value', 'first'), ('unk04', 'temp->unk0c->unk50', 'out')]:
            source = f'(char*)temp->{side}->unk08 + 0x40'
            change(f'hkSweptTransformUtil_lerp2({source}, {time}, {dest});',
                   f'::hkSweptTransformUtil_lerp2(*reinterpret_cast<const hkSweptTransform*>({source}), {time}, *static_cast<hkTransform*>({dest}));')
        change('((DaReceiver*)((char*)result + 0x20))->hkTransform_setMulInverseMul(first, out);',
               '''reinterpret_cast<hkTransform*>((char*)result + 0x20)->hkTransform_setMulInverseMul(
        *static_cast<hkTransform*>(first), *static_cast<hkTransform*>(out));''')
    elif path == NN:
        # This translation unit defines its own SIMD packet. Keep the typed
        # pose opaque here and check the local columns before passing them.
        change('void __cdecl hkSweptTransformUtil_lerp2(const SweptPose&, float, Transform&);',
               '''static_assert(sizeof(SweptPose) == 0x50 && sizeof(Transform) == 0x40);
static_assert(offsetof(MotionPose, swept) == 0x40 && offsetof(PairContext, step) == 0x50);
static_assert(offsetof(PairTemporary, ta) == 0x20 && offsetof(PairTemporary, tb) == 0x60);''')
        for side in 'AB':
            src = f'in.body{side}->GetMotionState()->getSweptTransform()'
            dst = f'temp.t{side.lower()}'
            change(f'hkSweptTransformUtil_lerp2({src}, in.context->step.start, {dst});',
                   f'::hkSweptTransformUtil_lerp2(reinterpret_cast<const hkSweptTransform&>({src}), in.context->step.start, reinterpret_cast<hkTransform&>({dst}));')
            body = f'temp.{side.lower()}'
            change(f'new (&{body}) PairBody(in.body{side}, &{dst});',
                   f'{body}.parent = in.body{side};\n    {body}.motion = &{dst};')
    return INCLUDE + s
