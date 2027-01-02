"""Win32 material methods and verified receiver sites, after scene lookups."""
import re

from x86_doors import block, edit


def material_header(text):
    text = edit(text, '#include "NiProperty.h"', '#include "NiProperty.h"\n#include "NiColor.h"')
    text = edit(text, '    NiMaterialProperty();', '''    NiMaterialProperty();
    void SetChanged(int);
    void SetEmittance(const NiColor& color);
    void SetShine(float value);
    float GetShine() const;
    void SetAlpha(float value);
    float GetAlpha() const;''')
    text = block(text, '    int m_spec;', '    int m_external_emit;', '    NiColor m_spec;\n    NiColor m_emit;\n')
    text = edit(text, '    int m_external_emit;', '    NiColor* m_external_emit;')
    for name in ('m_fAlpha', 'm_fShine', 'm_fEmitMult'):
        text = edit(text, '    int ' + name + ';', '    float ' + name + ';')
    text = edit(text, '    int m_pvRendererData;', '    void* m_pvRendererData;')
    text = edit(text, '    virtual void LoadBinary(NiStream& stream);', '''    ~NiMaterialProperty() override;
    enum NiProperty::Type GetType() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void CopyMaterialMembers(NiMaterialProperty*, CloningProcess&);
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;''')
    return edit(text, '    int m_uiRevID;', '    unsigned int m_uiRevID;')


