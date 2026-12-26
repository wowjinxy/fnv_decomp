"""Win32 snapshot call signatures and file-writer ownership."""
from x64_hk_array_writer import SNAPSHOT

SERIALIZE = 'src/havok/physics/utilities/serialize/'
PHYSICS_CLASS = SERIALIZE + 'hkpphysicsdataclass.cpp'
ROOT_CONTAINER = 'src/havok/common/serialize/util/hkrootlevelcontainer.cpp'
AGGREGATES = 'src/generated/aggregate_initializers_o2.cpp'


def port_world_snapshot(s, path):
    def span(start, end, replacement=''):
        nonlocal s
        a = s.index(start)
        s = s[:a] + replacement + s[s.index(end, a):]

    header = '#include "fnv_win32_hk_world_snapshot.h"\n'
    if path == 'include/hkRootLevelContainer.h':
        s = s.replace('public:', '''public:
    void* findObjectByType(const char*, const void*);
    void* findObjectByName(const char*, const void*);''')
    elif path == ROOT_CONTAINER:
        assert s.count('// @fnv ') == 2 and '0x00d48080' in s and '0x00d48150' in s
        s = '#include "fnv_win32_hk_snapshot_root.inl"\n'
    elif path == 'include/hkpPhysicsData.h':
        s = s.replace('class hkpWorldCinfo;', 'class hkpWorld;\nclass hkpWorldCinfo;')
        s = s.replace('public:', '''public:
    hkpPhysicsData();
    explicit hkpPhysicsData(FinishingFlag flag);
    ~hkpPhysicsData() override;
    static void operator delete(void*);
    hkpWorldCinfo* snapshotConfig();
    void populateFromWorld(hkpWorld*, unsigned char);''', 1)
        s += '''
static_assert(sizeof(hkpPhysicsData) == 0x18);
static_assert(offsetof(hkpPhysicsData, m_worldCinfo) == 8);
static_assert(offsetof(hkpPhysicsData, m_systems) == 12);
'''
    elif path == PHYSICS_CLASS:
        assert s.count('// @fnv ') == 1 and '// @fnv 0x00d48370' in s
        s = '#include "fnv_win32_hk_physics_data.inl"\n'
    elif path == SERIALIZE + 'hkpphysicsdata.cpp':
        s = '#include "fnv_win32_hk_config_copy.h"\n' + s
        s = s.replace('    void hkpWorld_getCinfo(void*);\n', '')
        span('extern int DAT_010cf9a4;', 'int __cdecl CompareStringsCaseInsensitive(')
        span('struct BigType\n', 'struct SmallType\n')
        span('struct HostType\n', '// @fnv 0x00d4c2d0', '''static_assert(sizeof(SmallType) == 0x50);
static_assert(offsetof(SmallType, m_ppData) == 0x44);
''')
        span('void HostType::hkpPhysicsData_populateFromWorld(', '    if (saveContactPoints', '''void hkpPhysicsData::populateFromWorld(hkpWorld* source, unsigned char saveContactPoints)
{
    auto* world = reinterpret_cast<ClientType*>(source);
    FnvWorld::copyConfiguration(source, snapshotConfig());
    auto* array = &m_systems;
    world->hkpWorld_getWorldAsSystems(array);

''')
        s = s.replace('SmallType*(small);', 'hkpPhysicsSystem*(reinterpret_cast<hkpPhysicsSystem*>(small));')
        s = s.replace('ResizeAudioStream(holder->m_pMemoryAllocator, array, 4);',
                      'hkArrayUtil::_reserveMore(holder->heap(), array, sizeof(hkpPhysicsSystem*));')
        assert s.rstrip().endswith('}  // namespace fnv_00d4c250')
        s = s[:s.index('namespace fnv_00d4c250 {')]
    elif path == 'include/bhkWorld.h':
        s = s.replace('void bhkWorld_SaveSnapshot(const char*', 'bool bhkWorld_SaveSnapshot(const char*')
    elif path == 'src/staging/blk_00cc0000_o2.cpp':
        span('struct OwnerManager {', 'struct FUN_00cc0550_VirtualObject {')
        span('struct S00cc0850_Registry {', 'void* __cdecl hkSerializeUtil_load', '')
        s = '#include "fnv_win32_hk_snapshot_root.h"\n' + s.replace('extern int DAT_01268b9c;', '')
        s = s.replace('S00cc0850_Slot', 'hkRootLevelContainer')
        span('void* key = reinterpret_cast<S00cc0850_Registry*>', 'if (found == 0)',
             'void* found = slot->findObjectByType(hkpPhysicsDataClass.getName(), nullptr);\n            ')
        s = s.replace('slot->ProcessEntries_00d48150(names[i], 0)', 'slot->findObjectByName(names[i], nullptr)')
    elif path == AGGREGATES:
        span('Agg6 g_01268b84(', '// @fnv 0x00fbecc0', '#include "fnv_win32_hk_physics_info.inl"\n')
    elif path == 'src/staging/blk_00d40000_o2.cpp':
        span('extern int DAT_010cf9a4;', 'struct FUN_00d49580_vtbl')
        span('struct FUN_00d48330_vt', '// @fnv 0x00d49510')
        span('extern int DAT_010cf9a4;', 'struct S_00d483a0_Result')
        s = s.replace('extern int DAT_01268b9c;', 'class hkClass;\nextern hkClass hkpPhysicsDataClass;')
        s = s.replace('return &DAT_01268b9c;', 'return &hkpPhysicsDataClass;')
    elif path == 'src/gamebryo2.2/corelibs/nimain/nistream.cpp':
        part = s[s.index('extern int FNV_vtbl_010c3c44;'):]
        part = part[:part.index('struct Thing\n')]
        if part.count('// @fnv ') != 1 or '// @fnv 0x00c681c0' not in part:
            raise ValueError('Review world config constructor in ' + path)
        span('extern int FNV_vtbl_010c3c44;', 'struct Thing\n',
             '#include "fnv_win32_hk_game_config.inl"\n\n')
    elif path == 'src/staging/blk_00c60000_o2.cpp':
        s = '#include "fnv_setting_globals.h"\n#include "fnv_win32_hk_config_copy.h"\n' + s
        span('extern float DAT_01267b38;', 'float __cdecl BSMIN(float, float);',
             'extern float DAT_011ac3a0;\n')
        s = s.replace('DAT_012677ac, DAT_01267b38, DAT_011afe60', 'DAT_012677ac, DAT_011afe60')
        if s.count('DAT_01267b38') != 3 or s.count('DAT_01267b34.Float()') != 1:
            raise ValueError('Review C66760 and C66A00 maximum timing reads')
        s = s.replace('DAT_01267b38', 'g_01267b34.uValue.f').replace('DAT_01267b34.Float()', 'g_01267b34.Float()')
        span('extern __declspec(thread) int g_C687B0AllocTag;', 'class C687B0Owner\n',
             'class C687B0Listener;\n')
        s = s.replace('virtual C687B0World* GetWorld();', 'virtual hkpWorld* GetWorld();')
        s = s.replace('C687B0AllocTagScope kScope(0x10);', 'AutoMemContext kScope(0x10);')
        span('        m_pkListener = new C687B0Object();', '    return m_pkListener;', '''        auto* info = FnvWorld::createGameConfig();
        m_pkListener = reinterpret_cast<C687B0Listener*>(reinterpret_cast<char*>(info) + 0xf0);
        if (m_pkActive)
            if (auto* world = GetWorld())
                FnvWorld::copyConfiguration(world, info);
    }
''')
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
    elif path == SERIALIZE + 'hkphavoksnapshot_ehsc_noehsc_variant.cpp':
        s = header + s
        span('hkMemoryRouter* __cdecl hkMemoryRouter_getInstance();', 'inline void* operator new(size_t, void* p)',
             '#include "fnv_win32_hk_snapshot_root.h"\n')
        s = s.replace('getRouter()->heap()', 'hkMemoryRouter::getInstancePtr()->heap()')
        s = s.replace('ResizeAudioStream(&a, this, sizeof(T))', 'hkArrayUtil::_reserveMore(a, this, sizeof(T))')
        span('// The game ABI passes aggregate result storage', '// @fnv 0x00cc0bc0')
        assert s.rstrip().endswith('return result;\n}')
        s = s[:s.index('hkResult* __cdecl hkpHavokSnapshot_saveUnderRootLevel(')] + '''hkBool __cdecl hkpHavokSnapshot_saveUnderRootLevel(const void* object, const hkClass& info,
    hkStreamWriter* writer, hkBool binary, const StructureLayoutRules* rules)
{
    hkRootLevelContainer container;
    container.m_namedVariants.expandOne().set(info.getName(), object, &info);
    return fnv_00cc0b50::hkpHavokSnapshot_save(&container, hkRootLevelContainerClass, writer, binary, rules, nullptr);
}
'''
    elif path == SERIALIZE + 'hkphavoksnapshot.cpp':
        s = header + '#include "hkpPhysicsData.h"\n' + s
        span('struct CC0D30Result', '// @fnv 0x00cc0d60', '''// 01268B9C requires the real descriptor, not four bytes of initializer storage.
extern hkClass hkpPhysicsDataClass;
// @fnv 0x00cc0d30
hkBool __cdecl hkpHavokSnapshot_save_00cc0d30(const hkpPhysicsData* data, hkStreamWriter* writer,
    hkBool binary, const StructureLayoutRules* rules)
{
    return hkpHavokSnapshot_saveUnderRootLevel(data, hkpPhysicsDataClass, writer, binary, rules);
}

''')
        span('struct InputBool223', '// @fnv 0x00cc0b50')
        span('unsigned char* hkpHavokSnapshot_save(', '}  // namespace fnv_00cc0b50', '''hkBool __cdecl hkpHavokSnapshot_save(const void* object, const hkClass& info, hkStreamWriter* writer,
    hkBool binary, const StructureLayoutRules*, SpawnedObject* listener)
{
    SpawnedObject local;
    int result = hkSerializeUtil_saveTagfile(reinterpret_cast<unsigned>(object), reinterpret_cast<unsigned>(&info),
        reinterpret_cast<unsigned>(writer), bool(binary), listener ? listener : &local);
    local.hkpHavokSnapshot_ConvertListener_dtor();
    return hkBool(result == 0);
}
''')
        span('S_00cc0d60_R hkpHavokSnapshot_save_00cc0d60(', 'struct Allocator\n', '''hkBool __cdecl hkpHavokSnapshot_save_00cc0d60(hkpWorld* world, hkStreamWriter* writer,
    hkBool binary, const StructureLayoutRules* rules, int saveContactPoints)
{
    if (!world || !writer)
        return false;
    hkpPhysicsData obj;
    obj.populateFromWorld(world, static_cast<unsigned char>(saveContactPoints));
    return hkpHavokSnapshot_save_00cc0d30(&obj, writer, binary, rules);
}

''')
    return s
