"""Win32 owners of CE9BA0..CE9E90. Keep matching-only copies out of the native link."""

ROOT = 'src/havok/animation/ragdoll/utils/hkaragdollutils'
BASE = ROOT + '.cpp'
CHILD = ROOT + '_fpfast_variant.cpp'
OTHER = ROOT + '_gs_ehsc_nogs_noehsc_variant.cpp'
FIRST = ROOT + '_gs_nogs_noehsc_variant.cpp'
SECOND = ROOT + '_gs_nogs_variant.cpp'


def port_ragdoll(source, path):
    if path not in (BASE, CHILD, OTHER, FIRST, SECOND):
        return source

    def change(old, new):
        nonlocal source
        if source.count(old) != 1:
            raise ValueError(f'Review ragdoll in {path}: {old}')
        source = source.replace(old, new)

    def region(start, end, text=''):
        nonlocal source
        a = source.index(start)
        b = source.index(end, a)
        source = source[:a] + text + source[b:]

    # Matching variants repeat CEA7C0 and CEA030; units.json assigns
    # both to the base unit, including the bad-count diagnostic.
    if path in (OTHER, FIRST, SECOND, CHILD):
        addr = '00cea030' if path == CHILD else '00cea7c0'
        a = source.index('// @fnv 0x' + addr)
        b = source.index('\n}', a) + 2
        source = source[:a] + source[b:]
    if path == OTHER:
        return source

    source = '#include "fnv_win32_ragdoll.h"\n' + source
    if path == BASE:
        change('static bool _isConstraintSupported(Obj* constraint, bool warnIfNot) throw()',
               'bool FnvRagdoll::supported(hkpConstraintInstance* constraint, bool warnIfNot)')
        change('int val = constraint->inner->getSomething();', 'int val = constraint->m_data->getType();')
        change('_isConstraintSupported(obj, true);',
               'FnvRagdoll::supported(reinterpret_cast<hkpConstraintInstance*>(obj), true);')
        # MSVC already aligns the data following the vfptr to 16 bytes.
        change('// @fnv 0x00ce9880', '''static_assert(offsetof(Body, m_pCollisionShape) == 0x10);
static_assert(offsetof(Body, m_bFlag) == 0xe8);
static_assert(offsetof(Body, m_kMotionTransform) == 0xf0);
static_assert(offsetof(Body, m_vCenterOfMass1) == 0x140);
static_assert(sizeof(hkQsXform) == 48 && offsetof(hkQsXform, m_rotation) == 16
              && offsetof(hkQsXform, m_vScale) == 32);
// @fnv 0x00ce9880''')
        region('        reinterpret_cast<LogText*>(&message)', '        DAT_01268360->message', '''        message.ProcessAndReturnValue_00cc01c0("Expecting ")
            .WriteInt(nodeCount - 1)
            .ProcessAndReturnValue_00cc01c0(" constraints, not ")
            .WriteInt(linkCount)
            .ProcessAndReturnValue_00cc01c0(". Can't create rag doll");
''')
        change('messageStorage), DAT_010cbd34, 0x144);', 'messageStorage), FnvRagdoll::path, 0x144);')
        return source + '''
int FnvRagdoll::movePivot(const void* transform, hkpEntity* entity) {
    hkQsXform local;
    std::memcpy(&local, transform, sizeof(local));
    return moveRigidBodyPivot(local, reinterpret_cast<Body*>(entity));
}
'''
    if path == CHILD:
        region('extern const float DAT_010959f4;', 'struct __declspec(align(16)) PivotVec\n')
        change('int __cdecl alignChildrenToConstraints(A1W constraints, void* warnOnAlignment)',
               'extern "C" int __cdecl alignChildrenToConstraints(void* constraints, void* warnOnAlignment)')
        change('const int numConstraints = constraints.p->count;', '''auto* list = static_cast<FnvRagdoll::Constraints*>(constraints);
    const int numConstraints = list->count;
    static_assert(sizeof(PivotXform) == 48 && offsetof(PivotXform, m_rotation) == 16
                  && offsetof(PivotXform, m_vScale) == 32);''')
        change('Body* constraint = constraints.p->items[c];', 'auto* constraint = list->items[c];')
        change('!_isConstraintSupported(constraint, true)', '!FnvRagdoll::supported(constraint, true)')
        region('        PivotVec pivotInA = ', '            if (moveRigidBodyPivot(', '''        PivotXform childFromConstraint;
        std::memcpy(&childFromConstraint.m_vTranslation, FnvRagdoll::pivotA(constraint), 16);
        auto* shape = constraint->m_entities[0];
        childFromConstraint.m_rotation.setQuad(_mm_setr_ps(0, 0, 0, 1));
        childFromConstraint.m_vScale.SetAllComponents(1.0f);
        if (childFromConstraint.m_vTranslation.lengthSquared3() > 1.0e-6f)
        {
''')
        change('moveRigidBodyPivot((Qs*)&childFromConstraint, shape)',
               'FnvRagdoll::movePivot(&childFromConstraint, shape)')
        return source

    # The type switch reads virtual slot 0x20. Form offsets from the
    # actual constraint data, not a pointer to a one-byte local view.
    if path == FIRST:
        region('struct InnerShape\n', '// @fnv 0x00ce9c40')
        change('static __declspec(noinline) void* _accessConstraintPivotA(ShapeOwner* constraint)',
               'void* FnvRagdoll::pivotA(hkpConstraintInstance* constraint)')
        change('InnerShape* shape = constraint->inner;', 'auto* shape = reinterpret_cast<char*>(constraint->m_data);')
        change('switch (shape->getType())', 'switch (constraint->m_data->getType())')
        change('os << str_010cbd50;', 'os << unsupported;')
        change('buf, str_010cbd34, 0xb4', 'buf, path, 0xb4')
        change('_accessConstraintPivotA((ShapeOwner*)g_in9c40)',
               'FnvRagdoll::pivotA((hkpConstraintInstance*)g_in9c40)')
        return source.replace('return &shape->unk', 'return shape + 0x')

    region('struct Constraint390\n', '// @fnv 0x00ce9cf0', 'struct Owner390;\n')
    change('static __declspec(noinline) void* _accessConstraintPivotB(Owner390* constraint)',
           'void* FnvRagdoll::pivotB(hkpConstraintInstance* constraint)')
    change('Constraint390* data = constraint->data;', 'auto* data = reinterpret_cast<char*>(constraint->m_data);')
    change('switch (data->GetType())', 'switch (constraint->m_data->getType())')
    source = source.replace('return &data->unk', 'return data + 0x')
    change('return _accessConstraintPivotB(owner);',
           'return FnvRagdoll::pivotB(reinterpret_cast<hkpConstraintInstance*>(owner));')
    region('struct Target\n', '// @fnv 0x00ce9e90')
    change('List* list = (List*)constraints;', 'auto* list = static_cast<FnvRagdoll::Constraints*>(constraints);')
    change('Body* b = list->items[i];', 'auto* b = list->items[i];')
    change('if (_isConstraintSupported(b, true))', 'if (FnvRagdoll::supported(b, true))')
    region('            char* shape = b->shape;', '        if (b->inner->getSomething() == 8)', '''            const auto* shape = reinterpret_cast<const char*>(b->m_entities[0]);
            const auto* owner = reinterpret_cast<const char*>(b->m_entities[1]);
            RagdollVectorWords v;
            static_assert(sizeof(v) == 16);
            std::memcpy(&v, shape + 0x120, sizeof(v));
            std::memset(FnvRagdoll::pivotA(b), 0, 16);
            FnvHavok::inversePosition(FnvRagdoll::pivotB(b), owner + 0xf0, &v);
        }
''')
    change('if (b->inner->getSomething() == 8)', 'if (b->m_data->getType() == 8)')
    return source