def port_material(text, path):
    if path == 'include/NiMaterialProperty.h':
        return material_header(text)

    header = '#include "NiMaterialProperty.h"\n'
    if path == 'src/staging/blk_00640000_od.cpp':
        return block(text, 'struct DecalStub\n', 'struct FUN_00657880_class\n', '')
    if path == 'src/fallout_shared/tempeffects/bstempeffectsimpledecal.cpp':
        text = block(text, '// The shared material declaration lacks', '// @fnv 0x0068c890', '')
        text = block(text, 'struct DecalEffect\n', 'struct DecalTarget\n', '')
        text = edit(text, '    DecalEffect* FUN_00a59d30(void* texture);\n', '')
        text = edit(text, 'DecalEffect*', '::NiMaterialProperty*', 3)
        text = edit(text, 'pEffect->FUN_00598040()', 'pEffect->GetAlpha()')
        text = edit(text, 'pEffect->NiMaterialProperty_SetAlpha(', 'pEffect->SetAlpha(')
        # 0068BF35 targets shine, not the decal fade operation.
        text = edit(text, '    void setAlpha(float);\n', '')
        text = edit(text, 'l->setAlpha(fSpecular);', 'reinterpret_cast<::NiMaterialProperty*>(l)->SetShine(fSpecular);')
    elif path in ('src/fallout/interface/menus/racesexmenu.cpp', 'src/fallout_shared/facegen/bsfacegenmanager.cpp'):
        face = path.endswith('/bsfacegenmanager.cpp')
        obj = 'pmatprop' if face else 'pkAlphaData'
        cast = f'reinterpret_cast<::NiMaterialProperty*>({obj})'
        before = '((CellLightingTemplate*)pmatprop)' if face else obj
        text = edit(text, before + '->TESCombatStyle_GetWeaponMinRangeMult()', cast + '->GetShine()')
        before = '((LightPropHelper*)pmatprop)' if face else obj
        text = edit(text, before + '->NiMaterialProperty_SetShine(', cast + '->SetShine(')
        text = edit(text, '    float TESCombatStyle_GetWeaponMinRangeMult();\n', '')
        text = edit(text, '    void NiMaterialProperty_SetShine(float' + ('' if face else ' c') + ');\n', '')
    elif path in ('src/fallout/interface/fopipboymanager.cpp', 'src/fallout/interface/menus/loadingmenu.cpp'):
        if path.endswith('/fopipboymanager.cpp'):
            text = edit(text, 'pProperty->NiMaterialProperty_SetAlpha(', 'static_cast<::NiMaterialProperty*>(pProperty)->SetAlpha(')
        text = edit(text, 'property->NiMaterialProperty_SetAlpha(', 'static_cast<::NiMaterialProperty*>(property)->SetAlpha(')
    elif path == 'src/fallout/interface/forenderedmenu.cpp':
        text = edit(text, 'material->NiMaterialProperty_SetEmittance(&DAT_011f4998);',
                    'static_cast<::NiMaterialProperty*>(material)->SetEmittance(DAT_011f4998);')
    elif path == 'src/fallout_shared/gridcell.cpp':
        text = block(text, 'namespace fnv_004bc450 {', 'class _Dummy_004bc4a0\n', '')
        text = block(text, 'struct FUN_004bc480_shell\n', 'struct bhkWorld;\n', '')
        text = edit(text, 'pMat8->SetEmit(&DAT_011a9b7c);',
                    'reinterpret_cast<::NiMaterialProperty*>(pMat8)->SetEmittance(DAT_011a9b7c);')
    elif path == 'src/fallout_shared/pathfinding/navmeshobstaclemanager.cpp':
        text = edit(text, 'p->NiMaterialProperty_SetEmittance(&NiColor(',
                    'reinterpret_cast<::NiMaterialProperty*>(p.operator->())->SetEmittance(NiColor(')
        text = edit(text, 'p->NiMaterialProperty_SetAlpha(',
                    'reinterpret_cast<::NiMaterialProperty*>(p.operator->())->SetAlpha(')
    elif path == 'src/fallout_shared/pathfinding/pathinglosmap.cpp':
        text = edit(text, 'spB->NiMaterialProperty_SetEmittance((const NiColor*)&NiPoint3(',
                    'spB->SetEmittance(NiColor(')
        return edit(text, 'spB->NiMaterialProperty_SetAlpha(', 'spB->SetAlpha(')
    elif path == 'src/fallout_shared/speedtree/bstreemanager.cpp':
        text = edit(text, '((NiProperty*)(unsigned int)(NiProperty*)*(NiPointer<NiProperty>*)(_FUN_00664840(1) + 8))->NiMaterialProperty_SetEmittance(&col);',
                    'static_cast<::NiMaterialProperty*>((NiProperty*)*(NiPointer<NiProperty>*)(_FUN_00664840(1) + 8))->SetEmittance(col);')
        text = edit(text, 'm_spMat->SetEmittance(', 'reinterpret_cast<::NiMaterialProperty*>(m_spMat.operator->())->SetEmittance(')
    elif path == 'src/staging/blk_006a0000_od.cpp':
        expr = r'((?:m_[a-f0-9]+|asp(?:Line|Point)Alpha\[i\]|spAlpha)\.Modelloader_GetReferencedThis\(\))->NiMaterialProperty_SetAlpha\('
        text, count = re.subn(expr, r'reinterpret_cast<::NiMaterialProperty*>(\1)->SetAlpha(', text)
        if count != 25:
            raise ValueError('expected 25 debug alpha calls')
        for obj in ('aspLineAlpha[i]', 'aspPointAlpha[i]', 'spAlpha'):
            receiver = obj + '.Modelloader_GetReferencedThis()'
            text = edit(text, receiver + '->NiMaterialProperty_SetEmittance(&DAT_011a9b7c);',
                        f'reinterpret_cast<::NiMaterialProperty*>({receiver})->SetEmittance(DAT_011a9b7c);')
    elif path == 'src/fallout/interface/menus/creditsmenu.cpp':
        text = edit(text, 'pAlpha->NiMaterialProperty_SetEmittance(&DAT_011a9b7c);',
                    'reinterpret_cast<::NiMaterialProperty*>(pAlpha)->SetEmittance(DAT_011a9b7c);')
    elif path == 'src/fallout/misc/main.cpp':
        text = edit(text, 'p->NiMaterialProperty_SetEmittance((void*)&DAT_011a9b7c);',
                    'reinterpret_cast<::NiMaterialProperty*>(p)->SetEmittance(DAT_011a9b7c);')
    elif path == 'src/fallout/magic/magicprojectile.cpp':
        text = edit(text, 'pMaterial->NiMaterialProperty_SetEmittance(kZero_);',
                    'reinterpret_cast<::NiMaterialProperty*>(pMaterial)->SetEmittance(NiColor(kZero_.x, kZero_.y, kZero_.z));')
    elif path == 'src/staging/blk_00500000_od.cpp':
        text = edit(text, 'extern void* DAT_011f4998;\n', '')
        header += 'extern NiColor DAT_011f4998;\n'
        text = edit(text, 'local->NiMaterialProperty_SetEmittance(&DAT_011f4998);',
                    'reinterpret_cast<::NiMaterialProperty*>(local)->SetEmittance(DAT_011f4998);')
    else:
        return text

    for kind in ('char', 'int'):
        decl = f'extern {kind} DAT_011a9b7c;\n'
        if decl in text:
            text = edit(text, decl, '')
            header += 'extern NiColor DAT_011a9b7c;\n'
    return header + text
