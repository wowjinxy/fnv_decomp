"""Bind the two Win32 world methods to their original queue implementations."""

from x64_hk_system import WORLD

QUEUE = WORLD + 'util/hkpworldoperationqueue.cpp'


def port_contact_pending(s, path):
    if path == 'include/hkpWorld.h':
        method = '    void ExecutePendingOperations();'
        assert s.count(method) == 1
        return s.replace(method, '    friend struct FnvContactWorldDispatch;\n' + method)
    if path == WORLD + 'hkpworld.cpp':
        for begin, end, address, call in (
            ('struct FUN_00cf7c10 {', 'struct FUN_00c91180_Class {', '00c91120',
             'void FUN_00c91120::ExecutePendingOperations() { FnvContactWorldDispatch::operations(reinterpret_cast<hkpWorld*>(this)); }'),
            ('struct FUN_00cf7ae0_Class {', 'struct S_00cf7540_Ref {', '00c91140',
             'void FUN_00c91140_Class::UpdateFields_00c91140() { FnvContactWorldDispatch::bodies(reinterpret_cast<hkpWorld*>(this)); }')
        ):
            start = s.index(begin)
            stop = s.index(end, start)
            old = s[start:stop]
            assert old.count('// @fnv ') == 1 and '// @fnv 0x' + address in old
            # Preserve the split views used by older callers (notably DD0460).
            keep = old[old.index('struct FUN_' + address):old.index('// @fnv ')]
            s = s[:start] + '#include "fnv_win32_hk_pending.h"\n' + keep + call + '\n\n' + s[stop:]
    elif path == QUEUE:
        assert 'void Pending::DrainPendingPhysicsOperations()' in s
        assert 'void S_00cf7ae0::hkpWorldOperationQueue_executeAllPendingBodyOperations()' in s
        s += '\n#include "fnv_win32_hk_pending.inl"\n'
    return s
