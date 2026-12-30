"""PC door graph: use the real search lifetime in all three callers."""
from x86_doors import block, edit


def door_search(text, path):
    if path == 'include/TeleportDoorSearch.h':
        text = edit(text, '// pdb: class TeleportDoorSearch,',
                    '#include "fnv_win32_door_astar.h"\n\n// pdb: class TeleportDoorSearch,')
        text = edit(text, '    virtual ~TeleportDoorSearch();',
                    '    TeleportDoorSearch();\n    virtual ~TeleportDoorSearch();')
        return block(text, '    int InsertOrUpdateNode(', '    PathingLocation StartLocation;',
                     '''    bool BuildNodePath(const PathingLocation&, const PathingLocation&, PathingPath*,
                       int, float, PathingActorData*, int);

    ParentSpaceNode start;
''')
    if path == 'src/fallout_shared/pathfinding/teleportdoorsearch.cpp':
        return search_body(text)
    if path == 'src/fallout_shared/pathfinding/teleportpath.cpp':
        return text + '''
#include "TeleportDoorSearch.h"
#include "fnv_win32_door_astar.inl"
#include "fnv_win32_door_traversal.inl"
'''
    if path == 'src/staging/blk_006e0000_od.cpp':
        return staging(text)
    if path == 'src/fallout_shared/doorlock.cpp':
        return low_path(text)
    if path == 'src/unmapped/bssimplearray.cpp':
        text = block(text, 'struct FUN_006cf4c0_Array\n', '// @fnv 0x006cf4c0', '')
        return edit(text, 'unsigned int FUN_006cf4c0_Array::BSSimpleArray_ParentSpaceNode_1024_Add(',
                    'template<> unsigned int PathSpaces::Add(')
    return text


def low_path(text):
    text = block(text, 'struct ParentSpaceNode\n', '#include "fnv_win32_teleport_entry.h"',
                 '#include "TeleportDoorSearch.h"\n')
    text = block(text, 'struct Result\n', '#include "../../include/PathBuilderDetailedPathInfos.h"',
                 '''struct Result
{
    PathSpaces spaces;
    DoorArray unk10;
    NiPoint3 unk20, unk2C;
};
static_assert(sizeof(Result) == sizeof(PathingPath) && offsetof(Result, unk10) == 16);
''')
    text = block(text, 'struct FUN_006f33b0 : BuilderBase', '// Builds a path between two locations', '')
    for var, index in [('node', '0'), ('next', 'i + 1')]:
        getter = f'infos.FUN_00877a30({index})->'
        text = edit(text, f'{var}.pWorldSpace = {getter}NavMeshInfo_GetWorldSpace();',
                    f'{var}.m_pContainingWorldspace = static_cast<TESWorldSpace*>({getter}NavMeshInfo_GetWorldSpace());')
        text = edit(text, f'{var}.pInteriorCell = {getter}GetInteriorCell();',
                    f'{var}.m_pReferenceCell = static_cast<TESObjectCELL*>({getter}GetInteriorCell());')
        text = edit(text, var + '.bWorldSpace = ', var + '.m_bIsWorldspace = ')
        text = edit(text, f'result->BSSimpleArray_ParentSpaceNode_1024_Add({var});',
                    f'result->spaces.Add(static_cast<const ParentSpaceNode&>({var}));')
    return block(text, '    FUN_006f33b0 fallback;', '\n}', '''    TeleportDoorSearch fallback;
    return fallback.BuildNodePath(*reinterpret_cast<const PathingLocation*>(start),
        *reinterpret_cast<const PathingLocation*>(end), reinterpret_cast<PathingPath*>(result),
        0, 0.0f, reinterpret_cast<PathingActorData*>(a4), a5);''')



def search_body(text):
    text = edit(text, '// @fnv 0x006f3b00',
                '#include "fnv_win32_door_route.inl"\n\n// @fnv 0x006f3b00')
    text, legacy = text.split('struct FUN_00996840_shell\n')
    if legacy.count('// @fnv ') != 2 or '0x006f34e0' not in legacy or '0x006f3e30' not in legacy:
        raise ValueError('Unexpected methods in door search tail')
    text = edit(text, '!= startWorld)', '!= start.m_pContainingWorldspace)')
    text = edit(text, 'reinterpret_cast<BSSimpleArray<SandboxProcedureData, 1024>*>(&DoorList)->Clear(false);',
                'if (DoorList.pBuffer) DoorList.iSize = 0;')
    text = edit(text, 'reinterpret_cast<BSSimpleArray<ParentSpaceNode, 1024>*>(&DoorList)->GetSize()',
                'DoorList.iSize')
    text = edit(text, 'reinterpret_cast<TESObjectREFR*>(reinterpret_cast<NiFormArray*>(&DoorList)->FUN_00877a30(a03))',
                'DoorList.pBuffer[a03]')
    text = block(text, '            if (reinterpret_cast<ActorMover*>', '                b00 = ',
                 '            if (apNode->parent)\n')
    text = edit(text, 'reinterpret_cast<BSSimpleArray<TESIdleForm*, 1024>*>(apRetNodes)->Add(reinterpret_cast<TESIdleForm*&>(a08));',
                'apRetNodes->Add(a08);')
    for old, field in [('world', 'space.m_pContainingWorldspace'), ('cell', 'space.m_pReferenceCell'),
                       ('exterior', 'space.m_bIsWorldspace'), ('pos', 'via.m_kDestinationPosition'),
                       ('door', 'via.pPathNodeDoor')]:
        for node in ('apNode', 'a08'):
            text = text.replace(node + '->' + old, node + '->' + field)
    return text


def staging(text):
    # Replace only the recovered 006F33B0 family. The other search types
    # in this translation unit have unrelated node and allocator layouts.
    for first, after, ids in (
        ('struct FUN_00aa5410_Helper\n', 'extern int DAT_0106d974;', '4320 4640 4880'),
        ('struct _Base_006f3c80\n', 'struct FUN_006f4b40\n', '3f80 4660 4850'),
        ('struct FUN_006f4230_Node\n', 'struct QIdlePtr : public GO', '4230 4340 4430 47f0'),
        ('class Base_6f33b0\n', 'struct DTB_Ref\n', '33b0 3bd0 3d00 45c0 4790'),
        ('struct SearchNode\n', 'struct ObjRef\n', '3fb0 4690'),
        ('struct ThreadOwner\n', 'class FUN_006e0f90_base', '3d90'),
        ('namespace fnv_006f3c80 {', 'struct FUN_006e4080 : PathingRequest', '3c80'),
        ('struct S006f4390_Node\n', 'struct FUN_00438660\n', '4390'),
        ('struct FUN_006f46f0_Node\n', 'struct Arr16\n', '46f0'),
    ):
        a = text.index(first)
        chunk = text[a:text.index(after, a)]
        if [line.strip() for line in chunk.splitlines() if '// @fnv ' in line] != [
                '// @fnv 0x006f' + suffix for suffix in ids.split()]:
            raise ValueError('Unexpected function set: ' + first)
        text = block(text, first, after, '')
    return text
