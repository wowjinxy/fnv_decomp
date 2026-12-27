"""Win32 light colors, dimmer, point attenuation and comparisons."""
import re

from x86_doors import block, edit


# 0050DE60 and 0050C350: same three floats in stream and clone order.
ATTENUATION = (('Constant', '0050c630', 'Projectile_GetSpreadLooking'),
               ('Linear', '0050c660', 'Sky_GetCurrentWeatherPct'),
               ('Quadratic', '0050c690', 'TESObjectWEAP_GetSpeed'))


def point_light(text, path):
    if path == 'include/NiPointLight.h':
        # Keep the virtual const override; the extra non-const overload
        # hid the actual call to NiLight::IsEqual at 00A7D730.
        text = edit(text, '    bool IsEqual(NiObject* object);\n', '')
        text = edit(text, '    bool IsEqual_00a7d730(NiObject* object);\n', '')
        text = edit(text, 'alignas(float) unsigned char storage[3 * sizeof(float)];',
                    'float m_afAttenuation[3];')
        text += '\nstatic_assert(offsetof(NiPointLight, m_afAttenuation) == 0xf0);\nstatic_assert(sizeof(NiPointLight) == 0xfc);\n'
        for i, (name, addr, _) in enumerate(ATTENUATION):
            text = edit(text, f'void FUN_{addr}(float value);',
                        f'float Get{name}Attenuation() const {{ return m_afAttenuation[{i}]; }}')
    elif path == 'src/gamebryo2.2/corelibs/nimain/nipointlight.cpp':
        text = block(text, 'bool NiPointLight::IsEqual_00a7d730(',
                     'extern const char* const g_011f5ec4_arg1;', '''bool NiPointLight::IsEqual(NiObject* object) const
{
    if (!NiLight::IsEqual(object))
        return false;
    const NiPointLight* other = static_cast<const NiPointLight*>(object);
    return m_afAttenuation[0] == other->m_afAttenuation[0] &&
           m_afAttenuation[1] == other->m_afAttenuation[1] &&
           m_afAttenuation[2] == other->m_afAttenuation[2];
}

''')
        text = edit(text, 'reinterpret_cast<float*>(clone->storage)', 'clone->m_afAttenuation', 6)
        text = edit(text, 'reinterpret_cast<float*>(storage)', 'm_afAttenuation', 12)
    elif path == 'src/gamebryo2.2/corelibs/nimain/nispotlight.cpp':
        text = edit(text, '((NiPointLight*)this)->IsEqual_00a7d730(pObject)',
                    'NiPointLight::IsEqual(pObject)')
    elif path == 'src/fallout_shared/teslight.cpp':
        for i, suffix in enumerate(('', ' + 4', ' + 8')):
            text = edit(text, f'*reinterpret_cast<float*>(storage{suffix})', f'm_afAttenuation[{i}]')
    elif path == 'src/fallout/interface/fopipboymanager.cpp':
        for name, addr, _ in ATTENUATION:
            text = edit(text, f'->FUN_{addr}(', f'->Set{name}Attenuation(', 2)
    elif path in ('src/fallout/interface/forenderedmenuracesex.cpp', 'src/staging/blk_00500000_od.cpp'):
        staged = path.startswith('src/staging/')
        receiver, arg = ('s', 'v') if staged else ('light', 'f')
        light = f'reinterpret_cast<::NiPointLight*>({receiver})'
        for name, addr, old in ATTENUATION:
            text = edit(text, f'    void FUN_{addr}(float {arg});\n', '')
            text = edit(text, f'{receiver}->FUN_{addr}(', f'{light}->Set{name}Attenuation(')
            if staged:
                text = edit(text, f'    float {old}();\n', '')
                text = edit(text, f's->{old}()', f'{light}->Get{name}Attenuation()')
        if staged:
            text = edit(text, '    float TESCombatStyle_GetDodgeDuringAttackMult();\n', '')
            text = edit(text, 'p1.Modelloader_GetReferencedThis()->TESCombatStyle_GetDodgeDuringAttackMult()',
                        'reinterpret_cast<::NiLight*>(p1.Modelloader_GetReferencedThis())->m_fDimmer')
        text = '#include "NiPointLight.h"\n' + text
    return text


