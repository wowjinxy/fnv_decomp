"""The two station searches build the same PathingPath as the map and player."""
from x86_doors import block, edit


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
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        # Retire the fastcall reconstruction, including its retail table write.
        return block(text, 'namespace fnv_006dcd70 {\n', '}  // namespace fnv_006dcd70\n', '').replace(
            '}  // namespace fnv_006dcd70\n', '', 1)
    if path == 'src/fallout_shared/pathfinding/pathinglocation.cpp':
        text = edit(text, '// @fnv 0x006dce10\n',
                    '#include "fnv_win32_reference_location.inl"\n\n// @fnv 0x006dce10\n')
        return edit(text, 'reinterpret_cast<TESObjectCELL*>(reinterpret_cast<LowProcess*>(apRef)->LowProcess::GetTarget()),\n'
                    '                    apRef->GetParentWorldSpace()',
                    'apRef->GetParentCell(), apRef->GetParentWorldSpace()')
    if path == 'src/fallout_shared/pathfinding/teleportpath.cpp':
        return block(text, 'struct FUN_006f4990_shell : public PathingPath', 'struct Elem16\n',
                     '#include "fnv_win32_path_clear.inl"\n\n')
    if path == 'src/fallout_shared/pathfinding/pathfind.cpp':
        text = block(text, 'struct FUN_006f4990_shell\n', 'struct Arr_006cee30\n', '')
        return edit(text, '((FUN_006f4990_shell*)apRetPath)->TeleportPath_Clear();',
                    'static_cast<PathingPath*>(apRetPath)->TeleportPath_Clear();')
    if path == 'src/staging/blk_00940000_od.cpp':
        text = block(text, 'struct FUN_00952f90_member\n', 'class FUN_00952f90_cls\n',
                     '#include "PathingPath.h"\n\n')
        text = edit(text, 'FUN_00952f90_member m_6f8;', 'PathingPath m_6f8;')
        return edit(text, '// Calls v10(1) on m_6f4 if non-null,',
                    'static_assert(offsetof(FUN_00952f90_cls, m_6f8) == 0x6F8);\n'
                    '// Calls v10(1) on m_6f4 if non-null,')
    if path != 'src/fallout_shared/bgstalkingactivator.cpp':
        return text
    text = block(text, '// PathingPath with its real members', '#ifndef _WIN64',
                 '#include "fnv_win32_station_path.inl"\n\n')
    return edit(text, 'RadioPathingPath', 'PathingPath', 3)
