"""Win32 0056FA00: references use all angles, actors only heading."""
from x86_doors import block, edit

SHARED = 'src/fallout_shared/'
REF = SHARED + 'tesobjectrefr.cpp'
MAIN = 'src/fallout/misc/main.cpp'
MIDDLE = 'src/fallout/ai/middlehighprocess.cpp'
TRIGGER = 'src/staging/blk_00560000_o2_od_oy_noo2_variant.cpp'
ACOUSTIC = SHARED + 'tesobjectrefr_o2_variant_od_oy_noo2_variant.cpp'
SAVE = 'src/staging/blk_00840000_od.cpp'
DECL = '    NiMatrix3 TESObjectREFR_GetOrientation();\n'
GET = '''// @fnv 0x0056fa00
NiMatrix3 TESObjectREFR::GetRotation()
{
    NiMatrix3 result;
    const bool actor = IsActor();
    const NiPoint3& angle = GetAngleOnReference();
    result.FromEulerAnglesXYZ(actor ? 0.0f : angle.x, actor ? 0.0f : angle.y, angle.z);
    return result;
}

'''


def orientation(s, path):
    if path == REF:
        # Retain the reconstructed free-function entry and its separate return ABI.
        return block(s, 'struct NiMatrix3Helper\n', 'namespace fnv_0056fb10 {', GET + '''
M3 __fastcall TESObjectREFR_GetOrientation(char* pObject)
{
    const auto matrix = reinterpret_cast<TESObjectREFR*>(pObject)->GetRotation();
    M3 result;
    static_assert(sizeof(result) == sizeof(matrix) && sizeof(matrix) == 36);
    std::memcpy(&result, &matrix, sizeof(result));
    return result;
}

''')
    if path == MAIN:
        s = edit(s, 'struct FUN_0056fa00_S\n{\n' + DECL + '};\n', '')
        return edit(s, '(const ::NiMatrix3&)((FUN_0056fa00_S*)::_g_thePlayer)->TESObjectREFR_GetOrientation()',
                    '::_g_thePlayer->GetRotation()')
    if path == MIDDLE:
        s = edit(s, DECL, '', 2)
        s = edit(s, '((P124Furniture*)m_pFurnitureReference)->TESObjectREFR_GetOrientation()',
                 'reinterpret_cast<::TESObjectREFR*>(m_pFurnitureReference)->GetRotation()')
        return edit(s, '((TESObjectREFRExt*)this->m_pFurnitureReference)->TESObjectREFR_GetOrientation()',
                    'reinterpret_cast<::TESObjectREFR*>(this->m_pFurnitureReference)->GetRotation()')
    if path == SHARED + 'tesscriptfunctions.cpp':
        s = edit(s, '    NiMatrix3 GetRotationMatrix();\n', '')
        return edit(s, 'apRefObject->GetRotationMatrix()', 'apRefObject->GetRotation()')
    if path == SAVE:
        s = block(s, 'class ReferenceRotationAccess : public TESObjectREFR', 'class MobileAccess : public MobileObj', '')
        return edit(s, 'static_cast<ReferenceRotationAccess*>(ref)->TESObjectREFR_GetOrientation()', 'ref->GetRotation()')
    if path in (TRIGGER, ACOUSTIC):
        old = 'GetRotationMatrix()' if path == ACOUSTIC else 'GetRotation()'
        s = edit(s, '    NiMatrix3 ' + old + ';\n', '')
        return '#include "TESObjectREFR.h"\n' + edit(s, 'kXform.m_Rotate = ' + old,
            'kXform.m_Rotate = reinterpret_cast<::TESObjectREFR*>(this)->GetRotation()')
    if path in (SHARED+'modelloader.cpp', SHARED+'multiboundmarkerdata.cpp', SHARED+'tesobjectcell.cpp'):
        count = 2 if path.endswith('/tesobjectcell.cpp') else 1
        arg = 'apRef' if count == 2 else 'pRef' if path.endswith('/multiboundmarkerdata.cpp') else 'm_pkRef'
        if path.endswith('/multiboundmarkerdata.cpp'):
            s = '#include "TESObjectREFR.h"\n' + s
        s = edit(s, DECL, '', count)
        return edit(s, arg + '->TESObjectREFR_GetOrientation()',
                    f'reinterpret_cast<::TESObjectREFR*>({arg})->GetRotation()', count)
    return s
