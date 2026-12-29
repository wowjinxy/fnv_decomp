"""Win32 file compilation: version warnings, open files, topics and defaults."""
from x86_doors import edit


def port_start_files(s, path):
    # 00463409 and 004635A9 read two live main-INI settings via 00403DF0.
    # Remove the old four-byte stand-ins when moving their registration.
    if path == 'src/generated/global_object_initializers2.cpp':
        for key in ('011c4024', '011c4048'):
            s = edit(s, f'GlobalObject2_0045cfe0 g_{key}(g_{key}_arg0, g_{key}_arg1);\n', '')
        return s
    if path == 'src/fallout_shared/tesfile.cpp':
        # 4738D9 / 473912 call 43B2B0 (decrement, then increment).
        s = edit(s, 'unsigned int __cdecl SetWarningState(bool);',
                 'void MessageHandler_IncDisableWarningCount(bool);')
        s = edit(s, 'int __cdecl _sprintf(char*, const char*, ...);', '#include <cstdio>')
        s = edit(s, '_sprintf(pMessage,', 'std::sprintf(pMessage,')
        return edit(s, 'SetWarningState(', 'MessageHandler_IncDisableWarningCount(', 2)
    if path != 'src/fallout_shared/tesdatahandler.cpp':
        return s
    s = '#include "fnv_setting_globals.h"\n' + s
    for key in ('011c4024', '011c4048'):
        s = edit(s, f'extern StartMenu g_{key};\n', '')
        s = edit(s, f'static_cast<const StartMenu&>(g_{key}).GetMenuTitle()', f'::g_{key}.String()')
    # 463932 calls the shared +10 read on a TESFile, not on Main.
    s = edit(s, 'bool __fastcall IsFileVersionTooHigh(TESFile*);', '''\
static_assert(offsetof(TESFile, m_pFile) == 0x10);
static_assert(offsetof(TESFile, bCached) == 0x428);
static_assert(offsetof(TESDataHandler, pFileIndex) == 0x21c);
static_assert(offsetof(TESDataHandler, listTopics) == 0x108);
static_assert(offsetof(TESDataHandler, pSpotterShader) == 0x630);
static_assert(offsetof(TESDataHandler, pItemDetectedShader) == 0x634);
static_assert(offsetof(TESDataHandler, pCateyeMobileShader) == 0x638);''')
    for file in ('pfile', 'E'):
        s = edit(s, f'!IsFileVersionTooHigh({file})', f'!{file}->IsFileVersionTooHigh()')
    s = edit(s, 'pFileIndex[pDeckList]->TESMain_GetThread()', 'pFileIndex[pDeckList]->m_pFile')
    # 00464491 calls 4612E0. Default objects 1F, 20 and 21 occupy
    # three consecutive slots; null defaults must not overwrite them.
    s = edit(s, '    LC3_Node* pmaster;\n', '')
    s = edit(s, '    TESForm* pwater;\n', '')
    s = edit(s, '''    pmaster = (LC3_Node*)FUN_004612e0();
    while (pmaster && (pwater = (TESForm*)*pmaster->_ref_006815c0()) != 0)
    {
        pwater->InitItem();
        pmaster = (LC3_Node*)pmaster->GetFirst();
    }''', '''    for (auto* node = GetTESTopicList(); node; node = node->m_pkNext)
    {
        auto* topic = node->m_item;
        if (!topic)
            break;
        topic->InitItem();
    }''')
    # ClearData also brackets form cleanup with this counter (45FCF8/45FE5E).
    s = edit(s, 'void xFUN_0043b2b0(bool a1);\n', '')
    s = edit(s, 'xFUN_0043b2b0(1);', 'MessageHandler_IncDisableWarningCount(true);')
    s = edit(s, 'xFUN_0043b2b0(0);', 'MessageHandler_IncDisableWarningCount(false);')
    for addr, setter in (('00464d50', 'SetSpotterShader'), ('00464d70', 'SetItemDetectedShader')):
        s = edit(s, f'g_dataHandler->FUN_{addr}(pshaderList);',
                 f'g_dataHandler->{setter}(static_cast<TESEffectShader*>(pshaderList));')
    return edit(s, '*(TESForm**)((char*)this + 0x638) = value;',
                'pCateyeMobileShader = static_cast<TESEffectShader*>(value);')
