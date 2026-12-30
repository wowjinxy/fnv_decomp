"""Win32 PC spline channels and scalar track loaders (0109AE8C/010997F4/01099B2C)."""
from x86_blend_loaders import ANIM, SDM, check_functions
from x86_blend_transform import STAGE
from x86_doors import block, edit
from x86_spline_copies import FLOAT, TRANSFORM, COLOR, COMP_COLOR
from x86_spline_data import INTERP

COMPACT = ANIM + 'nibsplinecompfloatinterpolator.cpp'
POINT = ANIM + 'nibsplinepoint3interpolator.cpp'
COMP_POINT = ANIM + 'nibsplinecomppoint3interpolator.cpp'

BASE_METHODS = '''    static const NiRTTI ms_RTTI;
    NiBSplineInterpolator(NiBSplineData* = nullptr, NiBSplineBasisData* = nullptr);
    void NiBSplineInterpolator_CopyMembers(NiBSplineInterpolator*, CloningProcess&);
    ~NiBSplineInterpolator() override;
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    bool IsEqual(NiObject*) const override;
    void GetInterpolatorTimeRange(float&, float&) const override;
    NiInterpolator* CloneForTimeRange(float, float) override;

    // PC vtable slots 55..63. The base has six pure virtual entries.
    virtual unsigned short GetChannelCount() const = 0;
    virtual unsigned GetControlPointCount(unsigned short) const;
    virtual unsigned GetDimension(unsigned short) const = 0;
    virtual unsigned GetDegree(unsigned short) const = 0;
    virtual bool GetChannelPosed(unsigned short) const = 0;
    virtual bool IsCompressed() const { return false; }
    virtual unsigned GetAllocatedSize(unsigned short) const;
    virtual unsigned GetControlPointHandle(unsigned short) const = 0;
    virtual void SetControlPointHandle(unsigned, unsigned short) = 0;

'''

FLOAT_METHODS = '''    NiBSplineFloatInterpolator(NiBSplineData* = nullptr, unsigned = 0xffff, NiBSplineBasisData* = nullptr);
    void CopyFloatMembers(NiBSplineFloatInterpolator*, CloningProcess&);
    bool IsFloatValueSupported() const override { return true; }
    unsigned short GetChannelCount() const override { return 1; }
    unsigned GetDimension(unsigned short c) const override { return c == 0 ? 1 : 0; }
    unsigned GetDegree(unsigned short c) const override { return c == 0 ? 3 : 0; }
    bool GetChannelPosed(unsigned short c) const override { return c == 0 && !GetControlPointCount(0); }
    unsigned GetControlPointHandle(unsigned short c) const override { return c == 0 ? m_kFloatCPHandle : 0xffff; }
    void SetControlPointHandle(unsigned h, unsigned short c) override { if (!c) m_kFloatCPHandle = h; }
'''

TRACK = '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    bool IsEqual(NiObject*) const override;
'''


def track_methods(channel, value):
    return TRACK + f'    bool Update{channel}(float, NiObjectNET*, {value}&) override;\n'


FLOAT_TRACK = track_methods('Float', 'float')
COLOR_TRACK = track_methods('ColorA', 'NiColorA')
POINT_TRACK = track_methods('Point3', 'NiPoint3')

TRANSFORM_CHANNELS = '''    unsigned short GetChannelCount() const override { return 3; }
    unsigned GetDimension(unsigned short) const override;
    unsigned GetDegree(unsigned short) const override;
    bool GetChannelPosed(unsigned short) const override;
    unsigned GetControlPointHandle(unsigned short) const override;
    void SetControlPointHandle(unsigned, unsigned short) override;
'''

COLOR_METHODS = '''    NiBSplineColorInterpolator(NiBSplineData* = nullptr, unsigned = 0xffff, NiBSplineBasisData* = nullptr);
    void CopyTo(NiBSplineColorInterpolator*, CloningProcess&);
    bool IsColorAValueSupported() const override { return true; }
    unsigned short GetChannelCount() const override { return 1; }
    unsigned GetDimension(unsigned short c) const override { return c == 0 ? 4 : 0; }
    unsigned GetDegree(unsigned short c) const override { return c == 0 ? 3 : 0; }
    bool GetChannelPosed(unsigned short c) const override { return c == 0 && !GetControlPointCount(0); }
    unsigned GetControlPointHandle(unsigned short c) const override { return c == 0 ? m_kColorACPHandle : 0xffff; }
    void SetControlPointHandle(unsigned h, unsigned short c) override { if (!c) m_kColorACPHandle = h; }
