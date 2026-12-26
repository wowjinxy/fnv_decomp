"""Bind verified Win32 agent pairs, sector ownership and removal call sites."""
from x64_hk_entry import CONTACT
from x64_hk_tim import AGENT, WORLD

MACHINE = 'src/havok/physics/collide/agent3/machine/nn/hkpagentnnmachine.cpp'
BROAD = WORLD + 'util/broadphase/hkpentityentitybroadphaselistener.cpp'
MT = WORLD + 'simulation/multithreaded/hkpmultithreadedsimulation.cpp'
OPS = WORLD + 'util/hkpworldoperationutil.cpp'
FILTER = 'src/havok/physics/dynamics/collide/filter/constraint/hkpconstraintcollisionfilter.cpp'
SYSTEM = 'src/havok/physics/utilities/collide/filter/constrainedsystem/hkpconstrainedsystemfilter.cpp'
ENTRIES = 'src/staging/blk_00d00000_o2.cpp'
HEADER = '#include "fnv_win32_hk_pair.h"\n'


def port_contact_pair(s, path):
    def swap(old, new, count=1):
        nonlocal s
        assert s.count(old) == count, (path, old)
        s = s.replace(old, new)

    def span(start, end, count, new=''):
        nonlocal s
        a = s.index(start)
        b = s.index(end, a)
        assert s[a:b].count('// @fnv ') == count
        s = s[:a] + new + s[b:]

    def find(a, b):
        return ('::FindEntryValue(reinterpret_cast<const hkpLinkedCollidable*>(' + a +
                '), reinterpret_cast<const hkpLinkedCollidable*>(' + b + '))')

    if path == MACHINE:
        swap('void* __cdecl FindEntryValue(hkpLinkedCollidable* apFirst, hkpLinkedCollidable* apSecond)',
             'hkpAgentNnEntry* __cdecl FindEntryValue(const hkpLinkedCollidable* apFirst, const hkpLinkedCollidable* apSecond)')
        swap('hkpLinkedCollidable* pSmaller;', 'const hkpLinkedCollidable* pSmaller;')
        swap('hkpLinkedCollidable* pOther;', 'const hkpLinkedCollidable* pOther;')
        ret = 'reinterpret_cast<const hkpLinkedCollidable::CollisionKeyEntry*>(pSmaller->m_collisionEntries.m_data)[i].m_pAgentEntry'
        swap('return ' + ret + ';', 'return reinterpret_cast<hkpAgentNnEntry*>(' + ret + ');')
    elif path == ENTRIES:
        span('struct FUN_00d081e0_ret\n', '// @fnv 0x00d08370', 1, '#include "fnv_win32_hk_pair_lookup.inl"\n')
    elif path == AGENT:
        span('struct S_00cc10b0_World\n', 'struct EventRecord\n', 2, '#include "fnv_win32_hk_pair_remove.inl"\n')
        span('struct Island\n', 'struct SelectorTarget\n', 1)
    elif path == MT:
        swap('char* FindEntryValue(char* a, char* b);', '')
        swap('void hkpWorldAgentUtil_removeAgent(char* p);', '')
        swap('char* r = FindEntryValue(pFirstRec, pSecondRec);', 'auto* r = ' + find('pFirstRec', 'pSecondRec') + ';')
        swap('Agent* __cdecl FindEntryValue(Body*, Body*);', '')
        swap('void __cdecl hkpWorldAgentUtil_removeAgentAndItsToiEvents(Agent*);', '')
        swap('Agent* agent = FindEntryValue(a, b);', 'auto* agent = ' + find('a', 'b') + ';')
    elif path == BROAD:
        swap('D10860Agent* __cdecl FindEntryValue(const D10860Collidable* collA, const D10860Collidable* collB);', '')
        swap('void __cdecl hkpWorldAgentUtil_removeAgent(D10860Agent* agent);', '')
        swap('D10860Agent* agent = FindEntryValue(collA, collB);', 'auto* agent = ' + find('collA', 'collB') + ';')
    elif path == FILTER:
        swap('int __cdecl CallA(void* a, void* b);', '')
        swap('void __cdecl CallB(void* agent);', '')
        swap('void* pResult = (void*)CallA(', 'auto* pResult = FindEntryValue(')
        swap('CallB(pResult);', 'hkpWorldAgentUtil_removeAgentAndItsToiEvents(pResult);')
    elif path == SYSTEM:
        swap('int __cdecl CallA(void*, void*);', '')
        swap('void __cdecl CallB(void*);', '')
        swap('void* obj =\n            reinterpret_cast<char*>(CallA(reinterpret_cast<char*>(a) + 0x10, reinterpret_cast<char*>(b) + 0x10));',
             'auto* obj = FindEntryValue(&static_cast<hkpEntity*>(a)->m_kCollidable, &static_cast<hkpEntity*>(b)->m_kCollidable);')
        swap('CallB(obj);', 'hkpWorldAgentUtil_removeAgentAndItsToiEvents(obj);')
    elif path == WORLD + 'hkpworld.cpp':
        swap('int __cdecl FindEntryValue(const void*, const void*);', '')
        swap('FindEntryValue(secondaryA, secondaryB)', find('secondaryA', 'secondaryB'))
        swap('void hkpWorldAgentUtil_removeAgentAndItsToiEvents(Agent*);', '')
        swap('void __cdecl hkpWorldAgentUtil_removeAgentAndItsToiEvents(S96_Constraint*);', '')
        for expr in ('c', 'entry.agent'):
            swap('hkpWorldAgentUtil_removeAgentAndItsToiEvents(' + expr + ');',
                 '::hkpWorldAgentUtil_removeAgentAndItsToiEvents(reinterpret_cast<hkpAgentNnEntry*>(' + expr + '));')
        getter = 'hkpLinkedCollidable_getCollisionEntriesDeterministicUnchecked_00d081e0()'
        swap('hkArray<struct CollisionAgentEntry>* ' + getter + ';', '')
        for owner in ('((CollisionObject*)&entity->m_kCollidable)', 'collidable'):
            swap('hkArray<CollisionAgentEntry>* agents = ' + owner + '->' + getter + ';',
                 'auto* agents = reinterpret_cast<const hkArray<CollisionAgentEntry>*>('
                 '&entity->m_kCollidable.getCollisionEntriesDeterministicUnchecked());')
    elif path == OPS:
        span('struct S00cb3ee0_Sub\n', 'void hkAgentNnMachine_CopyAndRelinkAgentEntry(int', 0)
        swap('S00cb3ee0_Holder* h = ((S00cb3ee0_Sub*)((char*)a2 + 0x10))->hkpLinkedCollidable_getCollisionEntriesDeterministicUnchecked_00d081e0();',
             'auto* h = reinterpret_cast<const S00cb3ee0_Holder*>(&reinterpret_cast<hkpEntity*>(a2)->m_kCollidable.getCollisionEntriesDeterministicUnchecked());')
        swap('PickIslandByValue(e->item, *(int*)(a2 + 0xcc), *(int*)(esi + 0xcc)) == *(int*)(a2 + 0xcc)',
             'PickIslandByValue(reinterpret_cast<void*>(e->item), reinterpret_cast<hkpEntity*>(a2)->m_simulationIsland, '
             'reinterpret_cast<hkpEntity*>(esi)->m_simulationIsland) == reinterpret_cast<hkpEntity*>(a2)->m_simulationIsland')
    elif path == CONTACT + 'hkpsavecontactpointsutil.cpp':
        swap('extern "C" int PickIslandByValue(void* p5, int a, int b);', '')
        swap('PickIslandByValue(entry, ecx0_2, w4_2)',
             'reinterpret_cast<unsigned>(PickIslandByValue(entry, entityA->m_simulationIsland, entityB->m_simulationIsland))')
    else:
        return s
    return HEADER + s
