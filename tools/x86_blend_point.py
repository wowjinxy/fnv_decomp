"""Win32 NiBlendPoint3Interpolator and the PC invalid-position vector."""
from x86_doors import block, edit
from x86_blend_loaders import ANIM, SDM, check_functions

POINT = ANIM + 'niblendpoint3interpolator.cpp'
CONTROL = ANIM + 'nitransformdata.cpp'
INVALID = 'extern const NiPoint3 DAT_011a9424;'


def blend_point(text, path):
    if path == SDM:
        factory = 'NiBlendPoint3Interpolator_CreateObject'
        if 'static const char s_sz05[] = "NiBlendPoint3Interpolator";' not in text:
            raise ValueError('Review Point3 registration')
        text = edit(text, f'void {factory}();', f'NiObject* __cdecl {factory}();')
        return edit(text, f'FUN_00a64900(s_sz05, {factory});',
                    f'NiStream::RegisterObjectLoader(s_sz05, {factory});')
    if path == 'include/NiBlendPoint3Interpolator.h':
        text = edit(text, '    NiBlendPoint3Interpolator(bool', '''    static const NiRTTI ms_RTTI;
    NiBlendPoint3Interpolator();
    NiBlendPoint3Interpolator(bool''')
        text = edit(text, 'virtual ~NiBlendPoint3Interpolator();', '~NiBlendPoint3Interpolator() override = default;')
        # A43330 and A40A00 jump directly to the inherited implementations.
        text = block(text, '    virtual void LinkObject(', '    virtual void SaveBinary(', '')
        return edit(text, '    bool Update(float time, NiObjectNET* pkInterpTarget, NiPoint3& value);\n', '')
    if path == ANIM + 'nipoint3interpolator_unit.h':
        return block(text, 'extern "C" float DAT_011a9424;', '#endif', INVALID + '\n\n')
    if path == ANIM + 'nipoint3interpolator.cpp':
        text = edit(text, 'extern "C" float DAT_011a9424;', '')
        text = edit(text, 'reinterpret_cast<const NiPoint3&>(DAT_011a9424)', 'DAT_011a9424', 2)
        for address, field in zip(('011a9424', '011a9428', '011a942c'), 'xyz'):
            text = edit(text, f'extern float DAT_{address};', '')
            for op in ('!=', '=='):
                text = edit(text, f'{op} DAT_{address}', f'{op} DAT_011a9424.{field}', 2 if op == '!=' else 1)
        return text
    if path == CONTROL:
        text = block(text, 'struct BlendPoint3Stub', '// @fnv 0x00a4eaa0', '')
        text = block(text, '    BlendPoint3Stub* p =', '\n}',
                     '    return new NiBlendPoint3Interpolator(bManagerControlled, fWeightThreshold, ucArraySize);')
        return '#include "NiBlendPoint3Interpolator.h"\n' + text
    if path != POINT:
        return text
    return point_methods(text)


def point_methods(text):
    check_functions(text, 'a55b90 a55e00 a55af0 a55ec0 a55ef0 a55a60 a55a80 a55ad0 '
                          'a55b00 a55b20 a55a10 a55e60 a55c30')
    text = block(text, '#include "../../../../include/BSFadeNode.h"', '// @fnv 0x00a55b90',
                 '#include "fnv_win32_blend_point.inl"\n\n')
    text = block(text, 'struct GlobalObjectO2_00a7b610\n{\n    int x;', '// Blends successful controller values', '')
    text = edit(text, 'NiBlendPoint3Interpolator::Update(', 'NiBlendPoint3Interpolator::UpdatePoint3(')
    text = edit(text, 'BlendPointShell::NiBlendPoint3Interpolator_BlendValues(',
                'NiBlendPoint3Interpolator::UpdateSingleInterpolator(')
    text = edit(text, 'if (!GetTime(i, updateTime))', '''if (m_uFlags & 1)
                updateTime = item.m_fLastEvaluationTime;
            if (updateTime == INVALID_TIME)''')
    text = edit(text, 'item.m_spControllerInterpolator', 'item.m_spControllerInterpolator.m_pObject', 2)
    text = edit(text, 'Add(m_kPoint3Value, scaledPoint);', 'm_kPoint3Value += scaledPoint;')
    return edit(text, 'DAT_0109696c', 'INVALID_TIME')
