"""The two station searches build the same PathingPath as the map and player."""
from x86_doors import block, edit


def route_builder(text):
    # 006C6260, 006C68B0 and 006C6B10 call the CRT wrapper 00403D30.
    # Their three C++ declarations conflict with the real CRT header.
    text = edit(text, 'void* __cdecl memset(void* dst, int c, size_t n);', '#include <cstring>')
    text = edit(text, 'void* __cdecl memset(void* dst, int c, size_t count);\n', '')
    text = edit(text, 'void* __cdecl memset(void* dst, int val, size_t count);\n', '')
    text = edit(text, '    memset(m_data, 0, m_uiItemCount * 4);',
                '    std::memset(m_data, 0, m_uiItemCount * 4);', 3)
    text = block(text, 'struct S5460\n', 'void __cdecl Deallocate(void*);\nstruct FUN_006cfaa0',
                 '#include "fnv_win32_route_reserve.inl"\n\n')
    # The search itself is still external. Keep its complete 0x20B8-byte
    # scratch area and the same seven arguments as the pathfind.cpp call.
    text = block(text, 'struct DoorStep\n', 'struct PathingContext\n', '''struct FUN_006f33b0
{
    int data[0x20b8 / 4];
    FUN_006f33b0();
    ~FUN_006f33b0();
    bool TeleportDoorSearch_BuildNodePath(PathingLocation*, PathingLocation*, void*, int, float, PathingActorData*, int);
};
static_assert(sizeof(FUN_006f33b0) == 0x20B8);
''')
    text = block(text, '    TeleportPathHelper dataB;', '    PathingActorData* current = 0;', '''    PathingPath dataB;
    auto& spaces = dataB.Spaces;
    auto& doors = dataB.Doors;
    spaces.SetReservedSize(10);
    doors.SetReservedSize(10);
''')
    for original, typed in (
        ('dataB.edges.FUN_0044ddc0()', 'spaces.GetSize()'),
        ('dataB.edges.Object_GetIndexedValue_006a1440(0)', 'spaces.pBuffer'),
        ('dataB.edges.BSSimpleArray_NiPoint3_1024_GetFirst()', 'spaces.pBuffer'),
        ('dataB.edges.Object_GetIndexedValue_006a1440(i + 1)', 'spaces.pBuffer + i + 1'),
        ('dataB.edges.GetLastEdge()', 'spaces.pBuffer + (spaces.GetSize() - 1)'),
        ('dataB.doors.FUN_0044ddc0()', 'doors.iSize'),
        ('dataB.doors.GetElementAddress16(i).point',
         'fnvDoorPoint<PodPoint3>(doors.pBuffer[i].m_kDestinationPosition)'),
    ):
        text = edit(text, original, typed)
    for old, index in [('GetFirst()->door', '0'), ('GetElementAddress16(i + 1).door', 'i + 1')]:
        before = 'dataB.doors.' + old
        after = f'doors.pBuffer[{index}].pPathNodeDoor'
        text = edit(text, f'reinterpret_cast<::TESObjectREFR*>({before})', after)
        text = edit(text, before, f'reinterpret_cast<PathDoorView*>({after})')
    text = block(text, '        reinterpret_cast<NiPoint3&>(end3) = ',
                 '        if (!PathBuilder_BuildNavMeshInfoPathInSpace(end3, origin6, spaces.pBuffer +',
                 '        end3 = fnvDoorPoint<PodPoint3>(doors.pBuffer[doors.iSize - 1].m_kDestinationPosition);\n'
                 '        origin6 = request->NiAVObject_GetRotate_006a9540()->FUN_005c3420<PodPoint3>();\n')
    for receiver in ('GetOrigin', 'NiAVObject_GetRotate_006a9540'):
        location = f'request->{receiver}()'
        text = edit(text, f'{location}->FUN_005c3420<PodPoint3>()',
                    f'fnvDoorPoint<PodPoint3>({location}->GetLocation())', 2)
    return text


def reference_distance(text, path):
    # 00572380: point minus data.Location, then the full three-axis length.
    readers = {'include/Actor.h': 1, 'include/TESObjectREFR.h': 1,
               'src/fallout/ai/highprocess.cpp': 12,
               'src/fallout/ai/highprocess_rtti_variant.cpp': 2,
               'src/fallout_shared/bgstalkingactivator.cpp': 1}
    if path in readers:
        return edit(text, 'GetLightLevelAtPoint(', 'GetDistanceFromPoint(', readers[path])
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        return text + '''
// 00572380 -> 00439EF0 / 00457990. No virtual position read or light sampling.
float TESObjectREFR::GetDistanceFromPoint(const NiPoint3& point)
{
    static_assert(offsetof(TESObjectREFR, data.Location) == 0x30);
    const NiPoint3 delta = point - data.Location;
    return delta.ComputeMagnitude();
}
'''
    return text


