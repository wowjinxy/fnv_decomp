"""Win32 constraint ownership and world notifications, PC 010CCEBC/010CCF28."""

from x64_hk_union_find import ISLAND, OPS, SPLIT, WORLD

HEADER = '#include "fnv_win32_hk_constraint_ops.h"\n'
ADD = 'hkpWorldOperationUtil_addConstraintToCriticalLockedIsland'
REMOVE = 'hkpWorldOperationUtil_removeConstraintFromCriticalLockedIsland'
IMMEDIATE = 'hkpWorldOperationUtil_addConstraintImmediately'


def port_constraint_owner(s, path):
    def change(old, new):
        nonlocal s
        if s.count(old) != 1:
            raise ValueError(f'{path}: expected one {old}')
        s = s.replace(old, new)

    if path == 'include/hkpSimulationIsland.h':
        change('    void nullsub_10();', '''    void nullsub_10();
    void addConstraintToCriticalLockedIsland(hkpConstraintInstance*) override;
    void removeConstraintFromCriticalLockedIsland(hkpConstraintInstance*) override;
    void addCallbackRequest(hkpConstraintInstance*, int) override;''')
    elif path == ISLAND:
        a, b = s.index('struct S_00d070c0_Inner'), s.index('struct FUN_00d07130Arg')
        assert s[a:b].count('// @fnv ') == 2
        s = s[:a] + s[b:]
        a, b = s.index('// @fnv 0x00d07100'), s.index('struct S_00d074c0_Heap')
        assert s[a:b].count('// @fnv ') == 1
        s = s[:a] + s[b:]
    elif path == SPLIT:
        # The typed entity header is already used here. Keep the struct
        # views of hkpEntity in the original constructor unit undisturbed.
        return s + '\n#include "fnv_win32_hk_constraint_owner.inl"\n'
    elif path == WORLD + 'util/hkpworldcallbackutil.cpp':
        change('virtual void v2(unsigned a1);', 'virtual void v2(hkpConstraintInstance* a1);')
        change('fireConstraintRemoved(hkpWorld* pOwner, DWORD constraint)',
               'fireConstraintRemoved(hkpWorld* pOwner, hkpConstraintInstance* constraint)')
        change('fireConstraintAdded(::hkpWorld* owner, void* constraint)',
               'fireConstraintAdded(::hkpWorld* owner, hkpConstraintInstance* constraint)')
        return HEADER + s
    elif path == WORLD + 'util/hkpworldconstraintutil.cpp':
        return HEADER + s
    elif path == OPS:
        for declaration in (
            'void hkpWorldConstraintUtil_addConstraint(int first, int second);',
            'void hkpWorldCallbackUtil_fireConstraintAdded(int first, int constraint);',
            'void __cdecl hkpWorldConstraintUtil_addConstraint(hkpWorld* object, int* value);',
            'void __cdecl hkpWorldCallbackUtil_fireConstraintAdded(hkpWorld* object, int* constraint);',
            'void hkpWorldCallbackUtil_fireConstraintRemoved(hkpWorld* ctx, void* constraint);',
            'void hkpWorldConstraintUtil_removeConstraint(void* p);',
            'void __cdecl hkpWorldCallbackUtil_fireConstraintRemoved(hkpWorld* world, hkpConstraintInstance* constraint);',
            'void __cdecl hkpWorldConstraintUtil_removeConstraint(hkpConstraintInstance* entity);',
            'void ' + IMMEDIATE + '(hkpWorld* s, void* constraint, int fireCallbacks);',
        ):
            change(declaration, '')
        change(ADD + '(int first, int constraint)', ADD + '(hkpWorld* first, hkpConstraintInstance* constraint)')
        change(REMOVE + '(hkpWorld* ctx, void* constraint)', REMOVE + '(hkpWorld* ctx, hkpConstraintInstance* constraint)')
        change('int* __cdecl ' + IMMEDIATE + '(hkpWorld* object, int* constraint,',
               'hkpConstraintInstance* __cdecl ' + IMMEDIATE + '(hkpWorld* object, hkpConstraintInstance* constraint,')
        for arg in ('first', 'object'):
            call = 'hkpWorldConstraintUtil_addConstraint(' + arg + ', constraint);'
            change(call, 'fnv_00d27ac0::' + call)
        change(IMMEDIATE + '(pForm, e, 0);', IMMEDIATE + '(pForm, reinterpret_cast<hkpConstraintInstance*>(e), 0);')
        return HEADER + s
    elif path == WORLD + 'hkpworld.cpp':
        change('extern void* __cdecl ' + IMMEDIATE + '(Mgr*, Item*, unsigned int);', '')
        change(IMMEDIATE + '(this, constraint, 1);', IMMEDIATE + '(reinterpret_cast<hkpWorld*>(this), '
               'reinterpret_cast<hkpConstraintInstance*>(constraint), 1);')
        return HEADER + s
    elif path == WORLD + 'commandqueue/hkpphysicscommandmachine.cpp':
        for op in (ADD, REMOVE):
            change('void ' + op + '(int, CommandObject*);', '')
        change(ADD + '(a, x);', ADD + '(reinterpret_cast<hkpWorld*>(a), reinterpret_cast<hkpConstraintInstance*>(x));')
        change(REMOVE + '(ctx, begin->x);',
               REMOVE + '(reinterpret_cast<hkpWorld*>(ctx), reinterpret_cast<hkpConstraintInstance*>(begin->x));')
        return HEADER + s
    elif path == 'src/staging/blk_00de0000_o2.cpp':
        change('void __cdecl ' + ADD + '(void* pkItem, DF25D0Owner* constraint);', '')
        change(ADD + '(pkItem, pkOwner);',
               ADD + '(static_cast<hkpWorld*>(pkItem), reinterpret_cast<hkpConstraintInstance*>(pkOwner));')
        return HEADER + s
    elif path == 'src/havok/physics/dynamics/constraint/chain/hkpconstraintchaininstance.cpp':
        change('struct FUN_00cb3da0\n{\n    static void ' + REMOVE + '(void*, void*);\n};', '')
        change('FUN_00cb3da0::' + REMOVE + '(w, this);', REMOVE + '(reinterpret_cast<hkpWorld*>(w), this);')
        return HEADER + s
    return s
