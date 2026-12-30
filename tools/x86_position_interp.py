"""Win32 0109881C keyed point interpolator, controllers and startup factory."""
from x86_blend_loaders import ANIM, SDM, check_functions
from x86_doors import block, edit
from x86_position_data import POINT

EXTRA = ANIM + 'nifloatsextradatapoint3controller.cpp'
CONTROLLER = ANIM + 'nipoint3interpcontroller.cpp'
INCLUDE = '#include "NiPoint3Interpolator.h"\n'


def position_interp(text, path):
    if path == 'include/NiPoint3Interpolator.h':
        text = block(text, '    bool Update(float fTime,', '    void SetPoseValue(NiPoint3 kPoseValue);',
                     '    static const NiRTTI ms_RTTI;\n')
        text = edit(text, '    NiPosData* m_spPosData;', '    NiPointer<NiPosData> m_spPosData;')
        return '#include "NiPointer.h"\n' + text + '\nNiObject* __cdecl NiPoint3Interpolator_CreateObject();\n'
    if path == SDM:
        text = edit(text, 'void NiPoint3Interpolator_CreateObject();', '')
        return INCLUDE + edit(text, 'FUN_00a64900(s_sz46, NiPoint3Interpolator_CreateObject);',
                              'NiStream::RegisterObjectLoader(s_sz46, NiPoint3Interpolator_CreateObject);')
    if path == POINT:
        check_functions(text, 'a49870 9c6c30 a49530 a49ae0 a49410 a49420 a49430 a49440 a49590 a495c0 '
                              'a49640 a49460 a49500 a494b0 a495f0 a497b0 a499a0 a49b30 a49bb0 d46c90 '
                              'a49650 a49690 a49a30 a49a80')
        # Keep the independent VATS method in this unit with its own headers.
        text = block(text, '#include "nipoint3interpolator_unit.h"', '#include "nipoint3interpolator_create.h"', '')
        text = block(text, 'static_assert(sizeof(NiPoint3Interpolator)', '#pragma optimize("", off)', '')
        text = block(text, '#pragma optimize("", on)', 'unsigned NiPoint3Interpolator::ChannelType(',
                     '#pragma optimize("", on)\n#include "fnv_win32_position_interp.inl"\n')
        text = edit(text, 'return m_spPosData ? unsigned(', 'return m_spPosData.m_pObject ? unsigned(')
        return edit(text, 'return !m_spPosData &&', 'return !m_spPosData.m_pObject &&')
    if path == CONTROLLER:
        text = edit(text, 'extern const NiRTTI g_011f3f70;', '')
        return edit(text, '&g_011f3f70', '&NiPoint3Interpolator::ms_RTTI')
    if path == EXTRA:
        # A4ED50 loads three adjacent floats and calls A494B0. Vec12
        # elsewhere also describes unrelated geometry; keep those uses.
        text = edit(text, 'extern GlobalObjectO2_00a7b610 g_011f3f70;', '')
        text = block(text, 'struct Holder00 {', '// @fnv 0x00a4ed50', '')
        text = edit(text, '    Vec12 kPt;', '    NiPoint3 kPt;')
        text = edit(text, '(const NiRTTI*)&g_011f3f70', '&NiPoint3Interpolator::ms_RTTI')
        text = edit(text, '((Holder00*)pkFloatInterp)->SetPoseValue(kPt);',
                    'static_cast<NiPoint3Interpolator*>(pkFloatInterp)->SetPoseValue(kPt);')
        text = block(text, 'void* __cdecl Object_DispatchCommandFour(unsigned int);', '// @fnv 0x00a4eb50', '')
        text = edit(text, '    Vec12 v;', '    NiPoint3 v;')
        return INCLUDE + block(text, '    Vec12Sink* p =', '\n}',
                                '    return reinterpret_cast<int>(new NiPoint3Interpolator(v));')
    return text
