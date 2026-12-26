"""Win32 contact snapshots: bind the three save paths and reflection to one type."""
from x64_hk_system import UTIL

CONTACT = UTIL + 'dynamics/savecontactpoints/'


def port_serialized_entry(s, path):
    def span(start, end, count, replacement=''):
        nonlocal s
        a = s.index(start)
        b = s.index(end, a) if end else len(s)
        assert s[a:b].count('// @fnv ') == count, (path, start)
        s = s[:a] + replacement + s[b:]

    if path == 'include/havok/hkpSerializedAgentNnEntry.h':
        s = s.replace('class hkContactPoint;', '#include "hkpSimpleContactConstraintAtom.h"')
        s = s.replace('pack(push, 1)', 'pack(push, 4)')
        s = s.replace('class hkpSerializedAgentNnEntry :', 'struct alignas(16) hkpSerializedAgentNnEntry :')
        s = s.replace('    enum SerializedAgentType', '''    hkpSerializedAgentNnEntry();
    explicit hkpSerializedAgentNnEntry(FinishingFlag);
    ~hkpSerializedAgentNnEntry() throw() override;
    static void operator delete(void*);
    enum SerializedAgentType''')
        s = s.replace('char pad1A[0x36];', 'char pad1A[6];\n    hkpSimpleContactConstraintAtom m_atom;')
    elif path == 'include/havok/hkpSerializedTrack1nInfo.h':
        s = s.replace('pack(push, 1)', 'pack(push, 4)')
        s = s.replace('  public:', '''  public:
    hkpSerializedTrack1nInfo() = default;
    explicit hkpSerializedTrack1nInfo(FinishingFlag f) : m_sectors(f), m_subTracks(f) {}
    ~hkpSerializedTrack1nInfo();''')
        s = s.replace('#pragma pack(pop)', '''#pragma pack(pop)
class hkpSerializedSubTrack1nInfo : public hkpSerializedTrack1nInfo {
public:
    int sectorIndex, offsetInSector;
};''')
    elif path == CONTACT + 'hkpphysicssystemwithcontacts.cpp':
        s = s.replace('class hkpSerializedAgentNnEntry;', 'struct hkpSerializedAgentNnEntry;')
    elif path == CONTACT + 'hkpserializedagentnnentry.cpp':
        assert s.count('// @fnv ') == 1 and '// @fnv 0x00e05c20' in s
        s = '#include "fnv_win32_hk_entry.inl"\n'
    elif path.startswith(CONTACT + 'hkpsavecontactpointsutil'):
        stop = ('int(__cdecl* g_DCD6A0GetAgentId)' if path.endswith('util.cpp')
                else 'extern int(__cdecl* g_DCD6A0GetAgentId)')
        span('void __cdecl DCD6A0Agent1();', stop, 0, '''static int DCD6A0GetAgentId(DCD6A0AgentFunc func)
{
    return hkpSaveContactPointsUtil_getSerializedAgentType(reinterpret_cast<void*>(func));
}
''')
        span('struct S_00dcdd80_RefObj\n', 'struct S_00dcdd80_WorldObj\n', 0)
        s = s.replace('FUN_00dce930', 'hkpSerializedAgentNnEntry')
        s = '#include "havok/hkpSerializedAgentNnEntry.h"\n' + s
        span('struct S_00dcdd80_Collidable\n', 'int __cdecl hkpSaveContactPointsUtil_serializeCollisionEntry(',
             0, '#include "fnv_win32_hk_collision_entry.h"\n')
        for var in ('r', 'obj', 'agent'):
            s = s.replace(f'sys->addContact(reinterpret_cast<hkpSerializedAgentNnEntry*>({var}));',
                          f'sys->addContact({var});')
            s = s.replace(f'reinterpret_cast<hkReferencedObject*>({var})->removeReference();',
                          f'{var}->removeReference();')
        if path.endswith('util.cpp'):
            span('namespace fnv_00dcde10 {', 'struct LocalContext\n', 1)
            span('struct SrcNode\n', 'struct CollisionRecordHeader\n', 1)
            s = s.replace('extern "C" int hkpSaveContactPointsUtil_deserializeEntry(NodeDce* serializedEntryIn, '
                          'int agentType, void* serializedTrack, void* input, void* nnEntry);', '')
            s = s.replace('hkpSaveContactPointsUtil_deserializeEntry(serializedEntryIn, v, '
                          '&serializedEntryIn->unk0114, collisionInput, entry)',
                          'hkpSaveContactPointsUtil_deserializeEntry('
                          'reinterpret_cast<hkpSerializedAgentNnEntry*>(serializedEntryIn), v, '
                          'reinterpret_cast<hkpSerializedTrack1nInfo*>(&serializedEntryIn->unk0114), '
                          'static_cast<DCD6A0Context**>(collisionInput), reinterpret_cast<unsigned char*>(entry))')
            span('struct S00dcd720_Bool\n', 'BSAudio* __cdecl _FUN_00c85750();', 0)
            span('template <typename T> inline void S00dcdf70_construct(', 'struct SpawnedItem\n', 1)
            span('extern "C" void* __cdecl Runtime_EvaluateValue_00d32ad0(',
                 '// Resolves the collision data pointer', 0, '#include "fnv_win32_hk_track.inl"\n')
            s = s.replace('Runtime_EvaluateValue_00d32ad0(entry, data)',
                          'Runtime_EvaluateValue_00d32ad0(reinterpret_cast<int>(entry), reinterpret_cast<char*>(data))')
            s = s.replace('void** agent1nTrackOut, int trackInfoOut)',
                          'void** agent1nTrackOut, hkpSerializedTrack1nInfo* trackInfoOut)')
            span('namespace fnv_00dce9e0 {', 'struct AgentKey\n', 1)
            span('struct AgentKey\n', '#include "fnv_win32_hk_track.inl"', 0)
            s = s.replace('AgentKey key = {(void*)(*input)->m_entries[entry->unk01].m_key};',
                          'void* key = reinterpret_cast<void*>((*input)->m_entries[entry->unk01].m_key);')
            s = s.replace('extern "C" int hkpSaveContactPointsUtil_destroyOldEntry(int agentType, '
                          'void* input, WorkObj* mgr, int constraintOwner, void* nnEntry);', '')
            s = s.replace('hkpSaveContactPointsUtil_destroyOldEntry(item_end, collisionInput, c, ecx0_2, entry)',
                          'hkpSaveContactPointsUtil_destroyOldEntry(item_end, static_cast<DCD6A0Context**>(collisionInput), '
                          'reinterpret_cast<int>(c), ecx0_2, reinterpret_cast<DCD6A0Item*>(entry))')
            span('int hkpSaveContactPointsUtil_serializeEntry(S00dcd720_Src*', 'struct ResourceDce;', 1,
                 'extern "C" void hkString_memCpy(void*, const void*, int);\n'
                 '#include "fnv_win32_hk_serialize_entry.inl"\n'
                 '#include "fnv_win32_hk_restore_entry.inl"\n')
            span('struct DCEInfo\n', None, 1)
    elif path == 'src/staging/blk_00e00000_o2.cpp':
        span('namespace fnv_00e05d10 {', 'void __cdecl ReverseBytesInGroupsOfFour(unsigned char* p);', 1)
    elif path == 'src/staging/blk_00de0000_o2.cpp':
        span('// @fnv 0x00dfc3e0', 'extern "C" void* DAT_010305a8;', 1)
        span('// @fnv 0x00dfc380', 'extern int DAT_010e04ac;', 1)
        span('struct FUN_00e05c20_class\n', '// FUN_00dfc440', 2, '''struct FUN_00e05c20_class;
struct FUN_00dfc3b0_target;
void __cdecl cleanupContactTrack(void*);
void __cdecl Object_ForwardCall_00dfc3a0(FUN_00e05c20_class* p) { cleanupContactTrack(p); }
void __cdecl Runtime_ForwardCall_00dfc3b0(FUN_00dfc3b0_target* p) { cleanupContactTrack(p); }
''')
    elif path == 'src/staging/blk_00de0000_od_o2_nood_variant.cpp':
        span('struct S00dfc400_Member\n', 'class __declspec(align(16)) AnimationBindingVtableProbe', 1)
    elif path == 'src/generated/aggregate_initializers_o2.cpp':
        record, = (line for line in s.splitlines() if line.startswith('Agg6 g_0126b510('))
        s = s.replace(record, '#include "fnv_win32_hk_entry_info.inl"')
    return s
