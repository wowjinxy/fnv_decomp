"""Win32 spline data and its independent cubic basis, PC 01099E54/01099F24."""
from x86_blend_loaders import ANIM, SDM, check_functions
from x86_blend_transform import STAGE
from x86_doors import block, edit

DATA = ANIM + 'nibsplinedata.cpp'
BASIS = ANIM + 'nibsplinebasisdata.cpp'
COMPUTE = 'src/unmapped/nibsplinebasis.cpp'
INTERP = ANIM + 'nibsplineinterpolator.cpp'


def spline_data(text, path):
    if path == SDM:
        for slot, name, old, factory in (
            ('12', 'NiBSplineBasisData', 'CreateNiSplineImpl', 'CreateNiBSplineBasisData'),
            ('13', 'NiBSplineData', 'NiBSplineData_CreateObject', 'NiBSplineData_CreateObject'),
        ):
            if f'static const char s_sz{slot}[] = "{name}";' not in text:
                raise ValueError('Review spline registration')
            text = edit(text, f'void {old}();', f'NiObject* __cdecl {factory}();')
            text = edit(text, f'FUN_00a64900(s_sz{slot}, {old});',
                        f'NiStream::RegisterObjectLoader(s_sz{slot}, {factory});')
        return text
    if path == 'include/NiBSplineData.h':
        return block(text, '    virtual void LoadBinary(', '    void CalculateSplineValue(', '''    static const NiRTTI ms_RTTI;
    NiBSplineData();
    ~NiBSplineData() override;
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;

    void CalculateSplineValue(float, float*, unsigned int, NiBSplineBasisData*, unsigned int);
''')
    if path == 'include/NiBSplineBasisData.h':
        text = edit(text, '    int m_iNumControlPoints;', '''    void Compute(float, int&, int&);
    int m_iNumControlPoints;''')
        text = edit(text, 'class NiBSplineBasis_float_3_;',
                    'template<> void BSplineBasis<float, 3>::Compute(float, int&, int&);')
        return block(text, '    virtual void LoadBinary(', '    BSplineBasis<float, 3> m_kBasisDegree3;', '''    static const NiRTTI ms_RTTI;
    NiBSplineBasisData();
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    BSplineBasis<float, 3>& GetBSplineBasis() { return m_kBasisDegree3; }

''')
    if path == BASIS:
        check_functions(text, 'a52c10 a52bb0 a52be0 a52af0 a52c90 a51ab0 a52b00 a52b60 a52c50 a54190')
        # Keep the unrelated color constructor and array method in this unit.
        return ('#include "fnv_win32_spline_basis.inl"\n\n' +
                text[text.index('extern int DAT_01099d3c;'):text.index('void* __cdecl Object_DispatchCommandFour(')] +
                text[text.index('extern int DAT_0109a2a4;'):])
    if path == INTERP:
        return edit(text, '''                void* p = &self->m_spBasisData.m_pObject->GetBSplineBasis();
                return *(int*)p;''', '''                return self->m_spBasisData.m_pObject->GetBSplineBasis().m_iNumControlPoints;''')
    if path == DATA:
        check_functions(text, 'a52870 a526b0 a52510 a51e50 a52950 a52a20 a52550')
        text = (text[:text.index('// Preserve the per-transfer')] + '#include "fnv_win32_spline_data.inl"\n\n' +
                text[text.index('// @fnv 0x00a526b0'):text.index('extern int DAT_01099e54;')] +
                text[text.index('// @fnv 0x00a52550'):])
        text = edit(text, 'NiBSplineBasis_float_3_&', 'auto&', 2)
        text = edit(text, '.weights[', '.m_afWeights[', 4)
        text = edit(text, 'int& iMin = (int&)fTime;', 'int iMin;')
        text = block(text, 'void __fastcall CalculateSplineValue(NiBSplineData* self, int,', '\n{',
                     '''void NiBSplineData::CalculateSplineValue(float fTime, float* afPos, unsigned int uiDimension,
                                        NiBSplineBasisData* pkBasisData, unsigned int uiControlPointOffset)''')
        return edit(text, '&self->m_pafControlPoints[', '&m_pafControlPoints[')
    # A52550: ECX = data, five stack arguments, including a basis pointer.
    # A526B0 is the distinct seven-argument compact control point reader.
    if path == ANIM + 'nibsplinecolorinterpolator.cpp':
        text = block(text, 'struct SplineCurveOperations\n', '// @fnv 0x00a51b10', '')
        return edit(text, '((SplineCurveOperations*)self->m_spData.m_pObject)->Evaluate(',
                    'self->m_spData.m_pObject->CalculateSplineValue(')
    if path == ANIM + 'nibsplinefloatinterpolator.cpp':
        text = block(text, 'void __fastcall EvaluateSpline(NiBSplineData*', '// @fnv 0x00a50ba0', '')
        return block(text, '        (((ThisCallStub*)self->m_spData.m_pObject)->*MemberCall<',
                     '            t, &self->m_fFloatValue,',
                     '        self->m_spData.m_pObject->CalculateSplineValue(\n')
    if path == ANIM + 'nibsplinepoint3interpolator.cpp':
        text = block(text, 'struct BSplineData\n', '// @fnv 0x00a50710', '')
        text = edit(text, 'reinterpret_cast<BSplineData*>(self->m_spData.m_pObject)->FUN_00a52550(',
                    'self->m_spData.m_pObject->CalculateSplineValue(')
        return edit(text, 'reinterpret_cast<int>(self->m_spBasisData.m_pObject), self->m_kPoint3CPHandle',
                    'self->m_spBasisData.m_pObject, self->m_kPoint3CPHandle')
    if path == ANIM + 'nibsplinetransforminterpolator.cpp':
        text = block(text, 'class BSplineDataCalls : public NiBSplineData', '// Samples translation,', '')
        return edit(text, 'static_cast<BSplineDataCalls*>(self->m_spData.m_pObject)->EvaluateSplineData(',
                    'self->m_spData.m_pObject->CalculateSplineValue(', 3)
    if path == ANIM + 'nibsplinedata_decls.h':
        return block(text, 'class NiBSplineBasis_float_3_', 'void* __cdecl _NiMalloc_', '')
    if path == COMPUTE:
        return compute(text)
    if path == STAGE + '.cpp':
        return block(text, 'extern int DAT_01099e54;', 'void* __cdecl NiMalloc(unsigned int);', '')
    if path == STAGE + '_noehsc_variant.cpp':
        text = edit(text, 'extern int DAT_01099e54;', '')
        return edit(text, 'void* __cdecl NiBSplineData_CreateObject();', '')
    return text


def compute(text):
    check_functions(text, 'a52500 a51e80')
    text = '#include "NiBSplineBasisData.h"\n#include <cstring>\n\n' + text[text.index('// @fnv 0x00a51e80'):]
    # A51E80 compares the bits, not floating equality (including signed zero).
    return block(text, 'void CubicSplineBasis::ComputeBasisWeights(', '    int iSpanCount = count - 3;', '''template<> void BSplineBasis<float, 3>::Compute(float time, int& start, int& end)
{
    const int count = m_iNumControlPoints;
    auto& first = m_iMinControlPoint;
    auto& last = m_iMaxControlPoint;
    float& weight0 = m_afWeights[0];
    float& weight1 = m_afWeights[1];
    float& weight2 = m_afWeights[2];
    float& weight3 = m_afWeights[3];
    if (std::memcmp(&time, &m_fLastTime, sizeof(float)) == 0)
    {
        start = first;
        end = last;
        return;
    }
    m_fLastTime = time;
''')
