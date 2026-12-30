"""Bind PC queued-menu fields and their readers to the original CRT objects."""
from x86_doors import block, edit

HEADER = '#include "fnv_win32_menu_requests.h"\n'
INIT = 'src/generated/global_object_initializers.cpp'
GLOBAL = 'include/original_global_object_initializers.h'
UI = 'src/fallout/interface/'
CLEAR = 'src/staging/blk_00700000_od.cpp'


def menu_requests(s, path):
    if path in (INIT, GLOBAL):
        s = edit(s, 'GlobalObject_0096a2d0 g_011d89c0;', 'RecursiveSpinLock g_011d89c0;')
        if path == GLOBAL:
            s = block(s, 'class GlobalObject_00709f80\n', 'class GlobalObject_00719b80\n', '')
        else:
            # 00F8C8F0 and 00F8C900 both call 00709F80. Reuse the six
            # field writes, not the adjacent, unrelated setting type.
            s = block(s, 'struct FUN_00709f80_Obj\n', '    m0 = 0;',
                      '// @fnv 0x00709f80\nGlobalObject_00709f80::GlobalObject_00709f80()\n{\n')
            s = edit(s, '''    m0 = 0;
    m1 = 0;
    m2 = 0;
    m3 = 0;
    m4 = 0;
    m5 = 1;
    return this;''', '''    menuType = 0;
    reference = nullptr;
    greeting = 0;
    speakAs = 0;
    raceContext = 0;
    containerMode = 1;''')
        return HEADER + s
    if path == UI + 'interfacemanager.cpp':
        s = edit(s, '\nint g_011d8950;\n', '\n')
        return HEADER + edit(s, 'return g_011d8950 != 0;', 'return g_011d8950.menuType != 0;')
    if path == CLEAR:
        s = block(s, 'extern int g_011d8950;\n', '// @fnv 0x00709a90', '')
        # 00709A90 retains the other four fields, including race context.
        return HEADER + edit(s, '''    g_011d8950 = 0;
    DAT_011d8954 = 0;
    g_011d8998 = 0;
    DAT_011d899c = 0;''', '''    g_011d8950.menuType = 0;
    g_011d8950.reference = nullptr;
    g_011d8998.menuType = 0;
    g_011d8998.reference = nullptr;''')
    if path != UI + 'interface.cpp':
        return s
    s = block(s, 'extern int g_011d8950;\nextern int DAT_011d8954;', 'bool __cdecl IsConditionMet();', '')
    s = edit(s, 'extern int g_011d8950;\nextern int DAT_011d8960;\n', '')
    s = block(s, 'namespace s7094f0 {\n\nstruct Lock\n', 'struct NameMenu\n', 'namespace s7094f0 {\n\n')
    s = block(s, 'extern Lock DAT_011d89c0;\n', 'InterfaceManager* InterfaceManager_GetSingleton();', '')
    s = edit(s, 'DAT_011d89c0.BSSpinLock_Lock(0);', '::g_011d89c0.Lock(nullptr);')
    s = edit(s, 'DAT_011d89c0.BSSpinLock_Unlock();', '::g_011d89c0.Unlock();')
    s = edit(s, 'g_011d8950', 'g_011d8950.menuType', 3)
    s = edit(s, 'g_011d8998', 'g_011d8998.menuType')
    # Keep the verified five-word entry point; the sixth argument used
    # by some callers is not read at 00709470.
    for addr, counts in ((0x11d8950, (6, 7, 2, 2, 2, 2)), (0x11d8998, (6, 2, 1, 1, 0, 1))):
        key = f'DAT_{addr + 4:08x}'
        s = edit(s, key + ' = param_2;', key + ' = reinterpret_cast<TESObjectREFR*>(param_2);')
        fields = ('menuType', 'reference', 'greeting', 'speakAs', 'raceContext', 'containerMode')
        for i, field in enumerate(fields):
            s = edit(s, f'DAT_{addr + 4 * i:08x}', f'::g_{addr:08x}.{field}', counts[i])
    return HEADER + s
