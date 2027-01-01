"""Win32: the 18 C32D80 callers construct float modifier controllers, not scene nodes."""
import re

from x86_doors import block, edit
from x86_particle_loaders import FACTORIES, PARTICLE, target, unit

# PC factory, RTTI, concrete table, target type, byte offset, routines in
# this controller's source. The last column also covers folded accessors.
ROWS = (
    ('00c30790', '012027b8', '010c06e4', 'Air', 0x58, 'c307c0 c307d0 c30880 c306f0 c307e0 c30830 c29e80 c29f80 c2b450 c2b8a0 c2a190'),
    ('00c30600', '012027b0', '010c05e4', 'Air', 0x5c, 'c30630 c30640 c30650 c306a0 c30740'),
    ('00c2f3a0', '012027a0', '010c03cc', 'Air', 0x64, 'c2f490'),
    ('00c2b970', '01202758', '010bfc54', 'Emitter', 0x20, 'c2a1b0 c2b9a0 c2b9b0 c2ba10 c2b9c0'),
    ('00c2b870', '01202750', '010bfb54', 'Emitter', 0x24, 'c2b8b0 c2a0b0 c2b8c0 c2b920 c2b8d0'),
    ('00c2b720', '01202748', '010bfa54', 'Emitter', 0x40, 'c2b750 c2b760 c2b770 c2b820 c2b780'),
    ('00c2b620', '01202740', '010bf954', 'Emitter', 0x48, 'c2b650 c2b660 c2b670 c2b6d0 c2b680'),
    ('00c2b520', '01202738', '010bf854', 'Emitter', 0x28, 'c2b550 c2b560 c2b5d0 c2b570 c2b580'),
    ('00c2b420', '01202730', '010bf754', 'Emitter', 0x2c, 'c2b460 c2b470 c2a8b0 c2b4d0 c2b480'),
    ('00c2b330', '01202728', '010bf654', 'Emitter', 0x18, 'c2b360 c2b370 c29fa0 c2b3d0 c2b380'),
    ('00c2b200', '01202720', '010bf554', 'Field', 0x20, 'c2b230 c2b290 c2b240 c2b2e0'),
    ('00c2b110', '01202718', '010bf454', 'Field', 0x1c, 'c29ea0 c2b140 c2b150 c2b1b0 c2b160'),
    ('00c2b010', '01202710', '010bf354', 'Field', 0x28, 'c2b040 c2b050 c2b0c0 c2b070'),
    ('00c2a870', '01202700', '010bf1ac', 'Gravity', 0x2c, 'c2a8a0 c2a910 c2a960 c2a8c0'),
    ('00c2a160', '012026f0', '010befbc', 'Rotation', 0x20, 'c2a1a0 c2a210 c2a260 c2a1c0'),
    ('00c2a050', '012026e8', '010beebc', 'Rotation', 0x24, 'c2a080 c2a0c0 c2a110'),
    ('00c29f50', '012026e0', '010bedbc', 'Rotation', 0x18, 'c29f90 c2a000 c29fb0'),
    ('00c29e50', '012026d8', '010becbc', 'Rotation', 0x1c, 'c29e90 c32d80 c29f00 c29eb0 c32da0'),
)
LOADERS = {a: (cls, name, unit(stem)) for a, cls, name, _, stem in FACTORIES}
CHILDREN = {unit(LOADERS[a][0].lower()): (a, kind, offset, methods)
            for a, _, _, kind, offset, methods in ROWS}
BASE = PARTICLE + 'nipsysmodifierfloatctlr.cpp'
STAGE = unit('blk_00c20000_o2')
SPREAD = unit('nipsysagedeathmodifier')


BASE_DECL = '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    void Update(NiUpdateData&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    NiInterpolator* GetInterpolatorAtIndex(unsigned short) override;
    void SetInterpolatorForTarget(NiInterpolator*, unsigned short) override;
    NiBlendInterpolator* GetBlendInterpolator(unsigned short, bool, bool, float, unsigned char) override;
    bool ControlsTransform(NiInterpolator*, unsigned short) const override;
    // 010C0E44 + F0/F4 both point at EC60FA (__purecall).
    virtual void GetValue(float*) = 0;
    virtual void SetTargetVal61(float) = 0;
protected:
    bool AcceptsModifier(NiObjectNET*, const NiRTTI&) const;
'''


def controller(address, kind, offset):
    cls, name, _ = LOADERS[address]
    prefix, _, fn = target(address, name).rpartition('::')
    template = f'''#include "fnv_win32_particle_float.h"

