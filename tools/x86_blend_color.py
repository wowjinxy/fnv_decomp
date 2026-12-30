"""Win32 RGBA blend entry points and PC 011A9430 invalid color."""
from x86_doors import block, edit
from x86_blend_loaders import ANIM, SDM, check_functions

COLOR = ANIM + 'niblendcolorinterpolator.cpp'
COLOR_IO = 'src/gamebryo2.2/corelibs/nimain/nicolor.cpp'


def blend_color(text, path):
    if path == SDM:
        if 'static const char s_sz03[] = "NiBlendColorInterpolator";' not in text:
            raise ValueError('Review color registration')
        text = edit(text, 'void CreateBlendColorInterpolator();',
                    'NiObject* __cdecl CreateBlendColorInterpolator();')
        return edit(text, 'FUN_00a64900(s_sz03, CreateBlendColorInterpolator);',
                    'NiStream::RegisterObjectLoader(s_sz03, CreateBlendColorInterpolator);')
    if path == 'include/NiBlendColorInterpolator.h':
        text = edit(text, 'class ArraySource;\n', '')
        text = edit(text, 'public:\n', '''public:
    static const NiRTTI ms_RTTI;
    NiBlendColorInterpolator();
''')
        text = edit(text, 'virtual ~NiBlendColorInterpolator();', '~NiBlendColorInterpolator() override = default;')
        text = edit(text, '    bool UpdateBlend(float time, NiObjectNET* target, NiColorA* value);\n', '')
        text = edit(text, '    bool InterpolateValue(float time, NiObjectNET* target, NiColorA& value);\n', '')
        return block(text, '    void AppendTwoEntries(', '    NiColorA m_kColorValue;', '\n')
    if path == ANIM + 'nicolorextradatacontroller.cpp':
        text = block(text, 'struct Holder_00a55f80', '// @fnv 0x00a4fa70', '')
        text = block(text, '    void* p = BSFadeNode::operator new(0x44);', '\n}',
                     '    return new NiBlendColorInterpolator(static_cast<unsigned char>(bManagerControlled) != 0, '
                     'fWeightThreshold, static_cast<unsigned char>(ucArraySize));')
        return '#include "NiBlendColorInterpolator.h"\n' + text
    if path == ANIM + 'nicolorinterpolator.cpp':
        for suffix in '48c':
            text = edit(text, f'extern int DAT_011a943{suffix};\n', '', 2)
        text = block(text, '        *(unsigned int*)((char*)p + 0xc) = *(unsigned int*)&DAT_011a9430;',
                     '        *(unsigned int*)((char*)p + 0x1c) = 0;',
                     '        *reinterpret_cast<NiColorA*>(reinterpret_cast<char*>(p) + 0xc) = DAT_011a9430;\n')
        return text
    if path == COLOR:
        return color_methods(text)
    return text


def color_methods(text):
    check_functions(text, 'a56040 a56060 a55ff0 a55f80 a56070 a56460 a55fd0 a56090 '
                          'a56400 a56110 a564a0 a564d0 a561c0')
    text = block(text, '#include "../../../../include/BSFadeNode.h"', '// @fnv 0x00a56400',
                 '#include "fnv_win32_blend_color.inl"\n\n')
    text = edit(text, 'NiBlendColorInterpolator::InterpolateValue(', 'NiBlendColorInterpolator::UpdateColorA(')
    text = edit(text, 'UpdateBlend(fTime, pkInterpTarget, &kValue)', 'UpdateBlend(fTime, pkInterpTarget, kValue)')
    text = edit(text, 'extern float DAT_0109696c;', '')
    text = block(text, '    const int* piDefaultColor =', '    m_kColorValue = *kOut;', '    *kOut = DAT_011a9430;\n')
    text = block(text, 'bool __stdcall NiBlendInterpolator_IsEqual(', 'inline NiColorA NiColorA::operator*(', '')
    text = block(text, 'struct ColorInterpolatorPointer', 'inline bool NiBlendColorInterpolator::GetUpdateTimeForItem(', '')
    text = edit(text, 'kItem.m_spControllerInterpolator', 'kItem.m_spControllerInterpolator.m_pObject', 3)
    return edit(text, 'DAT_0109696c', 'INVALID_TIME', 2)
