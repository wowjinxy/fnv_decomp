"""Typed Win32 routes to the PC light color and dimmer setters."""
import re

from x86_doors import block, edit


def port_light_colors(text, path):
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
        text = edit(text, 'void NiLight_SetDimmer(float fDimmer);', '')
        return '#include "NiLight.h"\n' + edit(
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
