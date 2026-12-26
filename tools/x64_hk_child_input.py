"""Rejoin the two child-agent variants with the Win32 DA49B0 provider."""
import re

from x64_hk_interpolate import INIT
from x64_hk_transformed import PROCESS

HEADER = '#include "fnv_win32_hk_child_input.h"\n'


def port_child_input(s, path):
    if path == INIT:
        signature = 'static __declspec(noinline) void hkAgent1nMachine_initInputAtTime('
        if s.count(signature) != 1:
            raise ValueError(path)
        return HEADER + s.replace(signature, '__declspec(noinline) void __cdecl hkAgent1nMachine_initInputAtTime(')
    if path != PROCESS:
        return s

    # The two loops read the router's heap at +10 for 512-byte sectors
    # and four-byte sector pointers. Separate numTim profiling stays intact.
    for old, new in (
        ('return Y1::GetMonitorStream().heap();', 'return ::hkMemoryRouter::getInstance().heap();'),
        ('return Q0::GetMonitorStream().heap();', 'return ::hkMemoryRouter::getInstance().heap();'),
        ('Y1::GetMonitorStream().heap().blockAlloc(SECTOR_SIZE)',
         '::hkMemoryRouter::getInstance().heap().blockAlloc(SECTOR_SIZE)'),
        ('Y1::GetMonitorStream().heap().blockFree(p, SECTOR_SIZE)',
         '::hkMemoryRouter::getInstance().heap().blockFree(p, SECTOR_SIZE)'),
        ('Q184::GrowArrayCapacity(alloc, this, newSize, sizeof(T));',
         '::hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));'),
        ('#include "../../../../../../../include/hkMemoryAllocator.h"',
         '#include "hkMemoryRouter.h"\nstatic_assert(offsetof(hkMemoryRouter, m_heap) == 0x10);'),
        ('inline int hkpAgent1nSector::getCapacity()',
         'static_assert(hkpAgent1nSector::SECTOR_SIZE == 512 && sizeof(hkpAgent1nSector*) == 4);\n'
         'inline int hkpAgent1nSector::getCapacity()'),
    ):
        if s.count(old) != 1:
            raise ValueError(old)
        s = s.replace(old, new)

    for helper, context, step, record, a, b, source, mgr, temp, ta, tb in (
        ('CreateAgentInputWithTemporaryBodies', 'GskAgentInput', 'm_pStepInfo',
         'MachineAgentInputLocalForm', 'm_pBodyA', 'm_pBodyB', 'm_pRayCastInput', 'm_pContactManager',
         'AgentProcessingBodyTemp', 'm_kTransformA', 'm_kTransformB'),
        ('Q54', 'Q44', 'q64', 'Q41', 'q72', 'q65', 'q34', 'q59', 'Q58', 'q172', 'q173'),
    ):
        start = s.index('void ' + helper + '(')
        end = s.index('\n}', start)
        old = s[s.index('\n{', start):end]
        if old.count('ComputeTransformAtTime(') != 2 or s.count(helper + '(') != 3:
            raise ValueError(helper)
        s = s[:start] + f'''void {helper}({record}& in, {temp}& temp, {record}& out)
{{
    static_assert(offsetof({context}, {step}) == 0x50);
    static_assert(offsetof({record}, {a}) == 0 && offsetof({record}, {b}) == 4 &&
                  offsetof({record}, {source}) == 12 && offsetof({record}, {mgr}) == 16 &&
                  offsetof({record}, m_kTransform) == 0x20 && sizeof({record}) == 0x60);
    static_assert(offsetof({temp}, {a}) == 0 && offsetof({temp}, {b}) == 0x10 &&
                  offsetof({temp}, {ta}) == 0x20 && offsetof({temp}, {tb}) == 0x60 &&
                  sizeof({temp}) == 0xa0 && alignof({temp}) == 16);
    ::hkAgent1nMachine_initInputAtTime(reinterpret_cast<DaDest*>(&temp),
        reinterpret_cast<DaSource*>(&in), &out);''' + s[end:]
    for view in ('AgentTransform', 'Q28'):
        # Both transformed-shape blocks read A then B, including the
        # variant where only B was passed through CFE1D0.
        pattern = (r'input\.m_kTransform\.SetMulInverse\(reinterpret_cast<const ' + view +
                   r'&>\(\(\*modifiedBodyAPtr\)->getTransform\(\)\),\s*reinterpret_cast<const ' +
                   view + r'&>\(\(\*modifiedBodyBPtr\)->getTransform\(\)\)\);')
        s, count = re.subn(pattern, '''reinterpret_cast<hkTransform&>(input.m_kTransform).hkTransform_setMulInverseMul(
                    (*modifiedBodyAPtr)->getTransform(), (*modifiedBodyBPtr)->getTransform());''', s)
        if count != 2:
            raise ValueError(view)
    return HEADER + s