def port_light_colors(text, path):
    text = point_light(text, path)
    if path == 'include/NiLight.h':
        return edit(text, '    NiLight();', '''    NiLight();
    void SetAmbientColor(const NiColor& value);
    void SetDiffuseColor(const NiColor& value);
    void SetSpecularColor(const NiColor& value);
    void SetDimmer(float value);''')
    if path == 'include/NiPointLight.h':
        # The inherited dimmer writes +C4, not the point attenuation fields.
        for declaration in ('SetDimmer(float fDimmer)', 'NiLight_SetDimmer(float fDimmer)',
                            'FUN_004bc2c0()'):
            text = edit(text, f'    void {declaration};\n', '')
        return text
    if path == 'src/gamebryo2.2/corelibs/nimain/ninode.cpp':
        return block(text, '#pragma optimize("", off)\n// Stores the dimmer',
                     'struct BSTempEffect;', '')
    if path == 'src/gamebryo2.2/corelibs/nimain/nilight.cpp':
        # 00A72160 invokes 00439090 three times, not a vector method.
        text = edit(text, 'bool NiLight::IsEqual(NiObject* pObject) const',
                    '#include "fnv_shade_rgb.h"\nbool NiLight::IsEqual(NiObject* pObject) const')
        for field in ('m_kAmb', 'm_kDiff', 'm_kSpec'):
            text = edit(text, f'reinterpret_cast<NiPoint3&>(const_cast<NiColor&>({field})).operator!='
                        f'(reinterpret_cast<const NiPoint3&>(light->{field}))',
                        f'FnvShadeRGB::Different({field}, light->{field})')
        return text + '\n#include "fnv_light_updates.inl"\n'
    if path == 'src/staging/blk_00c60000_o2.cpp':
        # 00C6FF7C: pass the address of white to slot +D4, not a setter.
        return '#include "NiColor.h"\nextern NiColor DAT_011a9b7c;\n' + edit(
            text, 'extern char DAT_011a9b7c;\n', '')

    def calls(source, receiver, target, counts, raw=False):
        # Limit edits to the audited receiver, not other methods named
        # SetEffectColor or other uses of the same local shell.
        for old, kind, n in zip(('NiLight_SetAmbientColor', 'SetEffectColor', 'FUN_0050dd50'),
                                ('Ambient', 'Diffuse', 'Specular'), counts):
            if not n:
                continue
            pattern = r'(?<!\w)' + re.escape(receiver + '->' + old + '(') + r'([^\n;]+)\);'
            def replace(m):
                arg = m[1]
                if not raw:
                    arg = f'FnvLightRGB({arg})'
                return f'reinterpret_cast<::NiLight*>({target})->Set{kind}Color({arg});'
            source, matched = re.subn(pattern, replace, source)
            if matched != n:
                raise ValueError(f'{path}: {receiver} {old} expected {n}, got {matched}')
        return source

    header = '#include "fnv_light_rgb.h"\n'
    # 0050DD20. Keep each caller's original smart pointer reads and fade math.
    if path == 'src/staging/blk_00500000_od.cpp':
        text = edit(text, '    void NiLight_SetDimmer(float fDimmer);\n', '')
        return edit(
            text, 'p1.Modelloader_GetReferencedThis()->NiLight_SetDimmer(',
            'reinterpret_cast<::NiLight*>(p1.Modelloader_GetReferencedThis())->SetDimmer(', 2)
    if path == 'src/staging/blk_009a0000_od.cpp':
        text = edit(text, 'm_kLight.Get()->SetFade(', 'reinterpret_cast<::NiLight*>(m_kLight.Get())->SetDimmer(')
    if path in ('src/fallout/ai/combat/projectile.cpp', 'src/staging/blk_009a0000_od.cpp'):
        return edit(text, '->NiLight_SetDimmer(', '->SetDimmer(')
    if path in ('src/fallout/interface/fopipboymanager.cpp', 'src/fallout/magic/lighteffect.cpp',
                'src/fallout/magic/magiclight.cpp', 'src/fallout_shared/sky/sun.cpp'):
        text = edit(text, '->NiLight_SetDimmer(', '->SetDimmer(', 3 if path.endswith('fopipboymanager.cpp') else 1)
    for suffix, receivers in (('/forenderedmenuracesex.cpp', ('light', 'PLIGHT')),
                              ('/lovetestermenu.cpp', ('light52',)),
                              ('/specialbookmenu.cpp', ('apTargetLight',))):
        if path.endswith(suffix):
            for receiver in receivers:
                text = edit(text, f'{receiver}->NiLight_SetDimmer(',
                            f'reinterpret_cast<::NiLight*>({receiver})->SetDimmer(')
    if path == 'src/fallout_shared/gridcell.cpp':
        # Preserve the order of the node / smart-pointer headers.
        text = block(text, 'struct C3\n', 'extern Setting g_011c75a4;', '#include "NiLight.h"\n\n')
        header = ''
        for kind in ('Ambient', 'Diffuse'):
            text = edit(text, f'spCameraVal->Set{kind}(&DAT_011a9b7c);',
                        f'reinterpret_cast<::NiLight*>(spCameraVal.operator->())->Set{kind}Color(DAT_011a9b7c);')
    elif path == 'src/fallout_shared/teslight.cpp':
        text = block(text, '// @fnv 0x0050dd50', '// @fnv 0x0050c820', '')
        text = edit(text, 'extern const Color DAT_011f4998;\n', '')
        header += 'extern NiColor DAT_011f4998;\n'
        for call, method, arg in (
                ('reinterpret_cast<AmbientLightColorAccess*>(lightSlot12)->SetAmbientColor(DAT_011f4998)',
                 'Ambient', 'DAT_011f4998'),
                ('lightSlot12->SetSpecularColor(reinterpret_cast<const NiPoint3&>(DAT_011f4998))',
                 'Specular', 'DAT_011f4998'),
                ('lightSlot12->SetSpecularColor(NiPoint3(radiusValueSlot21, radiusValueSlot21, radiusValueSlot21))',
                 'Specular', 'NiColor(radiusValueSlot21, radiusValueSlot21, radiusValueSlot21)'),
                ('lightSlot12->SetEffectColor(reinterpret_cast<const NiPoint3&>(tintSlot1))',
                 'Diffuse', 'FnvLightRGB(tintSlot1)')):
            text = edit(text, call, f'reinterpret_cast<::NiLight*>(lightSlot12)->Set{method}Color({arg})')
    elif path == 'src/fallout/ai/combat/vats.cpp':
        light = 'reinterpret_cast<LightTarget9c9*>(spVATSLight.operator->())->ShadowSceneLight_GetLight()'
        text = calls(text, light, light, (0, 0, 1))
        text = calls(text, f'((NiPointLight*){light})', light, (0, 1, 0))
    elif path == 'src/fallout/interface/fadermanager.cpp':
        return edit(text, 'apTargetLight->SetAmbientColor(', 'apTargetLight->NiLight::SetAmbientColor(')
    elif path == 'src/fallout/interface/fopipboymanager.cpp':
        for light in ('light', 'plight'):
            text = calls(text, f'((PipboyLightMethods*){light})', light, (1, 0, 0))
            text = calls(text, light, light, (0, int(light == 'light'), 1))
    elif path == 'src/fallout/interface/forenderedmenuracesex.cpp':
        text = calls(text, 'm_pController', 'm_pController.operator->()', (0, 1, 0))
        text = calls(text, 'light', 'light', (1, 1, 1))
        text = calls(text, 'PLIGHT', 'PLIGHT', (0, 1, 1))
    elif path == 'src/fallout/interface/menus/lovetestermenu.cpp':
        text = calls(text, 'light52', 'light52', (0, 1, 1))
    elif path == 'src/fallout/interface/menus/specialbookmenu.cpp':
        text = calls(text, 'apTargetLight', 'apTargetLight', (0, 1, 1))
    elif path == 'src/fallout/magic/lighteffect.cpp':
        text = calls(text, 'this->spPointLight', 'this->spPointLight.operator->()', (0, 1, 1))
    elif path == 'src/fallout/magic/magiclight.cpp':
        text = calls(text, 'reinterpret_cast<NiPointLight*>(m_go.operator unsigned int())',
                     'm_go.operator unsigned int()', (0, 1, 0))
        text = calls(text, '((NiPointLight*)m_pMenuLight)', '(NiPointLight*)m_pMenuLight', (0, 1, 1))
        for arg in ('color', 'kDiffuseColor', 'kAttenuation'):
            text = edit(text, f'FnvLightRGB(reinterpret_cast<const NiPoint3&>({arg}))',
                        f'FnvLightRGB({arg})')
    elif path == 'src/fallout_shared/sky/sun.cpp':
        for name, kind, n in [('SetAmbientColor', 'Ambient', 4), ('SetEffectColor', 'Diffuse', 4),
                              ('FUN_0050dd50', 'Specular', 3)]:
            old = 'NiDirectionalLight' if kind == 'Ambient' else 'NiPointLight'
            receiver = r'\(\(const NP&\)(?:\(\(Sun\*\)this\)->)?spLight\)\.Modelloader_GetReferencedThis\(\)'
            pattern = r'\(\(' + old + r'\*\)(' + receiver + r')\)\s*->' + name + r'\(([^;\n]+)\);'
            def replace(match):
                arg = match[2].replace('(const NiPoint3&)DAT_011a9b7c', 'DAT_011a9b7c')
                arg = arg.replace('*(const NiPoint3*)', '*(const NiColor*)')
                return f'reinterpret_cast<::NiLight*>({match[1]})->Set{kind}Color({arg});'
            text, matched = re.subn(pattern, replace, text)
            if matched != n:
                raise ValueError(f'unexpected sun {kind} calls: {matched}')
    elif path == 'src/fallout_shared/tesobjectcell_rtti_variant.cpp':
        light = 'pkLightPtrCur->Modelloader_GetReferencedThis()'
        text = calls(text, light, light, (0, 1, 0), raw=True)
    elif path == 'src/gamebryo2.2/corelibs/nianimation/nilightcolorcontroller.cpp':
        text = edit(text, 'void __cdecl NiLight_SetAmbientColor();\n', '')
        prefix = '((void(__thiscall*)(NiLight*, const NiPoint3&))NiLight_SetAmbientColor)(pOutput, '
        text = edit(text, prefix + 'kClampedValues);', 'pOutput->SetAmbientColor(FnvLightRGB(kClampedValues));')
        text = edit(text, prefix + '(const NiPoint3&)DAT_011f4998);', 'pOutput->SetAmbientColor(DAT_011f4998);')
        text = edit(text, 'pOutput->SetEffectColor(DAT_011f4998);', 'pOutput->SetDiffuseColor(DAT_011f4998);')
        text = edit(text, 'pOutput->SetEffectColor((const NiColor&)kClampedValues);',
                    'pOutput->SetDiffuseColor(FnvLightRGB(kClampedValues));')
    else:
        return text
    return header + text
