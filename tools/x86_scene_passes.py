"""Native Win32 scene updates: distinguish PC normal and selected traversal."""

import re


# Scope edits to checked PC routines, not unrelated classes with similar names.
# Only the real NiAVObject receiver in C6BD60 uses this spelling; the other
# one is a separate NiAVObjV view.
REGULAR = {
    'a10770', 'bd77c0', 'b9dfc0', '8d1b30', '9bb240', '734db0', '77f2f0',
    '76bfe0', '78eb50', '78e1c0', '819a90', '4698a0', '56eab0', '4ebef0', '4e9550',
}
WRITABLE = {
    'b63420', 'c7d3b0', '991770', '732540', '739b30', '738270', '737e50',
    '74ed40', '74ecb0', '7b1ae0', '7bf480', '7bf840', '80fcf0', '874c10',
    '87b990', '47aec0', '4baf10', '6e1800', '4e0540', '605d70', '55f780',
    'cb3650', '5b78a0', '5cc970', '5c0b10', '5c0740', '4ecb60', '47b360',
    'b9de90', 'c88810',
}


def update_calls(address, body):
    if address in REGULAR:
        return body.replace('NiAVObject_Update(', 'Update(')
    if address == 'c6bd60':
        return body.replace('fScale->NiAVObject_Update(sub)', 'fScale->Update(sub)')
    if address in {'563890', '564010'}:
        body = re.sub(r'\(FNV2062_NiAVObject_FUN_00a59c60\)\((pObjA|p), (ud[23]?)\);',
                      r'\1->Update(\2);', body)
        return body.replace('(FNV2062_NiAVObject_FUN_00a59c90)(p, ud);', 'p->UpdateSelected(ud);')
    if address == '55ffa0':
        return body.replace('((FUN_00a59c90_shell*)apNode)->FUN_00a59c90(data);',
                            'apNode->UpdateSelected(data);').replace(
            '((FUN_00a59c60_shell*)apNode)->NiAVObject_Update(data2);', 'apNode->Update(data2);')
    if address == '669fd0':
        return body.replace('UpdateData update(0.0f, 0, 0);', '::NiUpdateData update(0.0f, false, false);').replace(
            'tree5->FUN_00a59c90(&update);', 'reinterpret_cast<::NiAVObject*>(tree5)->UpdateSelected(update);')
    if address not in WRITABLE:
        return body

    # The PC passes mutable stack records. Make locals for temporaries rather
    # than casting away const when dispatching to a controller.
    body = re.sub(r'Update\(static_cast<const NiUpdateData&>\((\w+)\)\)', r'Update(\1)', body)
    body = body.replace('Update((const NiUpdateData&)', 'Update(')
    body = re.sub(r'\bconst NiUpdateData (update110|update210|kData)\(', r'NiUpdateData \1(', body)
    body = re.sub(r'->Update\(&(updateData7|kUninitB|kUiCopy1|kUiMaxRow|kUiLock1)\);', r'->Update(\1);', body)
    body = re.sub(r'(?m)^([ \t]*)([^\n]+)->Update\(NiUpdateData\((0\.0f, false, false|)\)\);$',
                  lambda m: (m[1] + '{ NiUpdateData sceneData' + (f'({m[3]})' if m[3] else '') +
                             '; ' + m[2] + '->Update(sceneData); }'), body)
    if address == '4e0540':
        for field in ('firstData', 'secondData'):
            body = body.replace(f'reinterpret_cast<NiUpdateData*>(&initLocals.{field})->NiUpdateData::NiUpdateData(',
                                f'NiUpdateData {field}(').replace(
                f'Update(*reinterpret_cast<const NiUpdateData*>(&initLocals.{field}))', f'Update({field})')
    if address == 'cb3650':
        body = re.sub(r'InitArgs ia;\s+ia\.time = 0\.0f;\s+(?:ia\.flag\d = 0;\s+){5}'
                      r'body->Update\(\*reinterpret_cast<const NiUpdateData\*>\(&ia\)\);',
                      'NiUpdateData ia(0.0f, false, false);\n            body->Update(ia);', body)
    if address == '55f780':
        body = body.replace('UpdData upd;\n        upd.NiUpdateData(', 'NiUpdateData upd(')
    if address in {'5cc970', '5c0b10', '5c0740'}:
        body = re.sub(r'(B5CC970UpdateData|C0B10UpdateData|UpdData_005c0740) (\w+)\(',
                      r'NiUpdateData \2(', body)
    return re.sub(r'Update\(reinterpret_cast<const NiUpdateData&>\((\w+)\)\)', r'Update(\1)', body)


