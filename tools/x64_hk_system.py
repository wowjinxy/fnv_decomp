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
        s = '#include "fnv_win32_hk_collection.h"\n' + s
        s = s.replace('world->hkpWorld_getWorldAsSystems(array);', 'FnvWorld::collectSystems(source, *array);')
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
    elif path == 'src/staging/blk_00c80000_o2.cpp':
        # The staging approximation only touches volatile sinks, and even
        # passes the destination twice. The real implementation lives in World.
        span('extern "C" void __cdecl enumerateAllPhantomsInWorld(void*);', 'struct SmartC9\n', 1)
    elif path == WORLD + 'hkpworld.cpp':
        span('struct FUN_00c928c0_ActionList\n', 'struct FUN_00c92b50_Class', 1)
        span('struct hkShapeC927 {', 'struct PendingOps {', 1)
        span('extern "C" void __cdecl enumerateAllConstraintsInIsland(',
             'void __cdecl hkSmallArrayUtil__reserveMore(', 1)
        span('struct Shape64 {};', 'struct MonitorRecord {', 2)
        span('struct RigidBody_s {', 'struct A1_00c98240 {', 1)
        span('struct MatchAllocator {', 'extern "C" unsigned __int64 __rdtsc();', 1)
        span('// @fnv 0x00c927c0', 'namespace fnv_00c982c0 {', 1)
        s += '\n#include "fnv_win32_hk_collection.inl"\n'
    return s
