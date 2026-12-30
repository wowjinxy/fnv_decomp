"""Share the PC script queues across radio discovery, scripts, save/load and teardown."""
from x86_doors import block, edit
from x86_media_access import GLOBAL_HEADER, GLOBALS
from x86_script_cache import SCRIPT
from x86_radio_stations import RADIO

HEADER = '#include "fnv_win32_pending.h"\n'
QUEUES = ('011cac98', '011caca8', '011cacb8', '011cace8')
LIST = 'BSSimpleList<TESObjectREFR*>'
LOCK_HEADER = '#include "fnv_win32_critical_section.h"\n'
STORAGE = LOCK_HEADER + '''extern FnvWin32CriticalSection g_011cacf8;
''' + ''.join(f'extern {LIST} g_{address};\n' for address in QUEUES)


def pending_script(s):
    for addr in QUEUES:
        s = edit(s, f'extern {LIST} DAT_{addr};\n', '')
        s = edit(s, f'&DAT_{addr}', f'&g_{addr}')
    s = block(s, 'struct G2\n{\n    void _ref_00905330(int* p);\n    void AddHead(int* p);',
              '// @fnv 0x005aa580', STORAGE + '\n')
    s = edit(s, 'void Script_AddPendingEnabledReference(int apRef)',
             'void __cdecl FnvPending::Enable(TESObjectREFR* apRef)')
    for addr, old, new in (
        ('005aa5d0', 'void Script_RemoveDelayedScriptActionReference(int apRef)',
         'void __cdecl FnvPending::Remove(TESObjectREFR* apRef)'),
        ('005aa630', 'bool __cdecl Script_IsPendingDisabledReference(Actor* apRef)',
         'bool __cdecl FnvPending::IsDisabled(TESObjectREFR* apRef)'),
        ('005aa680', 'bool __cdecl Script_IsPendingEnabledReference(Actor* apRef)',
         'bool __cdecl FnvPending::IsEnabled(TESObjectREFR* apRef)'),
        ('005aa6d0', 'char __cdecl Script_IsPendingFadeDisabledReference(int* apRef)',
         'bool __cdecl FnvPending::IsFading(TESObjectREFR* apRef)'),
        ('005aa500', 'void __cdecl Script_AddPendingDisabledReference(int apRef, unsigned char abFade)',
         'void __cdecl FnvPending::Disable(TESObjectREFR* apRef, bool abFade)'),
    ):
        s = block(s, f'namespace fnv_{addr} {{', f'// @fnv 0x{addr}', '')
        s = edit(s, old, new)
        s = edit(s, '}  // namespace fnv_' + addr + '\n', '')
    s = edit(s, 'Script_IsPendingDisabledReference(apRef)', 'IsDisabled(apRef)')
    s = edit(s, 'Script_IsPendingFadeDisabledReference(apRef)', 'IsFading(apRef)')
    s = edit(s, 'Script_IsPendingEnabledReference(apRef)', 'IsEnabled(apRef)')
    for addr in ('005aa720', '005aae20', '005aaaf0'):
        keep = f'namespace fnv_{addr} {{\n'
        if addr == '005aa720':
            keep += 'void __fastcall TESObjectREFR_Enable(TESObjectREFR* ref);\n'
        if addr == '005aaaf0':
            keep += 'TESForm* _GetFormByNumericID(unsigned int formID);\n'
        s = block(s, f'namespace fnv_{addr} {{', f'// @fnv 0x{addr}', keep + '\n')
    s = edit(s, 'g_011cacf8.QueryPerformanceCounter(0);', 'g_011cacf8.Lock();', 10)
    s = edit(s, 'g_011cacf8.WaitForTasksDuringRendering();', 'g_011cacf8.Unlock();', 10)
    s = edit(s, '._ref_00905330(&apRef);', '.Remove(apRef);', 5)
    s = edit(s, 'g_011caca8.RemoveMatchingItem(&apRef);', 'g_011caca8.Remove(apRef);')
    s = edit(s, '.AddHead(&apRef);', '.AddHead(apRef);', 3)
    s = edit(s, '.AddHead(reinterpret_cast<int*>(&reference));', '.AddHead(reference);', 4)
    for node in ('list1', 'listVal', 'list9', 'list4'):
        s = edit(s, f'(TESObjectREFR*)*FUN_006815c0({node})', f'{node}->GetItem()')
        s = edit(s, f'({LIST}*)FUN_00726070({node})', f'{node}->GetNext()')
    return HEADER + s


