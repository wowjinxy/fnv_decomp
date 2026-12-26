"""PC CB74D0: one constraint owner update, including transfers during splits."""

from x64_hk_runtime_storage import CONSTRAINT
from x64_hk_union_find import OPS, SPLIT

CONTACT = 'src/havok/physics/dynamics/constraint/contact/hkpsimplecontactconstraintdata.cpp'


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
        return s
    if path == CONTACT:
        span('struct GenericConstraintAtomScheme\n', '// Exe 0x00d93140:', 0)
        change('GenericConstraintAtomScheme info;', 'hkpConstraintInfo info;')
        change('constraintOwner.AccumulateStats(m_constraint, info);', 'constraintOwner.addConstraintInfo(m_constraint, info);')
    elif path == CONSTRAINT:
        span('struct GenericConstraintAtomScheme\n', 'struct hkpConstraintDataInfo :', 0,
             'struct GenericConstraintAtomScheme : hkpConstraintInfo {};\n')
        change('constraintOwner.AccumulateStats(instance, info);', 'constraintOwner.addConstraintInfo(instance, info);')
        change('reinterpret_cast<GenericConstraintAtomScheme*>(&constraintOwner.m_iMaxSchemaSize)->m_iSchemaByteSize',
               'constraintOwner.m_iSchemaByteSize')
        span('struct ConstraintInfo\n', 'struct RuntimeInfo\n', 0, '''struct ConstraintInfo : hkpConstraintInfo
{
    hkpConstraintAtom* atoms;
    unsigned short atomSize;
};
static_assert(offsetof(ConstraintInfo, atoms) == 0x10 && offsetof(ConstraintInfo, atomSize) == 0x14);
''')
        change('info.runtimeBytes +=', 'info.m_iSchemaByteSize +=')
        change('    void AccumulateStats(hkpConstraintInstance*, ConstraintInfo*);\n', '')
        change('reinterpret_cast<Island*>(constraint->m_owner)->AccumulateStats(constraint, &info);',
               'constraint->m_owner->addConstraintInfo(constraint, info);')
    elif path == SPLIT:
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