def port_scene_passes(source, path):
    # PC A7F3F0 and A5E2D0 are supplied by the native scene object.
    # Keep the original matching-only Sphere and Node2 views out of that build.
    if path == 'src/gamebryo2.2/corelibs/nimain/console/nibound_console.cpp':
        start = source.index('struct NiPt3\n')
        assert '// @fnv 0x00a7f3f0' in source[start:] and source[start:].count('// @fnv ') == 1
        return source[:start]
    if path == 'src/gamebryo2.2/corelibs/nimain/ninode.cpp':
        start = source.index('namespace e2 {')
        end = source.index('struct S_00a5eb20_Obj', start)
        return source[:start] + source[end:]
    if path in ('src/gamebryo2.2/corelibs/nianimation/nigeommorphercontroller.cpp',
                'src/staging/blk_00c20000_od_ob1_variant.cpp', 'src/staging/blk_00c40000_od.cpp'):
        return source.replace('NiBound_Merge(', 'Merge(')
    if path == 'src/gamebryo2.2/corelibs/nimain/niswitchnode.cpp':
        # 00A93FBA shares the empty bound; 00A93FED tail-calls the base directly.
        # All four paths copy the same xyz/radius record. A940E7,
        # A941DF and A942BE also load the address of the bound itself.
        source = source.replace('extern NiBound g_default_011f4288;', '#include "NiDefaultBound.h"')
        source = source.replace('extern FNV_Color4 DAT_011f4288;', '').replace(
            'extern unsigned char DAT_011f4288;', '')
        for begin, end, child in (
                ('NiBound* src = p != 0', 'dst->m_fRadius = radius;', 'p'),
                ('FNV_Color4* color = raw->', 'out->fourth = alpha;', 'raw->m_kWorldBound'),
                ('SwitchValX* src =', 'dst->m_0c = fValue;', 'child->m_kWorldBound'),
                ('const FNV_Color4* pkBound =', 'pkDest->fourth = fFourth;', 'pkChild->m_kWorldBound')):
            start = source.index(begin)
            stop = source.index(end, start) + len(end)
            source = (source[:start] +
                      f'CopySwitchBound(m_kWorldBound, {child});' + source[stop:])
        source = source.replace('#include "NiDefaultBound.h"', '''#include "NiDefaultBound.h"
static void CopySwitchBound(void* destination, const void* child)
{
    auto& out = *static_cast<NiBound*>(destination);
    const auto& in = child ? *static_cast<const NiBound*>(child) : DAT_011f4288;
    out.m_kCenter = in.m_kCenter;
    out.m_fRadius = in.m_fRadius;
}''')
        return source.replace('    void UpdateWorldBoundFromChildren();\n', '').replace(
            '    UpdateWorldBoundFromChildren();', '    NiNode::UpdateWorldBound();')
    if path in ('src/staging/blk_00c40000_od_ob1_variant.cpp',
                'src/staging/blk_00c40000_od_ob1_variant_rtm_variant.cpp'):
        # 00C5FA6D uses the constructor receiver, not its source node.
        source = source.replace('    void UpdateWorldBoundFromChildren();\n', '')
        return source.replace('    UpdateWorldBoundFromChildren();',
                              '    reinterpret_cast<::NiNode*>(this)->NiNode::UpdateWorldBound();')
    if path == 'include/NiAVObject.h':
        return source.replace('    void Update(const NiUpdateData& data);',
                              '    void UpdateSelected(NiUpdateData& data);').replace(
            '    void NiAVObject_Update(NiUpdateData& data);\n', '')
    if path in ('include/NiNode.h', 'include/NiCamera.h'):
        # NiNode already imports the base overload; NiCamera inherits it.
        return source.replace('    void Update(NiUpdateData& data);\n', '').replace(
            '    void Update(const NiUpdateData& data);\n', '').replace('    void Update(NiUpdateData* data);\n', '')
    if path == 'src/gamebryo2.2/corelibs/nimain/niavobject.cpp':
        # Keep the VC9 reconstruction and original address record separate.
        start = source.index('// Calls the object\'s vtable slot 42')
        end = source.index('typedef void(__thiscall* FUN_00a59d00_Fn)', start)
        return source[:start] + source[end:]
    if not path.endswith('.cpp') or 'Update' not in source:
        return source
    if path == 'src/fallout_shared/tes.cpp':
        # 00453827 constructs the record after the sky update, then
        # 009611E0 returns TES +18's node before the regular pass.
        source = source.replace('    S_004537c0_Fade fadeData;\n', '').replace(
            'fadeData.FUN_0043d410(DAT_011c3c08, 0, 0);',
            'NiUpdateData fadeData(DAT_011c3c08, false, false);').replace(
            'reinterpret_cast<S_004537c0_Mgr*>(::g_TES->pTempNodeManager)->NiAVObject_Update(&fadeData);',
            '::g_TES->pTempNodeManager->NiAVObject::Update(fadeData);')
    if path == 'src/fallout/misc/main.cpp':
        # 0086E3BB uses the screen-elements object, not the world root.
        source = source.replace('DAT_011dec94.Modelloader_GetReferencedThis()->NiAVObject_Update(&i);',
                                'reinterpret_cast<::NiAVObject*>(DAT_011dec94.Modelloader_GetReferencedThis())->Update(i);')
    if path.startswith('src/fallout_shared/speedtree/bstreemodel') and 'tree5->FUN_00a59c90' in source:
        source = '#include "NiAVObject.h"\n#include "NiUpdateData.h"\n' + source
    return re.sub(r'(?ms)^// @fnv 0x00([a-f0-9]{6})\b.*?(?=^// @fnv |\Z)',
                  lambda m: update_calls(m[1], m[0]), source)