'''
POINT_METHODS = '''    NiBSplinePoint3Interpolator(NiBSplineData* = nullptr, unsigned = 0xffff, NiBSplineBasisData* = nullptr);
    void CopyPointMembers(NiBSplinePoint3Interpolator*, CloningProcess&);
    bool IsPoint3ValueSupported() const override { return true; }
    unsigned short GetChannelCount() const override { return 1; }
    unsigned GetDimension(unsigned short c) const override { return c == 0 ? 3 : 0; }
    unsigned GetDegree(unsigned short c) const override { return c == 0 ? 3 : 0; }
    bool GetChannelPosed(unsigned short c) const override { return c == 0 && !GetControlPointCount(0); }
    unsigned GetControlPointHandle(unsigned short c) const override { return c == 0 ? m_kPoint3CPHandle : 0xffff; }
    void SetControlPointHandle(unsigned h, unsigned short c) override { if (!c) m_kPoint3CPHandle = h; }
'''


def spline_interpolators(text, path):
    if path == SDM:
        for slot, name in [('14', 'NiBSplineColorInterpolator'), ('15', 'NiBSplineCompColorInterpolator'),
                           ('16', 'NiBSplineCompFloatInterpolator'), ('17', 'NiBSplineCompPoint3Interpolator'),
                           ('19', 'NiBSplineFloatInterpolator'), ('20', 'NiBSplinePoint3Interpolator')]:
            if f'static const char s_sz{slot}[] = "{name}";' not in text:
                raise ValueError('Check spline registration')
            old = {'15': 'CreateSplineCompColorInterpolator', '17': 'CreateComp4'}.get(slot, name + '_CreateObject')
            text = edit(text, f'void {old}();', f'NiObject* __cdecl {name}_CreateObject();')
            text = edit(text, f'FUN_00a64900(s_sz{slot}, {old});',
                        f'NiStream::RegisterObjectLoader(s_sz{slot}, {name}_CreateObject);')
        return text
    if path == 'include/NiBSplineInterpolator.h':
        return block(text, '    NiBSplineInterpolator();', '    float m_fStartTime;', BASE_METHODS)
    if path == 'include/NiBSplineFloatInterpolator.h':
        return block(text, '    virtual void LoadBinary', '    float m_fFloatValue;', FLOAT_TRACK + FLOAT_METHODS)
    if path == 'include/NiBSplineCompFloatInterpolator.h':
        return block(text, '    virtual void LoadBinary', '    float m_afCompScalars', FLOAT_TRACK + '''    NiBSplineCompFloatInterpolator();
    bool IsCompressed() const override { return true; }
''')
    if path == 'include/NiBSplineTransformInterpolator.h':
        # A50680 copies four words, not a transform: it belongs to Point3.
        return block(text, '    void CopyUnknownFields(', '    NiQuatTransform m_kTransformValue;', TRANSFORM_CHANNELS)
    if path == 'include/NiBSplinePoint3Interpolator.h':
        text = edit(text, '#include "NiColor.h"', '#include "NiPoint3.h"')
        return block(text, '    virtual void LoadBinary', ' m_kPoint3Value;', POINT_TRACK + POINT_METHODS + '    NiPoint3')
    if path == 'include/NiBSplineCompPoint3Interpolator.h':
        return block(text, '    virtual void LoadBinary', '};', POINT_TRACK + '''    NiBSplineCompPoint3Interpolator();
    bool IsCompressed() const override { return true; }
    float m_afCompScalars[2];
