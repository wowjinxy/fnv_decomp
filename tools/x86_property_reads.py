"""Win32 native callers of the attached-property search at 00A59D30."""

import re

from x86_doors import edit


def casino_shaders(text, caravan):
    # Every lookup is observable (virtual GetType on each list entry).
    # Match only complete, audited expressions; do not rewrite unrelated
    # Type() calls or remove any of the four property reads.
    if caravan:
        groups = [
            ('pCardNode', 'FUN_00a59d30', 'Property', 8),
            ('object5', 'GetProperty', 'ShaderProperty', 2),
            ('node', 'GetProperty', 'Shader', 2),
            ('i', 'FUN_00a59d30', 'CardShader', 1),
            ('objFoundX', 'FUN_00a59d30', 'CardShader', 1),
            ('reinterpret_cast<R74Node*>(sel)', 'FUN_00a59d30', 'R74SelectableV', 1),
        ]
    else:
        groups = [('node9', 'FUN_00a59d30', 'ReelProperty', 8),
                  ('node', 'GetProperty', 'fnv_007c4d70::ReelProperty', 6)]
    for receiver, method, result, count in groups:
        read = re.escape(f'{receiver}->{method}(3)')
        query = read + r'->' + ('FUN_00441110' if caravan or receiver == 'node9' else 'Type') + r'\(\)'
        condition = query + r'\s*>=\s*8\s*&&\s*' + query + r'\s*<=\s*12'
        valid = r'\(' + condition + r'\)'
        if receiver == 'node9':
            valid = r'\(' + valid + r'\s*\?\s*1\s*:\s*0\)'
        empty = read + r'\s*==\s*0' if receiver.startswith('reinterpret_cast') else '!' + read
        pattern = (r'\(' + empty + r'\s*\?\s*(?:0|false)\s*:\s*' + valid +
                   r'\)\s*\?\s*' + read + r'\s*:\s*0\b')
        arg = 'sel' if receiver.startswith('reinterpret_cast') else receiver
        text, matched = re.subn(pattern, f'reinterpret_cast<{result}*>(FnvMenuShade({arg}))', text)
        if matched != count:
            raise ValueError(f'{receiver}: expected {count} menu shader checks, got {matched}')
    return '#include "fnv_menu_shade.h"\n' + text


def property_ids(text, path):
    # The PC passes an integer in the argument slot, not an address.
    # Preserve the local result view and the receiver's original evaluation.
    def read(receiver, result, kind='Shade', count=1):
        key = f'Ni{kind}Property_GetType()'
        return edit(text, f'{receiver}->FUN_00a59d30({key})',
                    f'reinterpret_cast<{result}*>(reinterpret_cast<::NiAVObject*>({receiver})->GetProperty(::{key}))',
                    count)

    if path == 'src/fallout/interface/menus/loadingmenu.cpp':
        text = edit(text, 'unsigned int __cdecl NiShadeProperty_GetType();\n', '')
        text = edit(text, 'fnv_007890e0::NiShadeProperty_GetType()', '::NiShadeProperty_GetType()', 4)
    elif path == 'src/fallout_shared/distant terrain system/bgsdistantobjectblock.cpp':
        text = edit(text, 'void* __cdecl NiShadeProperty_GetType();\n', '')
        text = edit(text, 'int __cdecl NiShadeProperty_GetType();\n', '')
        text = read('m_spNodeA.Modelloader_GetReferencedThis()', 'MmTexturing')
        text = read('pkGeomA', 'GtShaderProp', count=2)
    elif path == 'src/fallout_shared/distant terrain system/bgsdistanttreeblock.cpp':
        text = edit(text, 'struct PropHelper\n{\n    void* GetProperty(unsigned int);\n};\n'
                    'unsigned int __cdecl NiShadeProperty_GetType();\n', '')
        text = edit(text, '((PropHelper*)((Flt*)', '((::NiAVObject*)((Flt*)')
    elif path == 'src/fallout_shared/facegen/bsfacegenmanager.cpp':
        text = edit(text, 'unsigned int NiMaterialProperty_GetType();\n', '')
    elif path == 'src/fallout_shared/modelloader.cpp':
        text = edit(text, 'unsigned int __cdecl NiZBufferProperty_GetType();\n', '')
    elif path == 'src/fallout_shared/tesscriptfunctions.cpp':
        text = edit(text, 'int __cdecl NiShadeProperty_GetType();\n', '')
    elif path == 'src/fallout_shared/tempeffects/bstempeffectsimpledecal.cpp':
        text = edit(text, 'void* __cdecl NiMaterialProperty_GetType();\n', '#include "NiAVObject.h"\n')
        text = read('decalRef.Modelloader_GetReferencedThis()', 'DecalEffect', 'Material')
    elif path == 'src/fallout_shared/tes.cpp':
        text = edit(text, 'void* NiShadeProperty_GetType();\n', '')
        text = read('obj', 'FUN_00441130_shell')
        text = read('objVal', 'S_0045c8d0_Tgt')
    elif path == 'src/staging/blk_004a0000_od.cpp':
        text = edit(text, 'extern void* __cdecl NiShadeProperty_GetType();\n', '')
        text = read('leaf', 'FNVForm')
    else:
        return text
    return '#include "fnv_property_ids.h"\n' + text