class {cls} final : public NiPSysModifierFloatCtlr
{{
public:
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override {{ return &ms_RTTI; }}
    NiObject* MakeClone(CloningProcess& process) override
    {{
        auto* copy = FnvParticleFloat::Create<{cls}>();
        CopyMemberData(copy, process);
        return copy;
    }}
    bool TargetIsRequired(NiObjectNET* obj) const override
    {{
        return AcceptsModifier(obj, FnvParticleFloat::{kind}());
    }}
    void GetViewerStrings(NiViewerStringsArray* strings) override
    {{
        NiPSysModifierFloatCtlr::GetViewerStrings(strings);
        AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    }}
    void GetValue(float* out) override {{ *out = FnvParticleFloat::Read<{offset:#x}>(m_pkModifier); }}
    void SetTargetVal61(float value) override
    {{
        FnvParticleFloat::Write<{offset:#x}>(m_pkModifier, value);
    }}
}};
const NiRTTI {cls}::ms_RTTI("{cls}", &NiPSysModifierFloatCtlr::ms_RTTI);

'''
    write = f'FnvParticleFloat::Write<{offset:#x}>(m_pkModifier, value);'
    if kind == 'Air':
        template = edit(template, write, write.replace(', value);', ', FnvParticleFloat::Clamp(value));'))
    elif cls == 'NiPSysFieldMaxDistanceCtlr':
        template = edit(template, write, write + '\n        FnvParticleFloat::Write<0x2c>(m_pkModifier, value * value);')
    factory = f'// @fnv 0x{address}\nNiObject* __cdecl {fn}() {{ return FnvParticleFloat::Create<{cls}>(); }}\n'
    if prefix:
        factory = 'namespace ' + prefix + ' {\n' + factory + '}\n'
    return template + factory


def check_methods(text, methods):
    if re.findall(r'^// @fnv 0x00([0-9a-f]{6})', text, re.M) != methods.split():
        raise ValueError('Review particle controller entry points: ' + methods)


def retire_local_views(text, path):
    if path == SPREAD:
        text = block(text, 'extern "C" const void* g_012027a0;', '// No shared NiPSysAgeDeathModifier', '')
        text = block(text, 'struct FUN_00c32d80\n', 'void __cdecl FUN_00c319e0();', '')
        # Keep these two global data owners; other units refer to them.
        return block(text, '// @fnv 0x00c2f3f0', 'void __cdecl FUN_00c31670();', '')
    for a, _, table, *_ in ROWS:
        _, name, owner = LOADERS[a]
        if owner != path:
            continue
        start = text.index('// @fnv 0x' + a + '\n')
        end = text.index('\n}', start) + 2
        body = text[start:end]
        if name + '()' not in body or 'NiMemObject::operator new(' not in body:
            raise ValueError('Unexpected loader at ' + a)
        if a == '00c29e50':
            start = text.index('class C29E50Base\n')
        else:
            if '->FUN_00c32d80();' not in body or 'DAT_' + table not in body:
                raise ValueError('Unexpected particle table at ' + a)
        text = text[:start] + '// Factory now owned by ' + LOADERS[a][0] + '.\n' + text[end:]
    # C2A090 is now the compiler's deleting destructor on the concrete types.
    text = block(text, 'struct Host\n{\n    void UpdateFields_00c312a0();', 'extern int DAT_010bf354;', '')
    head, tail = text.split('struct Host_refobj\n')
    if tail.count('// @fnv') != 1 or '// @fnv 0x00c312a0' not in tail or not tail.rstrip().endswith('((Host_base*)this)->FUN_00a6d290();\n}'):
        raise ValueError('Review modifier destructor and following entries')
    return head


def particle_float(text, path):
    if path in CHILDREN:
        args = CHILDREN[path]
        check_methods(text, args[-1])
        return controller(*args[:3])
    if path == PARTICLE + 'nipsysmodifierctlr.cpp':
        # C314A0 is emitted by the compiler, including the owned members.
        return block(text, 'extern int DAT_010c08ac;', 'static_assert(offsetof(NiPSysModifierCtlr, m_kModifierName)', '')
    if path == PARTICLE + 'nipsysmodifieractivectlr.cpp':
        # C32DE0 only forwards to the common modifier copy (C312F0).
        return block(text, '// @fnv 0x00c32de0', 'void __fastcall NiPSysModifierCtlr_NiPSysModifierCtlr(void*);', '')
    if path in (STAGE, SPREAD):
        return retire_local_views(text, path)
    if path == BASE:
        check_methods(text, 'c32e10 c32e00 c32f60 c32e90 c32ee0 a44cd0')
        return '#include "fnv_win32_particle_float.inl"\n'
    if path == 'include/NiPSysModifierFloatCtlr.h':
        return block(text, '    virtual void LinkObject(', '\n};', BASE_DECL)
    if path == 'include/NiPSysAirFieldAirFrictionCtlr.h':
        return '#pragma once\nclass NiPSysAirFieldAirFrictionCtlr;\n'
    if path == 'include/BSFadeNode.h':
        return edit(text, '    void* FUN_00c32d80();\n', '')
    return text
