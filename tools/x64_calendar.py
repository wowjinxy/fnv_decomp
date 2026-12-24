"""Connect the native game clock to the form index and its actual callers."""

import re

# Only redirect receivers identified as the singleton at 0x011de7b8. Numerous
# non-calendar structures share these guessed class and accessor names.
_RECEIVER = (r'(?:g_calendar|g_011de7b8|(?:VATSCreate)?DAT_011de7b8|calendarState|'
             r'batchCalendar|xkCalendar|pathCalendar|g_GameClock|travelCalendar|g_11de7b8|'
             r'xg_Calendar|g_sandboxTimerGlobal)')
_ACCESS = re.compile(
    r'(?<![\w.])(?:(?:fnv_00900830::)?' + _RECEIVER + r'\.|'
    r'\(\((?:Clock96|Clock8db4|FUN_00867da0_shell|G67|KillSupport::Obj867)\*\)'
    r'&(?:KillSupport::)?' + _RECEIVER + r'\)->)(\w+)\(')
_METHODS = {
    'Calendar_InitGlobals': 'Initialize', 'ZeroSixInts': 'Reset',
    'Menu_SetRenderedMenu': 'Invalidate', 'FUN_00867a40': 'Update', 'Update': 'Update',
    'Calendar_GetYear': 'Year', 'GetCurrentMonth': 'Month', 'FUN_00867d20': 'Month',
    'FUN_00867d60': 'Day', 'GetGameTime': 'Hour', 'FUN_00867da0': 'Hour', 'GetHours': 'Hour',
    'FUN_00867950': 'Scale', 'GetGameTimeScale': 'Scale', 'GetDaysPassed': 'DaysPassed',
    'GetGameDayOfWeek': 'Weekday', 'FUN_00867ef0': 'Weekday',
    'Calendar_GetDayOfWeekString': 'WeekdayText', 'Calendar_GetSeason': 'Season',
    'FUN_00867e30': 'HoursPassed', 'GetGameHoursPassed': 'HoursPassed',
    'Calendar_GetMinutesPassed': 'MinutesPassed',
    'GetCount': 'Rollovers', 'GetLimit': 'Hour', 'GetTime': 'Hour',
    'Scale': 'Scale', 'f867e30': 'HoursPassed', 'GetDays': 'HoursPassed',
}
# Upstream identifies the existing float clock snapshot at 0x011e0358.
_SNAPSHOT = '''    g_f5920GameTime = DAT_011de7b8.FUN_00867da0();
    DAT_011e035c = DAT_011de7b8.Calendar_GetYear();
    DAT_011a39c4 = DAT_011de7b8.FUN_00867d20();
    DAT_011e0360 = DAT_011de7b8.FUN_00867d60();'''


def calendar_owner(source):
    # Retain unrelated 0x0086a460 and 0x008aced0 in their original unit.
    first = source.index('// @fnv 0x0086a460')
    end = source.index('// @fnv 0x00867950')
    other = source.index('struct FUN_008aced0_cv')
    last = source.index('// @fnv 0x00867a20')
    return ('#include "fnv_calendar.inl"\n'
            '#include "calendar_types_DAYS_OF_THE_WEEK.h"\n'
            '#include "calendar_types_Calendar.h"\n' +
            source[first:end] + source[other:last])


def port_calendar(source, path):
    if not path.endswith('.cpp'):
        return source
    if path == 'src/fallout/misc/calendar.cpp':
        return calendar_owner(source)
    if path == 'src/generated/global_object_initializers.cpp':
        return source.replace('GlobalObject_008677d0 g_011de7b8;', '')
    if path == 'src/staging/blk_00860000_od.cpp':
        first = source.index('void __fastcall Menu_SetRenderedMenu(void*);')
        source = source[:first] + source[source.index('struct FUN_00869600_Class', first):]
        first = source.index('struct FUN_00867890_shell')
        source = source[:first] + source[source.index('struct Arr\n', first):]
    if path == 'src/staging/blk_004a0000_od.cpp':
        source = source.replace('extern "C" const short DAT_01188ecc[];', '')
        source = source.replace('DAT_01188ecc[', '::FnvTime::MonthLengths[')
        source = source.replace('short __cdecl GetShortFromTable(int index)\n{\n    if (index >= 0xc)',
                                'unsigned short __cdecl GetShortFromTable(int index)\n{\n    if (unsigned(index) >= 12)')
        return '#include "fnv_calendar_api.h"\n' + source
    if not any(name in source for name in ('011de7b8', 'g_calendar', 'calendarState',
                                            'batchCalendar', 'pathCalendar', 'xkCalendar')):
        return source
    if path == 'src/fallout_shared/tesdatahandler.cpp':
        source = source.replace('((Calendar*)g_TES)->ResetCachedValues();', 'g_TES->ResetCachedValues();')
        source = source.replace('g_calendar.Calendar_InitGlobals();', '''if (!::FnvTime::Initialize()) {
        DAT_011c3f30 = nullptr;
        bSaveLoad = false;
        return false;
    }''')
    elif path == 'src/fallout/ai/processlists.cpp':
        if source.count(_SNAPSHOT) != 2:
            raise ValueError('Missing AI time snapshot')
        source = source.replace(_SNAPSHOT, '    ::FnvTime::Snapshot();')
        source = source.replace('extern int DAT_011e035c;', 'extern unsigned DAT_011e035c;')
        source = source.replace('extern int DAT_011a39c4;', 'extern unsigned DAT_011a39c4;')
        source = source.replace('extern bool DAT_011e0360;', 'extern signed char DAT_011e0360;')
    elif path.endswith('/sandboxpackage.cpp'):
        # 009611e0 reads the rollover count (+18), not global 39.
        source = source.replace('g_calendar.GetDaysPassed()', '::FnvTime::Rollovers()')
    elif path.endswith('/tesnpc.cpp'):
        source = source.replace('GetCalendarDay(&g_calendar)', '::FnvTime::Day()')
    elif path.endswith('/tesqueststage.cpp'):
        source = source.replace('g_calendar.GetCurrentMonth()', 'static_cast<CALENDAR_MONTH>(::FnvTime::Month())')
    elif path.endswith('/middlelowprocess.cpp'):
        source = source.replace('DAT_011de7b8.IsSet()', '::FnvTime::Day()')
    elif path.endswith('/sleepwaitmenu.cpp'):
        source = source.replace('DAT_011de7b8.Calendar_GetDateString().String()', '::FnvTime::Date().text')
    elif path.endswith('/mapmenu.cpp'):
        source = source.replace('(const char*)calendarState.Calendar_GetDateString()', '::FnvTime::Date().text')
    if path.endswith(('/lowprocess.cpp', '/packagelist.cpp', '/tesqueststage.cpp')):
        # The relocation points to 00867d60 (day), not 0086a460.
        source = source.replace('g_calendar.GetGameHour()', '::FnvTime::Day()')
    source = _ACCESS.sub(lambda m: '::FnvTime::' + _METHODS[m[1]] + '(', source)
    if '::FnvTime::' in source:
        source = '#include "fnv_calendar_api.h"\n' + source
    return source