def port_property_reads(text, path):
    text = property_ids(text, path)
    if path in ('src/fallout/interface/menus/caravanmenu.cpp', 'src/fallout/interface/menus/slotmachinemenu.cpp'):
        return casino_shaders(text, path.endswith('/caravanmenu.cpp'))

    opaque = 'struct PropHelper\n{\n    void* GetProperty(unsigned int);\n};\n'
    if path == 'src/bsmenu/tile.cpp':
        text = edit(text, 'struct PropHelper { void* GetProperty(unsigned int); };\n', '')
        text = edit(text, 'PropHelper* v6()', '::NiAVObject* v6()')
        text = edit(text, 'PropHelper* pgeom;', '::NiAVObject* pgeom;')
    elif path == 'src/bsmenu/tile3d.cpp':
        text = edit(text, opaque, '', 2)
        text = edit(text, 'PropHelper* pgeom;', '::NiAVObject* pgeom;')
        text = edit(text, '(PropHelper*)pchild->IsGeometry()', 'reinterpret_cast<::NiAVObject*>(pchild->IsGeometry())')
        text = edit(text, 'struct Geometry : PropHelper', 'struct Geometry')
        text = edit(text, 'child_->GetProperty(', 'reinterpret_cast<::NiAVObject*>(child_)->GetProperty(', 2)
    elif path == 'src/bsmenu/tile_ob1_variant.cpp':
        text = edit(text, 'struct PropHelper { TileShaderProperty* GetProperty(unsigned int auType); };\n', '')
        for name in ('apObject', 'pkCurrentObject', 'pNewkChild'):
            old = (f'reinterpret_cast<PropHelper*>({name})' if name == 'pkCurrentObject'
                   else f'((PropHelper*){name})')
            text = edit(text, old + '->GetProperty(3)', f'reinterpret_cast<TileShaderProperty*>({name}->GetProperty(3))')
    elif path == 'src/bsshader/bsshadermanager.cpp':
        # The geometry branch at 00B5537A discards its result. 00B57C97
        # instead takes a temporary reference via the existing NiPointer.
        text = edit(text, '    void* GetProperty(unsigned int);\n    char _pad[0x9C];', '    char _pad[0x9C];')
        text = edit(text, 'apObject->GetProperty(3);', 'reinterpret_cast<::NiAVObject*>(apObject)->GetProperty(3);')
        text = edit(text, 'apObj->GetProperty(3);', 'reinterpret_cast<::NiAVObject*>(apObj)->GetProperty(3);')
        text = edit(text, 'static_cast<Material*>(apObject->GetProperty(2))',
                    'reinterpret_cast<Material*>(reinterpret_cast<::NiAVObject*>(apObject)->GetProperty(2))')
    elif path == 'src/bsshader/tallgrassshader.cpp':
        text = edit(text, 'struct PropHelper\n{\n    Prop* GetProperty(unsigned int);\n};\n', '', 3)
        text = edit(text, '((PropHelper*)apObject)->GetProperty(3)',
                    'reinterpret_cast<Prop*>(reinterpret_cast<::NiAVObject*>(apObject)->GetProperty(3))', 3)
    elif path == 'src/fallout/ai/actor.cpp':
        text = edit(text, opaque, '')
        text = edit(text, 'reinterpret_cast<PropHelper*>(target)', 'reinterpret_cast<::NiAVObject*>(target)')
    elif path in ('src/staging/blk_00620000_od.cpp', 'src/staging/blk_00640000_od.cpp'):
        # Sky, moon and sun: keep the existing smart-pointer reads and
        # subsequent dynamic type checks, not just a cast to a sky shader.
        n = 2 if '00620000' in path else 1
        text = edit(text, opaque, '', n)
        text = edit(text, '((PropHelper*)((Flt*)', '((::NiAVObject*)((Flt*)', n + 1)
        # These units already include the node hierarchy after configuring
        # their NiPointer definitions. Do not preempt that include order.
        return text
    elif path == 'src/staging/blk_00780000_od.cpp':
        text = edit(text, opaque.replace('unsigned int', 'unsigned int id'), '')
        text = edit(text, '((PropHelper*)object)->GetProperty(', 'object->GetProperty(')
    else:
        return text
    return '#include "NiAVObject.h"\n' + text
