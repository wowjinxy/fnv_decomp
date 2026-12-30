"""Win32 rendered menu selection, FIFO deletion and independent CRT cleanup."""
from x86_doors import block, edit
from x86_media_access import GLOBAL_HEADER, GLOBALS
from x86_rendered_selection import INTERFACE, UI

MENU = 'src/fallout/interface/forenderedmenu.cpp'
PIPBOY = 'src/fallout/interface/fopipboymanager.cpp'
TERMINAL = 'src/fallout/interface/forenderedterminal.cpp'
RACE = 'src/fallout/interface/menus/racesexmenu.cpp'
TERRAIN = 'src/staging/blk_006e0000_od.cpp'
CLEAR = '::InterfaceManager_GetSingleton()->SetCurrentRenderedMenu(nullptr);'
# The sibling interfacemanager.h contains definitions, not just the class.
SINGLETON = '#include "../../../include/InterfaceManager.h"\nInterfaceManager* InterfaceManager_GetSingleton();\n'
OLD = 'struct Im7181\n{\n    void SetRenderedMenu(int);\n};\n'
RESET = '((Im7181*)InterfaceManager_GetSingleton())->SetRenderedMenu(0);'


def rendered_transition(s, path):
    if path == GLOBAL_HEADER:
        s = edit(s, 'extern GlobalObject_0044fae0 g_011d8c18;\n', '')
        s = edit(s, 'extern GlobalObject_0048f200 g_011d8b2c;\n', '')
        return '#include "fnv_win32_rendered_queue.h"\n' + s
    if path == GLOBALS:
        s = edit(s, 'GlobalObject_0044fae0 g_011d8c18;', 'FnvWin32CriticalSection g_011d8c18;')
        return edit(s, 'GlobalObject_0048f200 g_011d8b2c;', 'FnvRenderedMenuQueue g_011d8b2c;')
    if path == MENU:
        return s + '''
// @fnv 0x00974d90
bool FORenderedMenu::GetInitialized()
{
    return bInitialized;
}
'''
    if path == UI:
        s = edit(s, OLD, '', 2)
        s = edit(s, RESET, CLEAR)
        return edit(s, '((Im7181*)pim)->SetRenderedMenu(0);', 'pim->SetCurrentRenderedMenu(nullptr);')
    if path == PIPBOY:
        s = edit(s, 'void* __cdecl InterfaceManager_GetSingleton();\n' + OLD, '')
        return SINGLETON + edit(s, RESET, CLEAR)
    if path == TERMINAL:
        s = edit(s, 'void __fastcall SetRenderedMenu(AudioFallback* fallback);\n'
                 'AudioFallback* __stdcall InterfaceManager_GetSingleton(int mode);\n', '')
        # Keep this unit's struct BSRenderedTexture declaration first: its
        # separate Draw path otherwise picks up the manager's class spelling.
        s = edit(s, 'struct BSRenderedTexture;\n', 'struct BSRenderedTexture;\n' + SINGLETON)
        return edit(s, 'SetRenderedMenu(InterfaceManager_GetSingleton(0));', CLEAR)
    if path == RACE:
        s = edit(s, 'struct Im7181\n{\n    void Fn7181(int);\n};\nIm7181* GetInterfaceMgr();\n', '')
        return edit(s, 'GetInterfaceMgr()->Fn7181(0);', CLEAR)
    if path == TERRAIN:
        # Same PC +28 read as GetInitialized, but the +10 pointer belongs
        # to BGSTerrainNode. 006FEA10 checks the neighboring byte first.
        s = block(s, 'struct FUN_00759d80_Class\n', 'struct FUN_006fea10_Class\n', '''
struct TerrainChunkStatus
{
    unsigned char prefix[0x28];
    unsigned char flag28, flag29;
};
static_assert(offsetof(TerrainChunkStatus, flag28) == 0x28 && offsetof(TerrainChunkStatus, flag29) == 0x29);
''')
        s = edit(s, '    void* m_10;\n    unsigned char __thiscall BGSTerrainNode_CheckMeshSolid(',
                 '    unsigned char prefix[0x10];\n    TerrainChunkStatus* chunk;\n'
                 '    unsigned char __thiscall BGSTerrainNode_CheckMeshSolid(')
        s = block(s, '    if (*((void**)((char*)this + 0x10)) && ((FUN_00759d80_Class*)',
                  '    return BGSTerrainNode_CheckMeshSolidUnderMe(', '''    if (chunk && (chunk->flag29 || chunk->flag28))
        return 1;
''')
        s = edit(s, '    FORenderedMenu* m_pMenu;', '    TerrainChunkStatus* chunk;')
        s = edit(s, 'if (m_pMenu && m_pMenu->GetInitialized() &&', 'if (chunk && chunk->flag28 &&')
        s = edit(s, 'result = (int)m_pMenu;', 'result = (int)chunk;')
        return s + '''
static_assert(offsetof(FUN_006fea10_Class, chunk) == 0x10);
static_assert(offsetof(Unk006fec90_Class, chunk) == 0x10 && offsetof(Unk006fec90_Class, m_pItems) == 0x20);
'''
    if path != INTERFACE:
        return s
    s = edit(s, 'struct InterfaceRenderedMenuAccess : FORenderedMenu { void SetScreenTexture(int); };\n', '')
    s = block(s, 'template <> class InterfaceLocalNiTPointerListBase<InterfaceLocalNiTPointerAllocator<unsigned int>, Script*>',
              'class NavMesh;\n', '#include "fnv_win32_rendered_queue.inl"\n\n')
    s = block(s, 'namespace fnv_007181d0 {', '}  // namespace fnv_007181d0',
              '#include "fnv_win32_rendered_transition.inl"\n')
    s = edit(s, '}  // namespace fnv_007181d0', '')
    s = block(s, 'namespace fnv_007182b0 {', '}  // namespace fnv_007182b0', '')
    s = edit(s, '}  // namespace fnv_007182b0', '')
    s = edit(s, 'void __cdecl ClearRenderedMenuDeleteList();\n', '')
    s = edit(s, 'struct Im7181\n{\n    void SetRenderedMenu(FOPipboyManager*);\n};\n', '')
    # PC 0070F28F gets the argument before the second receiver lookup.
    s = edit(s, '((Im7181*)InterfaceManager_GetSingleton())->SetRenderedMenu('
             '((InterfaceHelper*)InterfaceManager_GetSingleton())->GetPipboyManager());',
             'auto* pipboy = ::InterfaceManager_GetSingleton()->pPipboyManager;\n'
             '                ::InterfaceManager_GetSingleton()->SetCurrentRenderedMenu(pipboy);')
    return edit(s, '((InterfaceHelper*)InterfaceManager_GetSingleton())->GetPipboyManager()',
                '::InterfaceManager_GetSingleton()->pPipboyManager')
