"""Windows path request ownership, worker handoff and frame callers."""

import re
from x64_startup_tasks import replace_region

PATH = 'src/fallout_shared/pathfinding/'


def port_paths(source, path):
    if path == 'src/fallout/misc/main.cpp':
        source = source.replace('Receiver86* __cdecl GetPathManager();', '').replace(
            'Service* __cdecl GetPathManager();', '')
        source = source.replace('GetPathManager()->FUN_006eb8c0();', '::GetPathManager()->Initialize();')
        source = source.replace('GetPathManager()->ReleaseAndClearObject();', '::GetPathManager()->Release();')
        source = source.replace('GetPathManager()->FUN_006ebc50();', '::GetPathManager()->Update();')
        return '#include "fnv_native_paths.h"\n' + source
    if path == 'src/fallout/ai/movement/actormover.cpp':
        source = replace_region(source, 'struct PathManager\n{', '// Actor.h lacks these no-argument')
        source = replace_region(source, 'class PathManager\n{', '} // namespace fnv_009dfa00')
        source = source.replace('struct PathManager;\nPathManager* __cdecl GetPathManager();', '')
        source = source.replace('PathManager::GetRandomGenerator()->BuildPath', '::GetPathManager()->BuildPath')
        source = source.replace('*(NiPointer<PathingRequest>*)((char*)this + 0x1c)', 'spCurrentRequest')
        source = source.replace('*(NiPointer<ActorPathingMessageQueue>*)((char*)this + 0x30)', 'spMessageQueue')
        source = source.replace('((PathManager14*)GetPathManager())->BuildPath((*(NiPointer<BackgroundPathRequest14>*)&spCurrentRequest)',
                                '::GetPathManager()->BuildPath(spCurrentRequest')
        return '#include "fnv_native_paths.h"\n' + source
    if path == 'src/fallout/misc/saveload/bgssaveloadmanager.cpp' or path == PATH + 'navmeshobstaclemanager.cpp':
        if path == PATH + 'navmeshobstaclemanager.cpp':
            source = replace_region(source, 'struct PathManager\n{', 'struct CellX\n{')
            source = replace_region(source, 'struct PathShell\n{', 'struct CellShell\n{')
        else:
            source = replace_region(source, 'class PathManager\n{', 'extern ExteriorCellLoader* DAT_011c9618;')
        source = re.sub(r'        // (?:Preserve the original receiver|This call site passes the generator)[^\n]*\n'
                        r'(?:        // needs an explicit[^\n]*\n)?', '', source)
        source = re.sub(r'reinterpret_cast<void \(__\w+\*\)\(\w+\*\)>\(&ScriptLocals::ProcessPendingTasks\)\(\s*'
                        r'PathManager::GetRandomGenerator\(\)\);', '::GetPathManager()->Update();', source)
        source = re.sub(r'\(\(FUN_006ebc[79]0_shell\*\)PathManager::GetRandomGenerator\(\)\)', '::GetPathManager()', source)
        source = source.replace('PathManager::GetRandomGenerator()', '::GetPathManager()')
        source = source.replace('GetPathManager()->PathManager_', 'GetPathManager()->')
        return '#include "fnv_native_paths.h"\n' + source
    if path == 'src/fallout_shared/tesscript.cpp':
        return replace_region(source, '// @fnv 0x006ebc50', '// @fnv 0x005ab7d0')
    if path == PATH + 'pathmanager_decls.h':
        source = replace_region(source, 'class PerformanceMeasurement;', 'class INISettingCollection;',
                                '#include "fnv_native_paths.h"\n#include "MEM_CONTEXT.h"\n')
        return source[:source.index('struct DummyTimer')]
    if path == PATH + 'pathmanager.cpp':
        source = '#define FNV64_NIPOINTER_INLINE_BODIES\n#include "NiPointer.h"\n' + source
        source = replace_region(source, '// Locks the object at offset 0x20', '// @fnv 0x006eb9d0',
                                '#include "fnv_native_path_job.inl"\n')
        source = source.replace('return pImpl->BuildPath(aspRequest, aspMessageQueue);',
                                'return Queue(new PathQueryJob(aspRequest, aspMessageQueue));')
        # Group, task and per-address manager views are replaced together;
        # keep unrelated matched helpers in this mixed unit.
        for first, after in (
            ('// @fnv 0x006e9fc0', 'struct T006ebd10'),
            ('struct FUN_006ea330_shell', 'extern int DAT_0106d644;'),
            ('namespace fnv_006eac40 {', 'struct InnerA'),
            ('struct FUN_006eb670_Holder', 'extern int DAT_0106d63c;'),
            ('namespace fnv_006eac70 {', 'struct ArrayElement_006ebd30'),
            ('struct PathingLocation17', '// Destructor: pop and discard every queued item'),
        ):
            source = replace_region(source, first, after)
        return source[:source.index('struct PathTaskBase')]
    if path == PATH + 'pathbuilder.cpp':
        return port_path_builder(source)
    if path == 'include/PathingRequest.h':
        # The local declarations hide the inherited, interlocked NiRefObject methods.
        return source.replace('    void IncRefCount();\n    void DecRefCount();\n', '')
    if path == 'include/PathingSearchRayCast.h':
        return source.replace('unsigned int pHavokWorld;', 'void* pHavokWorld;').replace(
            'unsigned int pPickData;', 'void* pPickData;')
    if path == 'src/unmapped/bssimplearray.cpp':
        slot = '(PathingLocation*)((char*)pBuffer + uiIndex * 0x28)'
        return source.replace(f'({slot})[0]', 'pBuffer[uiIndex]').replace(slot, 'pBuffer + uiIndex')
    return source


