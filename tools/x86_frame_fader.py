"""Win32 PC pause fade: share the manager, not copies of the private table."""
from x86_doors import edit, block
from x86_frame_fov import FRAME

FADE = 'src/fallout/interface/fadermanager'
TABLE = FADE + '_object_decls.h'
TIMER = FADE + '_update_decls.h'
TILE = 'src/tesobjecttree.cpp'


def frame_fader(s, path):
    if path == TIMER:
        return block(s, 'class TimeGlobal\n', '#endif', '#include "GameTimerRecordGlobals.h"\n')
    if path == TABLE:
        s = block(s, 'template <int> struct FNVAssert;', '// One entry per FADER_ENUM',
                  '#include "fnv_win32_fader.h"\n\n')
        s = edit(s, 'FNV_STATIC_ASSERT(', 'static_assert(', 6)
        s = edit(s, 'NiPointer<NiNode> m_pParentNode;', 'NiPointer<TileShaderProperty> shader;')
        return edit(s, 'offsetof(FaderEntry, m_pParentNode)', 'offsetof(FaderEntry, shader)')
    if path == TILE:
        s = block(s, 'struct FUN_00821600_shell\n', '// @fnv 0x00821600',
                  '#include "TileShaderProperty.h"\nstatic_assert(offsetof(TileShaderProperty, fAlpha) == 0x78);\n')
        return edit(s, '''void FUN_00821600_shell::TileShaderProperty_SetTileAlpha(float value)
{
    *(float*)((char*)this + 0x78) = value;''',
                    '''void TileShaderProperty::SetAlpha(float value)
{
    fAlpha = value;''')
    if path == FADE + '.cpp':
        s = block(s, 'struct FaderRec7\n{\n    char pad0[8];\n    unsigned char f8;\n'
                  '    char pad1[7];\n    int f10;\n    float f14;', 'extern int DAT_0119f278;', QUERIES)
        s = edit(s, 'g_timeGlobal.GetSecondsPassed()', '::g_timeGlobal.GetRealTimeSeconds()', 2)
        s = edit(s, '((TileShaderProperty*)(NiNode*)pFader->m_pParentNode)->SetAlpha(',
                 'pFader->shader.m_pObject->SetAlpha(', 2)
        s = edit(s, 'if (pFader->m_pParentNode)', 'if (pFader->shader.m_pObject)', 2)
        s = edit(s, 'm_pParentNode = (NiNode*)pTileShader;', 'shader = pTileShader;')
        s = edit(s, '.m_pParentNode = ', '.shader = ', 2)
        return '''#define FNV_X86_POINTER_DTOR
#define FNV_X86_POINTER_DEFAULT
#define FNV_X86_POINTER_ASSIGN
extern const float s_faderClearedAlpha = 0.9999f; // 0106EA1C (3F7FF972)
''' + s
    if path != FRAME:
        return s
    s = block(s, 'struct Input86\n', 'struct Topic86\n', '')
    for decl in ('extern Service* DAT_011d8804;', 'extern Input86* DAT_011d8804;',
                 '    bool FUN_00701450(bool);', '    void UpdateFaders(bool);'):
        s = edit(s, decl + '\n', '')
    s = edit(s, 'DAT_011d8804->FUN_00701450(true)',
             '::DAT_011d8804->HasFader(FADER_ENUM_FADER_TO_BLACK)', 2)
    s = edit(s, 'DAT_011d8804->UpdateFaders(true);', '::DAT_011d8804->UpdateFaders(true);')
    for i, color in ((1, 'BLACK'), (2, 'WHITE')):
        s = edit(s, f'DAT_011d8804->FUN_00701450({i})',
                 f'::DAT_011d8804->HasFader(FADER_ENUM_FADER_TO_{color})')
        s = edit(s, f'DAT_011d8804->RemoveFader({i}, 0)',
                 f'::DAT_011d8804->RemoveFader(FADER_ENUM_FADER_TO_{color}, false)')
    s = edit(s, 'DAT_011d8804->IsFaderActive(1)', '::DAT_011d8804->IsFadingIn(FADER_ENUM_FADER_TO_BLACK)')
    return '#include "fnv_win32_fader.h"\n' + s


QUERIES = '''// @fnv 0x00701400
bool FaderManager::IsFadingIn(FADER_ENUM index)
{
    const auto& f = s_faders[index];
    return f.pFadeNode && f.bUnk08 && f.fAlpha < 1.0f;
}

// @fnv 0x007014a0
bool FaderManager::IsEnabled(FADER_ENUM index)
{
    const auto& f = s_faders[index];
    return f.pFadeNode && f.bUnk08;
}

'''
