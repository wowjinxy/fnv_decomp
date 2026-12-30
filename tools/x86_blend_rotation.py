"""PC rotation blend loader and the WXYZ viewer it uses."""
from x86_doors import block, edit
from x86_blend_loaders import ANIM, SDM, check_functions

ROTATION = ANIM + 'niblendquaternioninterpolator.cpp'
QUATERNION = 'src/gamebryo2.2/corelibs/nimain/niquaternion.cpp'


def blend_rotation(text, path):
    if path == SDM:
        factory = 'NiBlendQuaternionInterpolator_CreateObject'
        if 'static const char s_sz06[] = "NiBlendQuaternionInterpolator";' not in text:
            raise ValueError('Review quaternion registration')
        text = edit(text, f'void {factory}();', f'NiObject* __cdecl {factory}();')
        return edit(text, f'FUN_00a64900(s_sz06, {factory});',
                    f'NiStream::RegisterObjectLoader(s_sz06, {factory});')
    if path == QUATERNION:
        # A6E190 uses the same AA1070 allocator and A305B0 formatter as Point3.
        text = block(text, 'extern char* __cdecl NiSprintf(', '// Allocates a buffer',
                     '#include "fnv_native_viewer_strings.inl"\n\n')
        return block(text, '    unsigned int uiLen = strlen(pcPrefix) + 0x80;', '\n}',
                     '    return FormatViewerText(pcPrefix, 0x80, "%s: (w=%g,x=%g,y=%g,z=%g)", '
                     'm_fW, m_fX, m_fY, m_fZ);')
    if path == 'include/NiBlendQuaternionInterpolator.h':
        text = block(text, 'class NiQuadWords;', '// pdb: class NiBlendQuaternionInterpolator', '')
        text = edit(text, 'public:\n', '''public:
    static const NiRTTI ms_RTTI;
    NiBlendQuaternionInterpolator();
    const NiRTTI* GetRTTI() const override;
    bool IsQuaternionValueSupported() const override;
''')
        return block(text, '    void* CloneInterpolator(', '    NiQuaternion m_kQuaternionValue;', '''
    bool UpdateSingle(float, NiObjectNET*, NiQuaternion&);
    bool BlendValues(float, NiObjectNET*, NiQuaternion&);

''')
    if path != ROTATION:
        return text
    return rotation_methods(text)


def rotation_methods(text):
    check_functions(text, 'a554c0 a554e0 a55500 a55470 a55450 a55510 a55920 a55980 a55590 a555c0 a556b0')
    text = block(text, '#include "../../../../include/BSFadeNode.h"', 'inline NiQuaternion::NiQuaternion()',
                 '#include "fnv_win32_blend_rotation.inl"\n\n')
    text = edit(text, '    *(NiQuadWords*)this = *(const NiQuadWords*)&src;',
                '    m_fW = src.m_fW; m_fX = src.m_fX; m_fY = src.m_fY; m_fZ = src.m_fZ;')
    text = block(text, 'class NiBlendInterpolator__InterpArrayItem', '// @fnv 0x00a556b0', '')
    text = edit(text, 'void* pkInterpTarget', 'NiObjectNET* pkInterpTarget')
    text = edit(text, 'kItem.m_spControllerInterpolator', 'kItem.m_spControllerInterpolator.m_pObject', 2)
    text = edit(text, 'if (!GetUpdateTimeForItem(fUpdateTime, uc))', '''if (m_uFlags & 1)
                fUpdateTime = kItem.m_fLastEvaluationTime;
            if (fUpdateTime == INVALID_TIME)''')
    text = edit(text, '(NiObjectNET*)pkInterpTarget, (NiQuaternion&)kQuat', 'pkInterpTarget, kQuat')
    text = edit(text, 'kQuat = kQuat.Negate();', 'kQuat = kQuat * -1.f;')
    return block(text, '                kQuat = kQuat.ScaleFourComponents(', '                bModified = true;', '''                m_kQuaternionValue = kQuat * m_pkInterpArray[uc].m_fNormalizedWeight +
                                     m_kQuaternionValue * fTotalWeight;
                m_kQuaternionValue.MakeUnitLength();
''')
