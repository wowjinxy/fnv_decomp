"""Win32 snapshot call signatures and file-writer ownership."""
from x64_hk_array_writer import SNAPSHOT


def port_world_snapshot(s, path):
    def span(start, end, replacement=''):
        nonlocal s
        a = s.index(start)
        s = s[:a] + replacement + s[s.index(end, a):]

    header = '#include "fnv_win32_hk_world_snapshot.h"\n'
    if path == 'include/bhkWorld.h':
        s = s.replace('void bhkWorld_SaveSnapshot(const char*', 'bool bhkWorld_SaveSnapshot(const char*')
    elif path == 'src/staging/blk_00cc0000_o2.cpp':
        span('struct OwnerManager {', 'struct FUN_00cc0550_VirtualObject {')
    elif path == 'src/staging/blk_00c60000_o2.cpp':
        s = header + '#include "hkOstream.h"\n' + s
        span('// pdb: class Key, size 0x8 (here 0xc)', '// @fnv 0x00c67430')
        span('bool Owner67430::bhkWorld_SaveSnapshot(', 'namespace sc68e90 {', '''bool bhkWorld::bhkWorld_SaveSnapshot(const char* filename)
{
    hkOstream output(filename);
    return hkpHavokSnapshot_save_00cc0d60(static_cast<hkpWorld*>(v37()), output.m_writer, false, nullptr, 0);
}

''')
    elif path == SNAPSHOT:
        span('hkBool __cdecl hkpHavokSnapshot_save_00cc0d60(', '// pdb: class hkDisplaySerializeOStream')
        s = header + s
    elif path == 'src/havok/physics/utilities/serialize/hkphavoksnapshot.cpp':
        s = header + s
        span('S_00cc0d60_R hkpHavokSnapshot_save_00cc0d60(', 'struct Allocator\n', '''hkBool __cdecl hkpHavokSnapshot_save_00cc0d60(hkpWorld* world, hkStreamWriter* writer,
    hkBool binary, const StructureLayoutRules* rules, int saveContactPoints)
{
    if (!world || !writer)
        return false;
    S_00cc0d60_A obj;
    obj.FUN_00d4c220();
    obj.hkpPhysicsData_populateFromWorld(world, saveContactPoints);
    void* scratch = world;
    const char result = hkpHavokSnapshot_save_00cc0d30(&scratch, &obj, writer,
        binary.m_cBooleanValue, reinterpret_cast<int>(rules))->v;
    obj.FUN_00d4c250();
    return hkBool(result);
}

''')
    return s
