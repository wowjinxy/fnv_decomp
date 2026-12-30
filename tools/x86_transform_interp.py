"""Win32 keyed transform loaders. Both share the base's channel layout."""
from x86_blend_loaders import ANIM, SDM, check_functions
from x86_doors import block, edit
from x86_key_channels import channel_methods
from x86_transform_data import INTERP, POINTERS

ACCUM = ANIM + 'bsrotaccumtransfinterpolator.cpp'
HEADER = '#include "NiTransformInterpolator.h"\n'


def transform_interp(text, path):
    if path == SDM:
        for slot, name in ((58, 'NiTransformInterpolator_CreateObject'),
                           (65, 'CreateRotAccumTransfInterpolator')):
            text = edit(text, f'void {name}();', '')
            text = edit(text, f'FUN_00a64900(s_sz{slot}, {name});',
                        f'NiStream::RegisterObjectLoader(s_sz{slot}, {name});')
        return '#include "BSRotAccumTransfInterpolator.h"\n' + text
    if path == 'include/NiTransformInterpolator.h':
        # Slot 20 at A43330 is inherited. Slot 35 is the actual update.
        text = edit(text, '    virtual void LinkObject(NiStream&);\n', '')
        text = edit(text, '    void CopyMemberData(int);', '''    static const NiRTTI ms_RTTI;
    void SetTransformData(NiTransformData*);''')
        return text + '\nNiObject* __cdecl NiTransformInterpolator_CreateObject();\n'
    if path == 'include/BSRotAccumTransfInterpolator.h':
        text = block(text, '    void __vslot_0();', '    NiQuaternion PrevKeyRot;', '''    static const NiRTTI ms_RTTI;
    BSRotAccumTransfInterpolator();

''')
        return text + '\nNiObject* __cdecl CreateRotAccumTransfInterpolator();\n'
    if path == INTERP:
        check_functions(text, 'a3fae0 a3fdb0 a40410 a3f570 a3f600 a3f650 a3f990 a3fad0 a3fd10 '
                        'a3f5b0 a3f6a0 a3f6f0 a3f9e0 a40460 a3f930 a3fa30 a3fb20 a404b0 a3f720 '
                        'a3f870 a3f8d0 a3f8a0 a40360 a403f0 a3f7b0 a3ffd0')
        # The other native units also use this unit's 00439090.
        first = text.index('__declspec(noinline) bool NiPoint3::operator!=')
        neq = text[first:text.index('\n}', first) + 2]
        return (POINTERS + HEADER + '#include "fnv_win32_transform_interp.inl"\n' +
                neq + '\n' + channel_methods('NiTransformInterpolator'))
    if path == ACCUM:
        check_functions(text, 'a43ab0 a43e40 a43e90 a43ac0 a43a70 a43a80 a43a90 a43aa0 a43b00 a43df0')
        return POINTERS + '#include "fnv_win32_accum_interp.inl"\n'
    if path == 'src/fallout_shared/bgscamerashot.cpp':  # 0058C79E
        text = edit(text, 'extern int DAT_011f3e50;', '')
        return HEADER + edit(text, '&DAT_011f3e50', 'const_cast<NiRTTI*>(&NiTransformInterpolator::ms_RTTI)')
    if path == ANIM + 'nioldanimationconverter.cpp':  # 00A425B6, 00A42680
        text = edit(text, 'extern LcRTTI DAT_011f3e50;', '')
        return HEADER + edit(text, '&DAT_011f3e50',
                             'reinterpret_cast<const LcRTTI*>(&NiTransformInterpolator::ms_RTTI)', 2)
    if path == ANIM + 'nitransformcontroller_o2_variant.cpp':  # 00A365A4
        text = edit(text, 'extern const A36590RTTI g_kA36590NodeRTTI;', '')
        return edit(text, '&g_kA36590NodeRTTI',
                    'reinterpret_cast<const A36590RTTI*>(&NiTransformInterpolator::ms_RTTI)')
    return text
