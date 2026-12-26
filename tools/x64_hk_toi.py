"""Win32 time of impact queue: D935BE, D93972 and D035B9 -> D02E70."""
from x64_hk_process_input import MULTI, SECTOR


def port_toi(s, path):
    if path not in (MULTI, SECTOR):
        return s

    def change(old, new):
        nonlocal s
        if s.count(old) != 1:
            raise ValueError(f'{path}: recheck {old}')
        s = s.replace(old, new)

    method = 'hkpMultiThreadedSimulation_addToiEventWithCriticalSectionLock'
    if path == SECTOR:
        change('int toiQueue;', 'CRITICAL_SECTION toiLock;')
        change('void ' + method + '(Output *, Entry *, int *);', '')
        for obj, agent in [('physics', 'current'), ('tl->physics', 'entry')]:
            change(f'{obj}->{method}(&output, {agent}, &{obj}->toiQueue);',
                   f'reinterpret_cast<FnvToiSimulation*>({obj})->addToiEventWithCriticalSectionLock('
                   f'&output, {agent}, &{obj}->toiLock);')
        s += '''
static_assert(offsetof(Physics, toiLock) == 0x100);
static_assert(offsetof(Entry, manager) == 8 && offsetof(Entry, quality) == 12 && offsetof(Entry, bodyB) == 20);
static_assert(offsetof(Output, toi) == 0x3010 && offsetof(Toi, time) == 0x20 && sizeof(Toi) >= 0x70);
'''
    else:
        a = s.index('struct Logger\n')
        b = s.index('#include "hkErrStream.h"', a)
        if 'extern Logger* DAT_01268360;' not in s[a:b]:
            raise ValueError(path)
        s = s[:a] + '#include "hkError.h"\nextern hkError* DAT_01268360;\n' + s[b:]
        a = s.index('struct FUN_00d02e70_cls\n')
        b = s.index('// @fnv 0x00d02e70', a)
        if method not in s[a:b] or '// @fnv ' in s[a:b]:
            raise ValueError(path)
        s = s[:a] + '''static_assert(sizeof(Event) == 0x70 && offsetof(Event, mat50) == 0x50);
static_assert(offsetof(ObjectLink, subTable80) == 0x80 && offsetof(EventMeta, begin10) == 0x10);
''' + s[b:]
        change('void FUN_00d02e70_cls::' + method +
               '(char* processOutput, EventMeta* entry, CRITICAL_SECTION* criticalSection)\n{',
               '''void FnvToiSimulation::addToiEventWithCriticalSectionLock(void* output, void* agent, void* lock)
{
    auto* processOutput = static_cast<char*>(output);
    auto* entry = static_cast<EventMeta*>(agent);
    auto* criticalSection = static_cast<CRITICAL_SECTION*>(lock);''')
        change('DAT_01268360->Log(1, 0xf0323454,', 'DAT_01268360->message(hkError::MESSAGE_WARNING, 0xf0323454,')
        change('(entry->unk0c << 6)', '(entry->unk0c * 64)')
        for body in ('b10', 'b14'):
            change(f'{body} + {body}[0x10]', f'{body} + static_cast<signed char>({body}[0x10])')
        change('int f100;\n\n    void ' + method + '(Output*, Agent*, void*);', 'CRITICAL_SECTION toiLock;')
        change(method + '(&out, agent, &f100);',
               'reinterpret_cast<FnvToiSimulation*>(this)->addToiEventWithCriticalSectionLock(&out, agent, &toiLock);')
        s += '''
static_assert(offsetof(Stepper, toiLock) == 0x100);
static_assert(offsetof(Agent, manager) == 8 && offsetof(Agent, kind) == 12 && offsetof(Agent, dataB) == 20);
static_assert(offsetof(OutputBase, toi) == 0x3010 && offsetof(ToiResult, time) == 0x20 && sizeof(ToiResult) >= 0x70);
'''
    return '#include "fnv_win32_hk_toi.h"\n' + s
