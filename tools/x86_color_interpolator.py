"""Win32 color interpolation: 01096E14, PC sampler and registry owners."""
from x86_blend_loaders import ANIM, SDM, check_functions
from x86_color_data import IMAGE, INTERP, OWNER, CRT
from x86_doors import block, edit

KEY = ANIM + 'nicolorkey.cpp'
EXTRA = ANIM + 'nicolorextradatacontroller.cpp'
INSERT = 'src/staging/blk_00a20000_o2_noehsc_variant.cpp'
PARTICLE = 'src/gamebryo2.2/corelibs/niparticle/nipsyscolormodifier.cpp'
HEADER = '#include "fnv_win32_color_keys.h"\n'


def color_interpolator(text, path):
    if path == 'include/NiColorInterpolator.h':
        text = edit(text, '    virtual void LinkObject(NiStream&);\n', '')
        text = edit(text, '    virtual void GetInterpolatorTimeRange(float&, float&) const;\n', '')
        text = edit(text, '    bool Update(float, NiObjectNET*, NiColorA&);',
                    '    static const NiRTTI ms_RTTI;\n    explicit NiColorInterpolator(NiColorA pose);')
        return text + '\nNiObject* __cdecl NiColorInterpolator_CreateObject();\n'
    if path == SDM:
        text = edit(text, 'void NiColorInterpolator_CreateObject();', '')
        return '#include "NiColorInterpolator.h"\n' + edit(text, 'FUN_00a64900(s_sz24, NiColorInterpolator_CreateObject);',
            'NiStream::RegisterObjectLoader(s_sz24, NiColorInterpolator_CreateObject);')
    if path == INTERP:
        check_functions(text, 'a3bfb0 a3bd10 a3bd70 a487f0 a3bc60 a3bcb0 a3bce0 a3c130 a48990 '
                              'a489f0 a3bd80 a3bdc0 a3bef0 a3c0a0 a3c270 a3c1f0 a3c190')
        return ('#include "fnv_win32_color_interp.inl"\n\n'
                + text[text.index('unsigned NiColorInterpolator::ChannelType('):])
    if path == IMAGE:
        return block(text, 'namespace Real {\nstruct InterpolatorBase', 'struct SpawnedObject', '')
    if path == EXTRA:
        text = block(text, 'struct Interp9\n', '// @fnv 0x00a4fb30', '')
        text = block(text, '    void* mem = BSFadeNode::operator new(0x24);', '// @fnv 0x00a4fc90',
                     '''    auto* extra = static_cast<NiColorExtraData*>(m_spExtraData.m_pObject);
    return new NiColorInterpolator(reinterpret_cast<const NiColorA&>(extra->m_kColorA));
}

''')
        return edit(text, '&NiColorInterpolator_ms_RTTI', '&NiColorInterpolator::ms_RTTI')
    if path == PARTICLE:
        text = block(text, 'void __cdecl NiColorKey_GenInterp(', 'inline float Mx(', '')
        return HEADER + '#include "NiColorA.h"\n' + block(text, '        FnvColorAView cColor;', '        r = cColor;',
            '''        idx = 0;
        const auto sample = NiColorKey_GenInterp(t, keys, uiTypeBits, n, &idx, ucStride);
        FnvColorAView cColor{sample.r, sample.g, sample.b, sample.a};
''')
    if path == KEY:
        check_functions(text, 'a296c0')
        text = text[text.index('typedef void(__cdecl* InterpFn)'):]
        text = edit(text, 'extern double DAT_010241b0;', '#include <cfloat>')
        text = edit(text, 'fTime == DAT_010241b0', 'fTime == -FLT_MAX')
        text = edit(text, 'return *(const NiColorA*)(pkKeys + 4);', 'return ReadColor(pkKeys);')
        text = block(text, '    // The original temporary is initialized', '    float t =', '    NiColorA color;\n')
        return '#include "fnv_win32_color_sample.inl"\n' + text
    if path == CRT:
        for op, slot, old, new in (
            ('Interpolate', 19, 'InterpolateQuaternion', 'InterpolateLinearColor'),
            ('Interpolate', 23, 'SelectPayloadByThreshold', 'SelectPayloadByThreshold'),
            ('Interpolate', 17, 'SelectPayloadByThreshold', 'SelectPayloadByThreshold'),
            ('Insert', 19, 'Runtime_AllocateStorage_00a2a390', 'InsertLinearColor'),
            ('Insert', 23, 'Object_ProcessAndReturnValue_00a2d000', 'InsertStepColor'),
        ):
            if slot != 17:
                prefix = 'void ' if slot == 19 else 'void __cdecl '
                text = edit(text, prefix + old + '();\n', '', 2 if slot == 23 and op == 'Interpolate' else 1)
            binding = f'FnvKeys::registry.functions[FnvKeys::{op}][{slot}] = reinterpret_cast<FnvKeys::Callback>'
            text = edit(text, binding + f'(&{old});', binding + f'(&::{new});')
        return HEADER + text
    if path == INSERT:
        text = block(text, 'struct RotKeyQuat\n', 'struct ColorKeyValue\n', '')
        return block(text, 'namespace fnv_00a2d000 {', '// local form of NiQuaternion: 0x00a2d6c0', '')
    if path == OWNER:
        text = block(text, 'struct Quaternion {', 'float __cdecl NiInterpScalar_Linear(', '')
        text = block(text, 'struct FUN_00a2cf20_Payload\n', 'struct FUN_00a2d200_arg', '')
        return block(text, 'struct NiColorA_K {', 'struct RotationChannels {', '')
    return text
