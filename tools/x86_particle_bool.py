"""PC 010C0D2C / 010BEBBC: Boolean modifier controller and the active flag."""
from x86_doors import block, edit
from x86_particle_float import PARTICLE, STAGE, check_methods


DECL = '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    void Update(NiUpdateData&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    NiInterpolator* GetInterpolatorAtIndex(unsigned short) override;
    void SetInterpolatorForTarget(NiInterpolator*, unsigned short) override;
    NiBlendInterpolator* GetBlendInterpolator(unsigned short, bool, bool, float, unsigned char) override;
    bool ControlsTransform(NiInterpolator*, unsigned short) const override;
    virtual void GetValue(bool*) = 0;
    virtual void SetTargetValue(bool) = 0;'''


def particle_bool(text, path):
    if path == 'include/NiPSysModifierBoolCtlr.h':
        text = edit(text, '#include "StrArr.h"\n', '')
        return block(text, '    virtual void vf60(', '\n};', DECL)
    if path == PARTICLE + 'nipsysmodifierboolctlr_o2_variant.cpp':
        # C31260 is the implicit parent constructor (empty name, no modifier).
        check_methods(text, 'c31260 c32c70 c32d30 c32cb0')
        return '#include "fnv_win32_particle_bool.inl"\n'
    if path == PARTICLE + 'nipsysmodifieractivectlr.cpp':
        check_methods(text, 'c32b60 c32b80 c32bc0 c29d50 c29d40 c32be0 c29dd0 c29e00 c29d60 c29d80 c29d30 c32bf0')
        return '#include "fnv_win32_particle_active.inl"\n'
    if path == STAGE:
        text = block(text, 'namespace fnv_00c29d00 {', 'namespace fnv_00c2a050 {', '')
        # C32DF0 is a jump to C313A0, the inherited IsEqual method.
        return block(text, 'extern bool __cdecl IsEquivalentTo(int param1, int param2);',
                     '// @fnv 0x00c31b10', '')
    return text
