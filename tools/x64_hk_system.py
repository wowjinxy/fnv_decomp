"""Recover the PC physics system class from the split per-routine views."""

WORLD = 'src/havok/physics/dynamics/world/'
UTIL = 'src/havok/physics/utilities/'


def port_physics_system(s, path):
    def span(start, end, count):
        nonlocal s
        a = s.index(start)
        b = s.index(end, a) if end else len(s)
        assert s[a:b].count('// @fnv ') == count, (path, start)
        s = s[:a] + s[b:]

    if path == 'include/hkpPhysicsSystem.h':
        s = s.replace('    virtual void vfunc3() throw();', '''    virtual hkpPhysicsSystem* clone() const throw();
    static void operator delete(void*);
    void removeAll();
    void hkpPhysicsSystem_removePhantom(int index);''')
        s = s.replace('virtual BoolResult vfunc4() throw();', 'virtual hkBool hasContacts() const throw();')
    elif path == UTIL + 'serialize/hkpphysicsdata.cpp':
        s = s.replace('->vfunc4().val', '->hasContacts()')
    elif path == UTIL + 'dynamics/savecontactpoints/hkpphysicssystemwithcontacts.cpp':
        s = s.replace('    virtual ~hkpPhysicsSystemWithContacts() throw();', '''    ~hkpPhysicsSystemWithContacts() throw() override;
    hkpPhysicsSystem* clone() const throw() override { return nullptr; } // DCEB80
    hkBool hasContacts() const throw() override { return hkBool(true); } // E3B490''')
        s += '\nstatic_assert(sizeof(hkpPhysicsSystemWithContacts) == 0x50);\n'
    elif path == WORLD + 'hkpphysicssystem.cpp':
        s = '#include "hkpAction.h"\n#include "hkpConstraintInstance.h"\n' + s
        span('struct DDCC60World\n', 'void __stdcall hkMemoryTrackStreamWriter_seekTellSupported', 3)
        span('using Size64 = size_t;', '// @fnv 0x00d06290', 3)
        span('class hkShapeD064\n', '#include <xmmintrin.h>', 3)
        span('struct ReferenceBody\n', 'inline void memCpy4_d061(', 2)
        span('struct FUN_00d061b0_Class\n', 'extern float DAT_0104da48;', 2)
        span('namespace fnv_00d06720 {', None, 1)
        s = s.replace('void __cdecl ResizeAudioStream(void* mem, void* array, int sizeElem);\n', '')
        s = s.replace('ResizeAudioStream(router.m_heap, &array, sizeof(T));',
                      'hkArrayUtil::_reserveMore(router.heap(), &array, sizeof(T));')
        s += '#include "fnv_win32_hk_system.inl"\n'
    elif path == UTIL + 'serialize/hkpphysicsdata_ehsc_noehsc_variant.cpp':
        s = s.replace('    return new FUN_00d065e0;', '''    static_assert(sizeof(SplitSystem) == sizeof(hkpPhysicsSystem));
    static_assert(offsetof(SplitSystem, active) == 0x40);
    return reinterpret_cast<SplitSystem*>(new hkpPhysicsSystem);''')
    elif path == WORLD + 'hkpworld.cpp':
        s = s.replace('new FUN_00d065e0;', 'reinterpret_cast<FUN_00d065e0*>(new hkpPhysicsSystem);')
        s += '\nstatic_assert(sizeof(FUN_00d065e0) == sizeof(hkpPhysicsSystem));\nstatic_assert(offsetof(FUN_00d065e0, active) == 0x40);\n'
        s = s.replace('container->AddShape(shapes->data[index]);',
                      'reinterpret_cast<hkpPhysicsSystem*>(container)->AddShape(reinterpret_cast<hkpRigidBody*>(shapes->data[index]));')
        for entity in ('owner0->m_rigidBodyList.m_apEntities[i]', 'list->m_apEntities[k]'):
            s = s.replace(f'a3->addBody({entity});', f'a3->AddShape(reinterpret_cast<hkpRigidBody*>({entity}));')
        s = s.replace('sys->hkpPhysicsSystem_addConstraint(rec.m_object);',
                      'sys->hkpPhysicsSystem::hkpPhysicsSystem_addConstraint(static_cast<hkpConstraintInstance*>(rec.m_object));')
        s = s.replace('sys->hkpPhysicsSystem_addPhantom(', 'reinterpret_cast<hkpPhysicsSystem*>(sys)->hkpPhysicsSystem_addPhantom(', 2)
    return s
