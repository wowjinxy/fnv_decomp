"""One borrowed Win32 water root; keep the wading mesh size on the outer call."""
from x86_doors import block, edit
from x86_media_access import GLOBALS, GLOBAL_HEADER

HEADER = '#include "fnv_win32_water_root.h"\n'
OWNER = 'src/staging/blk_004e0000_od.cpp'
WATER = 'src/fallout_shared/teswater.cpp'


def water_root(text, path):
    if path == 'src/fallout_shared/testexture.cpp':
        return text + '''
// Shared with the other +4 string components at 00408DA0 and 0048CEE0.
static_assert(offsetof(TESTexture, FullNameComponent) == 4);
char* TESTexture::GetTextureResourceName()
{
    static char empty[] = "";
    return FullNameComponent.pString ? FullNameComponent.pString : empty;
}
unsigned TESTexture::GetTextureNameLength()
{
    return FullNameComponent.Length();
}
'''
    if path in (GLOBALS, GLOBAL_HEADER):
        return edit(text, 'GlobalObject_00633c90 g_011c7c28', 'NiPointer<NiNode> g_011c7c28')
    if path == OWNER:
        text = edit(text, '    unsigned int GetNoiseTextureNameLength();\n', '')
        text = edit(text, 'obj->GetNoiseTextureNameLength()',
                    'reinterpret_cast<TESWaterForm*>(obj)->GetNoiseTextureNameLength()')
        # 004E3F32: 005800A0 returns only the name. The texture and
        # booleans belong to TES::CreateTextureImage (ret 10h).
        text = block(text, 'struct TESObj\n', 'struct ImgMgr\n', '')
        text = edit(text, '    void* GetNoiseTextureName(void* arg, int a2, int a3);\n', '')
        text = edit(text, '((TESObj*)DAT_011dea10)->FUN_004568c0(obj->GetNoiseTextureName(&pprop->m_134, 1, 0));',
                    'g_TES->CreateTextureImage(reinterpret_cast<TESWaterForm*>(obj)->GetNoiseTextureName(),\n'
                    '                                            reinterpret_cast<NiPointer<NiSourceTexture>&>(pprop->m_134), true, false);')
        text = block(text, 'struct GlobalObject_00633c90;\nextern GlobalObject_00633c90 g_011c7c28;',
                     '}  // namespace fnv_004e8000\n',
                     '#include "TES.h"\n#include "TESWaterForm.h"\n#include "fnv_win32_water_root.inl"\n')
        text = edit(text, '}  // namespace fnv_004e8000\n', '')
        text = block(text, 'class FUN_00a5ecb0 : public AnimIdle', 'class FUN_006815c0', '')
        text = block(text, 'struct TES4e1\n', 'extern Setting DAT_011c7bbc;', '')
        text = edit(text, 'unsigned int __cdecl TESWaterSystem_GetWaterRoot();\n', '')
        return block(text, '    if (!TESWaterSystem_GetWaterRoot())\n', '    DAT_011ff3b8 =',
                     '    EnsureWaterRoot();\n')
    if path == 'src/staging/blk_00440000_od.cpp':
        return HEADER + edit(text, 'void __cdecl TESWaterSystem_ClearWaterRoot();\n', '')
    if path == 'src/fallout_shared/tes.cpp':
        text = edit(text, 'm_pWaterForm->HasTexture()', 'm_pWaterForm->GetNoiseTextureNameLength()')
        text = edit(text, 'm_pWaterForm->GetTexturePath()', 'm_pWaterForm->GetNoiseTextureName()')
        text = edit(text, 'FUN_00450f90_obj* __cdecl TESWaterSystem_GetWaterRoot();\n', '')
        return HEADER + edit(text, 'TESWaterSystem_GetWaterRoot()->FUN_00450f90',
                             'reinterpret_cast<FUN_00450f90_obj*>(TESWaterSystem_GetWaterRoot())->FUN_00450f90')
    if path == 'src/fallout_shared/tesobjectcell.cpp':
        for decl, local, var in [('AVObj* ', 'AVObj', 'a1'),
                                 ('CullObject* __cdecl ', 'CullObject', 'pPlayerObjectBase')]:
            text = edit(text, decl + 'TESWaterSystem_GetWaterRoot();\n', '')
            text = edit(text, var + ' = TESWaterSystem_GetWaterRoot();',
                        f'{var} = reinterpret_cast<{local}*>(TESWaterSystem_GetWaterRoot());')
        return HEADER + text
    if path == WATER:
        return HEADER + geometry(text)
    return text


def geometry(text):
    for decl in ('int __stdcall TESWaterSystem_GetWaterRoot(float);', '::NiNode* __cdecl TESWaterSystem_GetWaterRoot();',
                 'unsigned int TESWaterSystem_GetWaterRoot();', 'WMgr* __cdecl TESWaterSystem_GetWaterRoot();',
                 '    void* CreateWaterShaderNode(WGroup*, int);', '    NodeW* CalculateNode(GroupW*, unsigned int, float);'):
        text = edit(text, decl + '\n', '')
    text = edit(text, 'TESWaterSystem_GetWaterRoot()->RemoveObject(',
                'reinterpret_cast<WMgr*>(TESWaterSystem_GetWaterRoot())->RemoveObject(')
    # 004E8B9B and 004E869E: the float is already on the stack before the
    # cdecl getter returns. 004E8160 consumes all three arguments (ret 0Ch).
    start = text.index('struct FUN_004e8160_shell\n')
    end = text.index('// @fnv 0x004e8160', start)
    decl = text[start:end].replace('int iUnused', 'NiNode* parent')
    text = text[:start] + text[end:]
    text = edit(text, 'namespace fnv_004e8a00 {',
                'struct Node4e8;\nstruct Geom4e8;\nstruct Water4e8;\n' + decl + 'namespace fnv_004e8a00 {')
    text = edit(text, 'Water4e8* pkWater, int iUnused, float fSize)',
                'Water4e8* pkWater, NiNode* /*parent*/, float fSize)')
    text = edit(text, 'CreateWaterShaderNode(group, TESWaterSystem_GetWaterRoot(*DAT_011c7b54.Setting_Float_00403e20()))',
                'reinterpret_cast<FUN_004e8160_shell*>(this)->CreateWaterShaderNode(\n'
                '                                        reinterpret_cast<Water4e8*>(group), TESWaterSystem_GetWaterRoot(),\n'
                '                                        *DAT_011c7b54.Setting_Float_00403e20())')
    return edit(text, 'CalculateNode(group8, TESWaterSystem_GetWaterRoot(), *DAT_011c7b54.Setting_Float_00403e20())',
                'reinterpret_cast<NodeW*>(reinterpret_cast<FUN_004e8160_shell*>(this)->CreateWaterShaderNode(\n'
                '                            reinterpret_cast<Water4e8*>(group8), TESWaterSystem_GetWaterRoot(),\n'
                '                            *DAT_011c7b54.Setting_Float_00403e20()))')
