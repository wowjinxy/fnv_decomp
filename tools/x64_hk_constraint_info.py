"""PC CB74D0: one constraint owner update, including transfers during splits."""

from x64_hk_runtime_storage import CONSTRAINT
from x64_hk_union_find import OPS, SPLIT, GROUPS

CONTACT = 'src/havok/physics/dynamics/constraint/contact/hkpsimplecontactconstraintdata.cpp'
MANAGER = 'src/havok/physics/dynamics/collide/hkpsimpleconstraintcontactmgr.cpp'
DATA = 'src/havok/physics/dynamics/constraint/hkpconstraintdata.cpp'
ATOM = 'src/havok/physics/dynamics/constraint/atom/hkpconstraintatom.cpp'
HEADER = '#include "fnv_win32_hk_modifier.h"\n'
ALL = 'hkpModifierConstraintAtom_addAllModifierDataToConstraintInfo'
REMOVE = 'hkpWorldConstraintUtil_removeAndDeleteModifier'


def port_constraint_info(s, path):
    def change(old, new):
        nonlocal s
        if s.count(old) != 1:
            raise ValueError(f'{path}: expected one {old}')
        s = s.replace(old, new)

    def span(start, end, count, new=''):
        nonlocal s
        a = s.index(start)
        b = s.index(end, a)
        if s[a:b].count('// @fnv ') != count:
            raise ValueError(f'{path}: boundary changed at {start}')
        s = s[:a] + new + s[b:]

    if path == 'include/hkpConstraintOwner.h':
        change('struct GenericConstraintAtomScheme;\n', '')
        span('    void AccumulateStats(', '};', 0,
             '    void addConstraintInfo(hkpConstraintInstance* constraint, const hkpConstraintInfo& delta);\n')
        return s
    if path == OPS:
        span('struct Box\n', 'struct S_00dd7d00_Item;', 1, '#include "fnv_win32_hk_constraint_info.inl"\n\n')
        span('struct FUN_00cb7480_node\n', 'namespace fnv_00d282c0 {', 1)
        return s
    if path == MANAGER:
        span('inline void hkpConstraintOwner::subConstraintInfo(', 'inline PhysicsMaterial*', 0)
        return s
    if path == GROUPS:
        span('struct D27690_Atom {', 'struct Base {', 1, '#include "fnv_win32_hk_modifier.inl"\n\n')
        span('struct FUN_00d277f0_node\n', 'struct FUN_00d61840_class {', 1)
        return s
    if path in ('src/staging/blk_00cc0000_o2.cpp', 'src/staging/blk_00ce0000_o2.cpp'):
        declaration = next(line for line in s.splitlines() if line.startswith('void __cdecl ' + REMOVE + '('))
        if not declaration.endswith(';'):
            raise ValueError(f'{path}: expected declaration of {REMOVE}')
        change(declaration, '')
        args = ('result', 'param2', '0x1a') if '00cc' in path else ('instance', 'constraintOwner', '0x1b')
        instance, owner, kind = args
        change(REMOVE + f'({instance}, {owner}, {kind});',
               REMOVE + f'(reinterpret_cast<hkpConstraintInstance*>({instance}), '
               f'reinterpret_cast<hkpConstraintOwner*>({owner}), {kind});')
        return HEADER + s
    if path == DATA:
        span('struct GenericConstraintAtomScheme\n', 'inline void addSolverSchema(', 0)
        return HEADER + s
    if path == 'include/hkpModifierConstraintAtom.h':
        return s.replace('GenericConstraintAtomScheme', 'hkpConstraintInfo')
    if path == ATOM.replace('.cpp', '_rtm_variant.cpp'):
        change('int __cdecl ' + ALL + '(void* modifier, void* cinfo, void* usedFlagsOut);', '')
        return HEADER + s
    if path == ATOM:
        span('struct GenericConstraintAtomScheme\n', '// @fnv 0x00d22120', 0)
        span('int __cdecl ' + ALL, '// @fnv 0x00d21d00', 0, '''int __cdecl ''' + ALL + '''(
    hkpModifierConstraintAtom* modifier, hkpConstraintInfo& info, unsigned char& flags)
{
    int result = 0;
    while (modifier->m_type >= 0x17) {
        result |= modifier->addModifierDataToConstraintInfo(info, flags);
        modifier = modifier->m_pChildAtom;
    }
    return result;
}

''')
        span('void __cdecl hkpConstraintData_getConstraintInfoUtil(', '// Walks the atom chain', 0)
        s = s.replace('GenericConstraintAtomScheme* info', 'hkpConstraintInfo* info')
        change('GenericConstraintAtomScheme& kInfo', 'hkpConstraintInfo& kInfo')
        change('hkpConstraintData_getConstraintInfoUtil(atom, count, &partialInfo);',
               'hkpConstraintData_getConstraintInfoUtil(reinterpret_cast<const hkpConstraintAtom*>(atom), count, &partialInfo);')
        change('info->numSolverElemTemps', 'info->m_iSolverElementTemporaryCount')
        change('info->numSolverResults', 'info->m_iSolverResultCount')
        change('info->sizeOfSchemas', 'info->m_iSchemaByteSize')
        s = HEADER + s.replace('kInfo.sizeOfSchemas', 'kInfo.m_iSchemaByteSize')
    elif path == CONTACT:
        span('struct GenericConstraintAtomScheme\n', '// Exe 0x00d93140:', 0)
        change('GenericConstraintAtomScheme info;', 'hkpConstraintInfo info;')
        change('constraintOwner.AccumulateStats(m_constraint, info);', 'constraintOwner.addConstraintInfo(m_constraint, info);')
    elif path == CONSTRAINT:
        span('struct GenericConstraintAtomScheme\n', 'struct ConstraintRuntimeInfo\n', 0, '''struct hkpConstraintDataInfo : hkpConstraintInfo
{
    hkpConstraintAtom* m_kBridgeAtoms;
    int m_usSizeOfAllAtoms;
};
static_assert(offsetof(hkpConstraintDataInfo, m_kBridgeAtoms) == 0x10);
static_assert(offsetof(hkpConstraintDataInfo, m_usSizeOfAllAtoms) == 0x14);
''')
        change('GenericConstraintAtomScheme info;', 'hkpConstraintInfo info;')
        change('hkpModifierConstraintAtom* __cdecl hkpWorldConstraintUtil_findLastModifier(hkpConstraintInstance* instance);', '')
        change('constraintOwner.AccumulateStats(instance, info);', 'constraintOwner.addConstraintInfo(instance, info);')
        change('reinterpret_cast<GenericConstraintAtomScheme*>(&constraintOwner.m_iMaxSchemaSize)->m_iSchemaByteSize',
               'constraintOwner.m_iSchemaByteSize')
        span('struct ConstraintInfo\n', 'struct RuntimeInfo\n', 0)
        change('    ConstraintInfo info;', '    hkpConstraintDataInfo info;')
        change('PopulateInfo(reinterpret_cast<hkpConstraintDataInfo&>(info))', 'PopulateInfo(info)')
        change('entry.atoms = info.atoms;', 'entry.atoms = info.m_kBridgeAtoms;')
        change('entry.atomSize = info.atomSize;', 'entry.atomSize = static_cast<unsigned short>(info.m_usSizeOfAllAtoms);')
        change('unsigned char ' + ALL + '(hkpConstraintAtom*, ConstraintInfo*, unsigned char*);', '')
        change(ALL + '(reinterpret_cast<hkpConstraintAtom*>(constraint->m_constraintModifiers), &info, &flags)',
               'static_cast<unsigned char>(' + ALL + '(constraint->m_constraintModifiers, info, flags))')
        s = HEADER + s
        change('info.runtimeBytes +=', 'info.m_iSchemaByteSize +=')
        change('    void AccumulateStats(hkpConstraintInstance*, ConstraintInfo*);\n', '')
        change('reinterpret_cast<Island*>(constraint->m_owner)->AccumulateStats(constraint, &info);',
               'constraint->m_owner->addConstraintInfo(constraint, info);')
    elif path == SPLIT:
        span('struct FUN_00cb7480_node\n', 'inline void* operator new(size_t, void* p)', 0)
        span('struct Box\n', 'class S_00dd7d00_Bool', 0)
        span('__forceinline int SplitIsland_largerContribution(', '#include "fnv_win32_hk_connectivity.inl"', 0)
        span('struct SplitIsland_H44\n', 'struct SplitIsland_Target;', 0)
        change('struct SplitIsland_H44;\n', '')
        change('// The shared layout does not yet name these constraint-transfer totals at +0x0c, +0x10 and +0x14.\n', '')
        s = s.replace('SplitIsland_H44', 'hkpConstraintInfo')
        fields = ('m_iMaxSchemaSize', 'm_iSchemaByteSize', 'm_iSolverResultCount', 'm_iSolverElementTemporaryCount')
        for i, (old, field) in enumerate(zip(('f00', 'f04', 'f06', 'f08'), fields)):
            s = s.replace('info.' + old, 'info.' + field)
            if i:
                change(f'((int*)island)[{i + 2}] -= info.{field}', f'island->{field} -= info.{field}')
        change('h.f00 = currentIsland->m_iMaxSchemaSize;', 'h.m_iMaxSchemaSize = currentIsland->m_iMaxSchemaSize;')
        change('el->AccumulateStats((void*)y->f00, (GenericConstraintAtomScheme&)h);',
               'el->addConstraintInfo(reinterpret_cast<hkpConstraintInstance*>(y->f00), h);')
    else:
        return s
    return '#include "hkpConstraintInfo.h"\n' + s