''')
    if path == POINT:
        check_functions(text, 'a50910 a50680 a506b0 a506f0 a50640 a50660 a50840 a506c0 a507e0 a50960 a50710 a50880 a508d0')
        return '#include "fnv_win32_spline_point.inl"\n'
    if path == COMP_POINT:
        check_functions(text, 'a51400 a51270 a51230 a51480 a51280 a51440 a51360 a513c0')
        return '#include "fnv_win32_spline_comp_point.inl"\n'
    if path == INTERP:
        check_functions(text, 'a58080 a57f70 a57e50 a581e0 a57d60 a57da0 a57e00 a57e90 a58160 a58200')
        return '#include "fnv_win32_spline_base.inl"\n'
    if path == FLOAT:
        check_functions(text, 'a50cd0 a50a20 a50a60 a50a80 a50b30 a50b70 a50b80 a50c20 a50d30 a50ba0 a50c70 a57f80')
        return '#include "fnv_win32_spline_float.inl"\n'
    if path == COMPACT:
        check_functions(text, 'a51660 a51520 a52d20 a509f0 a516e0 a514e0 a516a0 a51530 a515c0 a51620')
        return ('#include "fnv_win32_spline_comp_float.inl"\n\n' +
                text[text.index('struct FUN_00a52d20_shell'):text.index('// The unused fastcall register')])
    if path in (STAGE + '.cpp', STAGE + '_noehsc_variant.cpp'):
        text = block(text, 'extern int DAT_010997f4;', 'void __fastcall _Call_a5d3a0(', '')
        if path == STAGE + '.cpp':
            text = block(text, '#include "../../include/NiBSplineInterpolator.h"\nnamespace fnv_00a50aa0',
                         'struct FUN_00a57890_shell', '')
        return text
    if path == COLOR:
        check_functions(text, 'a51a20 a51aa0 a51c60 a50a40 a51bf0 a51ca0 a51d80 a50610 a50b10 a51a40 a51b10 a51cf0 a51a00 a51d30')
        return '#include "fnv_win32_spline_color.inl"\n'
    if path == COMP_COLOR:
        check_functions(text, 'a51210 a51770 a51a60 a51780 a51970 a51730 a51930 a519b0 a518f0 a517a0 a51890')
        return ('#include "fnv_win32_spline_comp_color.inl"\n\n' +
                text[text.index('static_assert(sizeof(NiBSplineInterpolator)'):text.index('void __fastcall FUN_00a57f80(')])
    if path == 'include/NiBSplineColorInterpolator.h':
        return block(text, '    unsigned int GetControlHandle(', '    NiColorA m_kColorAValue;', COLOR_TRACK + COLOR_METHODS)
    if path == 'include/NiBSplineCompColorInterpolator.h':
        return block(text, '    NiBSplineCompColorInterpolator();', '    union', COLOR_TRACK + '''    NiBSplineCompColorInterpolator();
    bool IsCompressed() const override { return true; }
''')
    if path == TRANSFORM:
        return transform_channels(text)
    return text


def transform_channels(text):
    check_functions(text, 'a50470 a4fde0 a4fe20 a4fe50 a4fe80 a50090 a50110 a50180 a501b0 a50070 a50200 a503e0 a50500 a57f20 a57fd0')
    text = text[:text.index('extern float g_fInitA;')]  # constructor and copy now in the base
    text = block(text, 'class InterpolatorCalls :', 'class BSplineTransformConstruction :', '')
    text = block(text, 'class BSplineBasisCalls :', 'class QuatTransformCalls :', '')
    for old, new in [('EqualBSplineFields(pkObject)', 'IsEqual(pkObject)'),
                     ('DestroyBSplineInterpolator()', '~NiBSplineInterpolator()'),
                     ('SaveBSplineFields(stream)', 'SaveBinary(stream)'),
                     ('AddBSplineViewerStrings(strings)', 'GetViewerStrings(strings)')]:
        text = edit(text, 'reinterpret_cast<BSplineInterpolatorCalls*>(self)->' + old,
                    'self->NiBSplineInterpolator::' + new)
    begin = text.index('// @fnv 0x00a4fde0')
    end = text.index('// @fnv 0x00a50110')
    channels = text[begin:end]
    for addr, signature in [
            ('a4fde0', 'unsigned GetDimension(unsigned short usChannel) const'),
            ('a4fe20', 'unsigned GetDegree(unsigned short usChannel) const'),
            ('a4fe50', 'unsigned GetControlPointHandle(unsigned short usChannel) const'),
            ('a4fe80', 'void SetControlPointHandle(unsigned kControlHandle, unsigned short usChannel)'),
            ('a50090', 'bool GetChannelPosed(unsigned short usChannel) const')]:
        result, params = signature.split(' ', 1)
        channels = block(channels, '// @fnv 0x00' + addr, '\n{',
                         f'// @fnv 0x00{addr}\n{result} NiBSplineTransformInterpolator::{params}')
    channels = edit(channels, 'extern double _DAT_010241b0;', '#include <cfloat>')
    channels = edit(channels, 'self->vf56(usChannel)', 'GetControlPointCount(usChannel)', 3)
    return text[:begin] + channels.replace('self->', '').replace('_DAT_010241b0', '(-FLT_MAX)') + text[end:]