def port_path_builder(source):
    source = replace_region(source, 'struct PathLoc\n{', '    PathLoc();',
                            'struct PathLoc : PathingLocation\n{\n')
    source = source.replace('reinterpret_cast<PathingLocation*>(aStartLocation)', 'aStartLocation')
    source = '#include <cmath>\n#include <cstdlib>\n' + source
    source = source.replace('namespace std {\nfloat __cdecl abs(float);\n}', '')
    source = source.replace('namespace std {\nfloat abs(float x);\n}', '')
    source = replace_region(source, 'extern "C" void __cdecl qsort(', 'unsigned int __cdecl MinCount(')
    source = source.replace('kEdges.GetSize(), 0x20, CompareEdgeCandidates',
                            'kEdges.GetSize(), sizeof(EdgeCandidate), CompareEdgeCandidates')
    # Worker and foreground searches use the very same 006e6320 request.
    source = replace_region(source, '// pdb: class PathManager,', '// @fnv 0x006cb4c0',
                            '#include "fnv_native_path_rays.h"\n')
    source = replace_region(source, '        if (GetTaskletManager().IsTaskletThread',
                            '\n    }\n    else\n    {\n        return 2;', '''
        return FnvPaths::RayPath(pRequest, &aStartLocation, &aGoalLocation, aRetPath, nullptr, false);''')
    source = replace_region(source, 'struct PathQuery : FUN_006cb3a0', 'struct DirectLocation : PathLoc')
    source = replace_region(source, 'struct DoorListCopy\n', 'struct PathBuilderDirect :')
    source = replace_region(source, '            if (GetTaskletManager().IsTaskletThread',
                            '\n        }\n        return 2;', '''
            return FnvPaths::RayPath(reinterpret_cast<PathingRequest*>(pRequest), nullptr,
                reinterpret_cast<PathingLocation*>(aStartLocation), aRetPath,
                reinterpret_cast<const BSSimpleArray<RayCastItem, 1024>*>(aRetEdges), abStart != 0);''')
    source = replace_region(source, 'struct RayCastItem\n', 'struct NavMeshExt : NavMesh')
    source = replace_region(source, 'class PathingLocationArray\n', 'struct PathingRequestExt : PathingRequest')
    source = replace_region(source, 'struct PathingSolutionExt\n', '// Sets up the ray cast from the request')
    source = source.replace('this->ComputeBounds(aRequest->pathArray);', '''{
            BoundsMin = BoundsMax = GoalLocation.Location;
            for (const auto& edge : aRequest->pathArray) {
                const auto& p = edge.location;
                if (p.x < BoundsMin.x) BoundsMin.x = p.x;
                if (p.y < BoundsMin.y) BoundsMin.y = p.y;
                if (p.z < BoundsMin.z) BoundsMin.z = p.z;
                if (p.x > BoundsMax.x) BoundsMax.x = p.x;
                if (p.y > BoundsMax.y) BoundsMax.y = p.y;
                if (p.z > BoundsMax.z) BoundsMax.z = p.z;
            }
        }''')
    source = source.replace('aRequest->pathArray.Front()', 'aRequest->pathArray.front()')
    source = source.replace('aRequest->pathArray.IsEmpty()', 'aRequest->pathArray.empty()')
    source = source.replace('aRequest->pathArray.Clear(true)', 'aRequest->pathArray.clear()')
    source = source.replace('aRequest->pathArray.BSSimpleArray_NavMeshEdgeLocation_1024_Remove(0, 1)',
                            'aRequest->pathArray.erase(aRequest->pathArray.begin())')
    source = source.replace('aRetPath->locations.FUN_006cf1b0(', 'aRetPath->locations.push_back(')
    source = source.replace('PathingLocationSub loc(ptPos4', 'PathingLocation loc(ptPos4')
    source = source.replace('aRetPath->locations.BSSimpleArray_PathingLocation_1024_GetTail(0)->FUN_006dd6f0()',
                            'aRetPath->locations.back().FUN_006dd6f0(0)')
    return source
