"""Win32 accumulated blend, 01096784. Keep A574B0 independent of the animation factory."""
from x86_accum_math import ACCUM
from x86_blend_loaders import ANIM, SDM, check_functions
from x86_doors import block, edit


def accum_blend(text, path):
    if path == 'include/NiBlendAccumTransformInterpolator.h':
        return edit(text, '    virtual bool vf59(NiQuatTransform* value);', '''    static const NiRTTI ms_RTTI;
    NiBlendAccumTransformInterpolator();
    NiBlendAccumTransformInterpolator(bool managed, float threshold, unsigned char count);
    ~NiBlendAccumTransformInterpolator() override;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    bool UpdateTransform(float, NiObjectNET*, NiQuatTransform&) override;
    bool IsTransformValueSupported() const override { return true; }
    unsigned char AddInterpolatorItem(NiInterpolator*, float, char, float) override;
    void RemoveInterpolatorAt(unsigned char) override;
    bool GrowInterpolatorArray() override;
    virtual bool GetValue(NiQuatTransform* value);
    void CalculateValue(unsigned char, float, NiObjectNET*);
    bool BlendValues(float, NiObjectNET*, NiQuatTransform&);''')
    if path == SDM:
        factory = 'NiBlendAccumTransformInterpolator_CreateObject'
        text = edit(text, f'void {factory}();', f'NiObject* __cdecl {factory}();')
        return edit(text, f'FUN_00a64900(s_sz01, {factory});',
                    f'NiStream::RegisterObjectLoader(s_sz01, {factory});')
    if path == 'src/staging/blk_00a20000_o2.cpp':
        return block(text, 'namespace fnv_00a363b0 {', '// FUN_00a3a730 :', '')
    if path == ANIM + 'nitransformcontroller_o2_variant.cpp':
        text = block(text, 'extern int NiBlendAccumTransformInterpolator_ms_RTTI;', 'extern "C" void* g_011f36ec;', '')
        text = block(text, 'extern "C" void* __cdecl Object_DispatchCommandFour(', '// @fnv 0x00a36620', '')
        return block(text, '    void* obj;\n    if (bAccumulateAnimations', '#include <math.h>\nstruct Interp_00a36680',
                     '''    const auto count = static_cast<unsigned char>(ucArraySize);
    const bool managed = static_cast<unsigned char>(bManagerControlled) != 0;
    if (bAccumulateAnimations)
        return new NiBlendAccumTransformInterpolator(managed, fWeightThreshold, count);
    return new NiBlendTransformInterpolator(managed, fWeightThreshold, count);
}

''').replace('// @fnv 0x00a36620', '#include "NiBlendAccumTransformInterpolator.h"\n'
             '#include "NiBlendTransformInterpolator.h"\n// @fnv 0x00a36620')
    if path == ACCUM + '.inl':
        return block(text, '        m_kAccumulatedTransformValue.GetTransformScale(',
                     '        m_kAccumulatedTransformValue.SetScale(1.0f);', '''        auto& t = m_kAccumulatedTransformValue;
        t.m_kTranslate = t.y = t.z = t.qy = t.qz = t.qw = 0.f;
        t.m_kRotate = 1.f;
''').replace('m_kAccumulatedTransformValue.SetScale(1.0f);', 't.m_fScale = 1.f;')
    if path == ACCUM + '_decl_variant.cpp':
        check_functions(text, 'a393c0')
        return '// A393C0 now uses the typed accumulation array with its other methods.\n'
    if path != ACCUM + '.cpp':
        return text
    check_functions(text, 'a362f0 a397b0 a391c0 a39230 a39290 a394b0 a39700 a39720 a39780 a39ec0 '
                          'a3a450 a3a4f0 a3a580 a3a660 a3a6b0 a574b0 a39530 a392b0 a39f60 a39960')
    def section(begin, end):
        first = text.index(begin)
        return text[first:text.index(end, first)]

    # Keep the existing stream and playback implementations, but bind the
    # children to the real 24-byte array rather than the private InterpItem.
    parts = [
        section('#include "../../../../include/NiStream.h"', 'extern float DAT_0109696c;'),
        section('// Preserve the original inline value copies', '// @fnv 0x00a397b0'),
        '#include "fnv_win32_accum_blend.inl"\n',
        section('// @fnv 0x00a397b0', 'static_assert(offsetof(NiQuatTransform, m_kRotate)'),
        section('// @fnv 0x00a39720', '// @fnv 0x00a39780'),
        section('// @fnv 0x00a3a4f0', 'struct InterpItem\n'),
        section('void _fnv_CopyFilePath(', 'extern unsigned char DAT_01096968;'),
        section('static void RotateTranslation(', '__forceinline void SetTransformTranslationAndRotation('),
        section('// @fnv 0x00a39f60', 'struct Inner_00a6db50\n'),
    ]
    result = edit(''.join(parts), 'DAT_0109696c', 'INVALID_TIME')
    result = edit(result, 'reinterpret_cast<InterpItem*>(m_pkInterpArray)[m_ucSingleIdx].m_pkInterpolator',
                  'm_pkInterpArray[m_ucSingleIdx].m_spControllerInterpolator.m_pObject')
    result = edit(result, 'reinterpret_cast<InterpItem*>(self->m_pkInterpArray)[index].m_pkInterpolator',
                  'm_pkInterpArray[index].m_spControllerInterpolator.m_pObject')
    result = edit(result, 'void __fastcall NiBlendAccumTransformInterpolator_CalculateValue(NiBlendAccumTransformInterpolator* self, int,\n'
                          '                                       unsigned char index, float time, NiObjectNET* target)',
                  'void NiBlendAccumTransformInterpolator::CalculateValue(unsigned char index, float time, NiObjectNET* target)')
    return result.replace('self->', '')