def station_path(text, path):
    if path == 'include/PathingLocation.h':
        return text + '''
template<> NiPoint3 PathingLocation::GetLocation<NiPoint3>() const;
template<> NiPoint3 PathingLocation::GetPoint<NiPoint3>() const;
template<> NiPoint3 PathingLocation::FUN_005c3420<NiPoint3>() const;
'''
    if path == 'include/BSSimpleArray.h':
        return edit(text, '    unsigned int GetSize();', '    void SetReservedSize(unsigned int capacity);\n'
                    '    unsigned int GetSize();')
    if path == 'src/staging/blk_006c0000_od.cpp':
        return route_builder(text)
    if path in ('src/unmapped/bssimplearray.cpp', 'src/unmapped/bssimplearray_ob1_variant.cpp'):
        # 006CF4C0 calls the same placement constructor emitted by pathfind.cpp.
        return block(text, 'struct ParentSpaceNode\n', 'struct ArrHelper\n',
                     '#include "fnv_win32_route.h"\n')
    if path == 'src/fallout_shared/doorlock.cpp':
        text = edit(text, '    int unk20B0;\n    FUN_006f33b0();',
                    '    int unk20B0;\n    int DoorLockDisposition;\n    FUN_006f33b0();')
        return edit(text, '// Builds a path between two locations via a door-aware builder,',
                    'static_assert(sizeof(FUN_006f33b0) == 0x20B8);\n'
                    'static_assert(offsetof(FUN_006f33b0, DoorLockDisposition) == 0x20B4);\n'
                    '// Builds a path between two locations via a door-aware builder,')
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        # Retire the fastcall reconstruction, including its retail table write.
        return block(text, 'namespace fnv_006dcd70 {\n', '}  // namespace fnv_006dcd70\n', '').replace(
            '}  // namespace fnv_006dcd70\n', '', 1)
    if path == 'src/fallout_shared/pathfinding/pathinglocation.cpp':
        text = edit(text, 'TESObjectCELL* PathingLocation::GetContainingCell()\n{',
                    'TESObjectCELL* PathingLocation::GetContainingCell()\n'
                    '{\n    return FUN_006dd4f0();\n}\n\n'
                    'TESObjectCELL* PathingLocation::FUN_006dd4f0() const\n{')
        text += '\n#include "fnv_win32_path_location.inl"\n'
        text = edit(text, '// @fnv 0x006dce10\n',
                    '#include "fnv_win32_reference_location.inl"\n\n// @fnv 0x006dce10\n')
        return edit(text, 'reinterpret_cast<TESObjectCELL*>(reinterpret_cast<LowProcess*>(apRef)->LowProcess::GetTarget()),\n'
                    '                    apRef->GetParentWorldSpace()',
                    'apRef->GetParentCell(), apRef->GetParentWorldSpace()')
    if path == 'src/fallout_shared/pathfinding/teleportpath.cpp':
        return block(text, 'struct FUN_006f4990_shell : public PathingPath', 'struct Elem16\n',
                     '#include "fnv_win32_path_clear.inl"\n\n')
    if path == 'src/fallout_shared/pathfinding/pathfind.cpp':
        text = block(text, 'struct ParentSpaceNode\n', '#ifndef _WIN64',
                     '#include "fnv_win32_route.h"\n')
        text = block(text, 'struct FUN_006f4990_shell\n', '// Runs a path search from aOrigin', '')
        text = block(text, 'struct NP3S\n', 'struct FUN_006f33b0\n', '')
        text = block(text, 'bool __cdecl Pathing_BuildTeleportDoorPath(', '    AutoMemHelper tempMemContext(',
                     '''bool Pathing::FindRouteBetweenLocations(const PathingLocation& origin,
    const PathingLocation& destination, PathingPath* route, TELEPORT_DOOR_PATH_RESTRICTION restrictions,
    float maxDistance, PathingActorData* locks, DOOR_LOCK_DISPOSITION disposition)
{
''')
        return block(text, '    ((FUN_006f4990_shell*)apRetPath)->TeleportPath_Clear();', '\n}',
                     '''    route->TeleportPath_Clear();
    route->Spaces.SetReservedSize(10);
    route->Doors.SetReservedSize(10);
    // 006F34E0 reads both locations; its legacy declaration lacks const.
    if (!search.TeleportDoorSearch_BuildNodePath(const_cast<PathingLocation*>(&origin),
            const_cast<PathingLocation*>(&destination), route, restrictions, maxDistance, locks, disposition))
        return false;
    route->Start = origin.GetLocation();
    route->End = destination.GetLocation();
    return true;''')
    if path == 'src/staging/blk_00940000_od.cpp':
        text = block(text, 'struct FUN_00952f90_member\n', 'class FUN_00952f90_cls\n',
                     '#include "PathingPath.h"\n\n')
        text = edit(text, 'FUN_00952f90_member m_6f8;', 'PathingPath m_6f8;')
        return edit(text, '// Calls v10(1) on m_6f4 if non-null,',
                    'static_assert(offsetof(FUN_00952f90_cls, m_6f8) == 0x6F8);\n'
                    '// Calls v10(1) on m_6f4 if non-null,')
    if path != 'src/fallout_shared/bgstalkingactivator.cpp':
        return text
    text = block(text, '// pdb: structure ParentSpaceNode, size 0xc, 3 members', '#ifndef _WIN64',
                 '#include "fnv_win32_station_path.inl"\n\n')
    return edit(text, 'RadioPathingPath', 'PathingPath', 3)