def pending_references(s, path):
    if path == GLOBAL_HEADER:
        return LOCK_HEADER + edit(s, 'extern GlobalObject_0044fae0 g_011cacf8;',
                                  'extern FnvWin32CriticalSection g_011cacf8;')
    if path == GLOBALS:
        return edit(s, 'GlobalObject_0044fae0 g_011cacf8;', 'FnvWin32CriticalSection g_011cacf8;')
    if path == 'src/generated/global_object_initializers2.cpp':
        for addr in QUEUES:
            s = edit(s, f'GlobalObject2_0096a2d0 g_{addr};', f'{LIST} g_{addr};')
        return 'class TESObjectREFR;\n' + s
    if path == SCRIPT:
        return pending_script(s)
    if path == RADIO:
        s = edit(s, 'bool __cdecl Script_IsPendingEnabledReference(RadioStationRef* apRef);\n', '')
        return HEADER + edit(s, 'Script_IsPendingEnabledReference(pstationObj->GetItem())',
                              'FnvPending::IsEnabled(pstationObj->GetItem())')
    if path == 'src/fallout_shared/tesconditionfunctions.cpp':
        s = block(s, 'struct fnv_005aa630\n', 'extern __declspec(thread) bool DAT_01272268;', '')
        s = edit(s, 'Script_IsPendingEnabledReference((int)apRefObject)', 'FnvPending::IsEnabled(apRefObject)')
        s = edit(s, 'fnv_005aa630::Script_IsPendingDisabledReference((Actor*)apRefObject)',
                 'FnvPending::IsDisabled(apRefObject)')
        return HEADER + edit(s, '((RefH*)apRefObject)->GetDisabled()', 'apRefObject->GetDisabled()')
    if path == 'src/fallout_shared/tesscriptfunctions.cpp':
        for name in ('DisabledReference(TESObjectREFR*, bool)', 'DisabledReference(void*, int)', 'EnabledReference(int)'):
            s = edit(s, f'void __cdecl Script_AddPending{name};\n', '')
        s = edit(s, 'void __cdecl Script_RemoveDelayedScriptActionReference(void*);\n', '')
        s = edit(s, 'Script_AddPendingDisabledReference(apRefObject, iFade != 0);',
                 'FnvPending::Disable(reinterpret_cast<::TESObjectREFR*>(apRefObject), iFade != 0);')
        s = edit(s, 'Script_AddPendingDisabledReference(obj, 1);',
                 'FnvPending::Disable(reinterpret_cast<::TESObjectREFR*>(obj), true);')
        s = edit(s, 'Script_RemoveDelayedScriptActionReference(apRefObject);',
                 'FnvPending::Remove(reinterpret_cast<::TESObjectREFR*>(apRefObject));')
        return HEADER + edit(s, 'Script_AddPendingEnabledReference((int)apRefObject);',
                              'FnvPending::Enable(reinterpret_cast<::TESObjectREFR*>(apRefObject));')
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        s = edit(s, 'void __cdecl Script_RemoveDelayedScriptActionReference(Cls*);\n', '')
        return HEADER + edit(s, 'Script_RemoveDelayedScriptActionReference(this);',
                              'FnvPending::Remove(reinterpret_cast<::TESObjectREFR*>(this));')
    if path == 'src/staging/blk_00460000_od.cpp':
        s = edit(s, 'void __cdecl DeleteReference(DRef*, int);\n', '')
        return HEADER + edit(s, 'DeleteReference(apRef, 0);',
                              'FnvPending::Disable(reinterpret_cast<::TESObjectREFR*>(apRef), false);')
    return s
