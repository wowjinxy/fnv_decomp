"""Win32 Main activation, start-cell reads and LoadingMenu (00876DD0)."""
from x86_doors import edit, block


START = (
    ('Cell', '011ded5c', 6), ('World', '011deb48', 4),
    ('CellX', '011dee8c', 6), ('CellY', '011debc4', 6),
)


def port_start_cell(s, path):
    if path == 'src/generated/global_object_initializers2.cpp':
        for _, key, _ in START:
            s = edit(s, f'GlobalObject2_0045cfe0 g_{key}(g_{key}_arg0, g_{key}_arg1);\n', '')
        return s
    if path == 'src/fallout/interface/menus/loadingmenu.cpp':
        # 0078CFDB calls 008905F0: read the byte set by BSThread::Initialize
        # at 00AA64A7, not the unrelated decal accessor with the same layout.
        s = edit(s, 'reinterpret_cast<LoadingMenuThread*>(DAT_011da0c4)->', 'DAT_011da0c4->', 5)
        s = edit(s, 'DAT_011da0c4->TESAnimGroup_GetDecal()', 'DAT_011da0c4->m_bThreadStarted')
        s = edit(s, 'void LoadingMenu::UpdateLoadingScreenThread()\n', '''static_assert(offsetof(BSThread, m_bThreadStarted) == 0x2c);
static_assert(offsetof(LoadingMenuThread, m_bFirstThreadFlag) == 0x48);
static_assert(offsetof(LoadingMenuThread, m_kSecondSemaphore) == 0x3c);
void LoadingMenu::UpdateLoadingScreenThread()
''')
        # 0078887C, 00789702, 0078D4EB read the first character via 00403DF0.
        s = edit(s, 'extern SettingT_GameSettingCollection_ g_011ded5c;\n', '')
        s = edit(s, 'reinterpret_cast<SettingT_GameSettingCollection_*>(&g_011ded5c)->String()',
                 '::g_011ded5c.GetString()')
        return edit(s, '((SettingT_GameSettingCollection_*)&g_011ded5c)->String()',
                    '::g_011ded5c.GetString()', 2)
    if path != 'src/fallout/misc/main.cpp':
        return s

    # 00871C97 reads bAlwaysActive before resetting input and the timer.
    s = edit(s, 'extern GlobalObject_0045cf30 g_011deed8;\n', '')
    s = edit(s, '*((FlagGetterView*)&g_011deed8)->GetLifeStateControlFlag()', '*::g_011deed8.Bool()')
    s = block(s, 'struct SLSetting\n', 'unsigned int __cdecl BSStringLength(', '')
    s = edit(s, 'long __cdecl SLStrToLong(const char* apString);\n', '')
    s = edit(s, 'SLStrICmp(', 'BSstricmp(', 2)
    # PC qword 01016968 used by all four position additions.
    s = edit(s, 'extern double g_dCellHalfSize;', 'static constexpr double g_dCellHalfSize = 2048.0;')
    for suffix, key, count in START:
        s = edit(s, f'extern SLSetting g_kStarting{suffix};\n', '')
        s = edit(s, f'g_kStarting{suffix}.GetString()', f'::g_{key}.GetString()', count)
    # 00464F30 is identity for these strings. 00ECA6D3 tail-calls
    # 00ECA6BD: decimal strtol with no end pointer, not base detection.
    s = edit(s, 'PrepareScriptMessage(::g_011ded5c.GetString(), false)', '::g_011ded5c.GetString()', 2)
    for key in ('011dee8c', '011debc4'):
        s = edit(s, f'SLStrToLong(PrepareScriptMessage(::g_{key}.GetString(), false))',
                 f'std::strtol(::g_{key}.GetString(), nullptr, 10)')
    return '#include <cstdlib>\n' + s
