#!/usr/bin/env python3
"""Win32 CPU regression: loaded mesh collection, lookup, LOS offsets and ownership."""

import argparse
from pathlib import Path
import subprocess

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_audio_core import selected_bodies
from x64_sources import port_source


OUT = ROOT / 'out/win32-dec14-pathing-los-smoke'
EXTRA = 'src/fallout_shared/extradatalist.cpp'
SEARCH = 'src/fallout_shared/pathfinding/navmeshsearchlos.cpp'
MAP = 'src/fallout_shared/pathfinding/pathinglosmap.cpp'
STAGING = 'src/staging/blk_006e0000_od.cpp'
HANDLE = 'tools/x64/fnv_native_obstacles.inl'
SMART = 'src/gamebryo2.2/corelibs/nimain/nismartpointer.h'
HANDLER = 'src/fallout_shared/tesdatahandler.cpp'
COLLECTION = 'src/fallout_shared/pathfinding/navmesharray.h'
PATHFIND = 'src/fallout_shared/pathfinding/pathfind.cpp'
CELL = 'tools/x64/fnv_native_tes_cell.inl'
COMPARE = 'src/staging/blk_00420000_od.cpp'
BUILDER = 'src/fallout_shared/pathfinding/pathbuilder.cpp'
MESH = 'src/fallout_shared/pathfinding/navmesh.cpp'


def run(out=OUT):
    cl, env = find_msvc('x86')
    out = out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    for path in ('include/NiFixedString.h', 'include/NiGlobalStringTable.h'):
        dest = out / path
        dest.parent.mkdir(exist_ok=True)
        dest.write_text(port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86'),
                        encoding='latin1')

    def part(path, start, stop):
        source = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
        first = source.index(start)
        return source[first:source.index(stop, first)]

    # Isolate the production map and the actual native mesh ownership policy.
    # The TES form hierarchy, world buffers and setting are fixtures.
    bodies = '\n'.join((
        part(HANDLE, 'namespace {\nvoid SetMesh(', '// 0102f13c:'),
        selected_bodies(ROOT, {SMART: ('NavMeshPtr& NavMeshPtr::operator=(const NavMeshPtr&',)}),
        part(EXTRA, 'template <> NavMeshPtr* BSSimpleArray<NavMeshPtr>::_Allocate(', 'struct S0042fa20'),
        part(EXTRA, 'template <> void BSSimpleArray<NavMeshPtr>::Clear(bool freeStorage)', 'struct FUN_00484af0_t'),
        part(HANDLER, 'NavMeshCollection::NavMeshCollection() = default;', 'class SaveLoadChangeHistory'),
        selected_bodies(ROOT, {COLLECTION: ('NavMeshPtr NavMeshCollection::GetNavMeshAt(',)}),
        part(COLLECTION, 'template <>\nunsigned BSSimpleArray<NavMeshPtr>::Find(', '#endif'),
        selected_bodies(ROOT, {COMPARE: ('bool __cdecl NavMeshPtrEqual(', 'bool NavMeshPtr::operator==('),
                               MESH: ('const NavMeshInfo* NavMesh::GetNavMeshInfo_0068efb0(',)}),
        part(CELL, 'NavMeshCollection* TESObjectCELL::GetNavMeshArray()', 'void TESObjectCELL::CellRefLockEnter()'),
        part(PATHFIND, 'namespace fnv_006d91d0 {', 'namespace fnv_006ad1b0 {'),
        part(STAGING, 'PathingLOSMap::PathingLOSMap(', 'struct FUN_006e2210'),
        part(MAP, 'void* PathingLOSMap::DestroyAndFree(', '// Returns the smaller'),
        part(MAP, 'bool PathingLOSMap::HasNavMeshEntry(', 'void* __cdecl BSTestObjects_CreateCircle'),
        selected_bodies(ROOT, {SEARCH: ('char PathingLOSMap::GetLOSValue(',)}),
    ))
    (out / 'los_bodies.inl').write_text(bodies, encoding='latin1')
    # Extract the actual merge and traversal loops; the test supplies only the
    # surrounding path/geometry queries which require a live world.
    merge = part(BUILDER, 'if (pass == 1)\n        {\n            BSSimpleArray<NavMeshPtr> loadedNavmeshes;',
                 'BSSimpleArray<NavMeshTriangleReference, 1024> nodes(')
    (out / 'los_merge.inl').write_text(merge, encoding='latin1')
    visit = part(PATHFIND, 'if (!apRetNavMeshes->GetSize())', 'struct TriangleReference')
    (out / 'los_visit.inl').write_text(visit[:visit.rindex('}')], encoding='latin1')
    grid_map = 'src/fallout_shared/pathfinding/pathinglosgridmap.cpp'
    staging_grid = 'src/staging/blk_006c0000_od.cpp'
    triangle = 'src/staging/blk_00680000_od.cpp'
    indices = 'src/staging/blk_00420000_od.cpp'
    util = 'src/fallout_shared/pathfinding/navmesh_util.cpp'
    grid = '\n'.join((
        part(indices, '// @fnv 0x00438690', 'void __cdecl Deallocate(void*);'),
        part(indices, '// @fnv 0x00438660', 'extern void* DAT_01016058;'),
        part(STAGING, '// @fnv 0x006e1050', 'struct Copy9'),
        part(STAGING, '// @fnv 0x006e0e80', 'extern int DAT_0106ceb8;'),
        part(grid_map, '// @fnv 0x006e1020', '// @fnv 0x006e05b0'),
        part(grid_map, '// @fnv 0x006e0590', '// @fnv 0x006a62f0'),
        part(STAGING, '// @fnv 0x006e12c0', '#include "../../include/PathingLOSMap.h"'),
        part(grid_map, '// @fnv 0x006a62f0', '// @fnv 0x006e08f0'),
        part(grid_map, '// @fnv 0x006e10c0', '// @fnv 0x006e05f0'),
        part(util, '// @fnv 0x0069b240', 'namespace fnv_006b39a0'),
        part(triangle, '// @fnv 0x0069dee0', 'struct FUN_0069dfb0_class'),
        selected_bodies(ROOT, {
            'src/fallout_shared/combatformulas.cpp': ('void __cdecl ClampInt(int* aVal,',),
            'src/fallout_shared/tesobjectcell.cpp': ('unsigned short NavMeshTriangle::GetVert_005582d0(',),
            triangle: ('bool __cdecl MatchTriangleID(', 'bool __cdecl MatchTriangleIndex(',
                       'bool NavMeshGrid::IsTriangleInGridCell('),
            MESH: ('unsigned int NavMesh::GetGridCellCount(', 'void NavMeshGrid::GetCellCoords(',
                   'int NavMeshGrid::GetCellIndex(', 'unsigned int NavMesh::GetCellIndex(',
                   'BSSimpleArray<unsigned short, 1024>* NavMesh::GetTrianglesForGridCell(',
                   'BSSimpleArray<unsigned short, 1024>* NavMeshGrid::GetTrianglesForGridCell(',
                   'bool NavMeshGrid::IsTriangleInGridCell(', 'unsigned int NavMesh::CollectTriangleCells('),
            'src/fallout_shared/pathfinding/navmeshobstaclemanager.cpp': (
                'void PathingLOSGrid::RebuildFromNavMesh(',),
            grid_map: ('PathingLOSGrid::~PathingLOSGrid(', 'PathingLOSGrid::PathingLOSGrid(const NavMeshPtr&',
                       'PathingLOSGrid::PathingLOSGrid(NavMeshInfo*', 'bool PathingLOSGrid::GetNavMesh(',
                       'float PathingLOSMap::GetRatio(',
                       'bool PathingLOSGridCell::InitFromLookup(', 'bool PathingLOSGridCell::UpdateNavMeshResults('),
            staging_grid: ('void PathingLOSGridCell::Setup(', 'void PathingLOSGrid::SetInput(',
                           'PathingLOSGridCell::PathingLOSGridCell(NavMeshInfo*',
                           'bool PathingLOSGridCell::ApplyTriFlags(', 'bool PathingLOSGridCell::IsLocationOnPath(',
                           'bool PathingLOSGrid::SetSeenTrianglesFromLOSMap(', 'bool PathingLOSGrid::SetLOSMapFromSeenTriangles(',
                           'bool PathingLOSGrid::IsLocationSeen(', 'bool PathingLOSGrid::SetLocationSeen('),
        }),
    ))
    (out / 'los_grid_bodies.inl').write_text(grid, encoding='latin1')
    persistence = selected_bodies(ROOT, {
        'src/fallout/misc/saveload/bgssavegamebuffer.cpp': (
            'void BGSSaveGameBuffer::SaveData(void* data, unsigned int size,',
            'void BGSSaveGameBuffer::SaveData(void* source, unsigned int length,',
            'void BGSSaveGameBuffer::WriteAtOffset(', 'void BGSSaveGameBuffer::SaveVariableSizedValue('),
        'src/fallout/misc/saveload/bgsloadgamebuffer.cpp': (
            'void BGSLoadGameBuffer::ReadTypedData(NiQuaternion*', 'void BGSLoadGameBuffer::LoadData(',
            'int BGSLoadGameBuffer::ReadElementCount('),
        staging_grid: ('void PathingLOSGrid::SaveGame(',),
        grid_map: ('void PathingLOSGridCell::SaveGame(', 'void PathingLOSGridCell::LoadGame(',
                   'void PathingLOSGrid::LoadGame('),
    })
    (out / 'los_grid_save.inl').write_text(persistence, encoding='latin1')
    # Use the same raw-storage initializer and point ctor as the Win32 game.
    avoid = '\n'.join((
        'template <>',
        part('src/bscore/bssimplearray.h', 'void BSSimpleArray<PathingAvoidNode, 1024>::_InitialSetup(',
             '// Candidate address 00a0cf60'),
        part(MESH, '// @fnv 0x006915d0', 'extern int DAT_01031fac;'),
        selected_bodies(ROOT, {
            'src/fallout_shared/pathfinding/pathingrequest.cpp': (
                'PathingAvoidNodeArray* PathingRequest::GetAvoidNodeArray() const',),
            SMART: ('void PathingRequest::SetAvoidNodeArray(PathingAvoidNodeArray*',),
            'src/fallout/ai/actor.cpp': ('bool Actor::SetPathingRequestAvoidNodes(',),
            'src/fallout_shared/pathfinding/pathsmootherpov.cpp': (
                'void PathSmootherPOVSearch::CollectAvoidSpheres()',),
        }),
    ))
    (out / 'avoid_bodies.inl').write_text(avoid, encoding='latin1')
    native = ROOT / 'tools/x64'
    for option in ('/Od', '/O2'):
        image = out / f'pathing-los-{option[1:]}.exe'
        subprocess.run([
            cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/Zc:sizedDealloc-', option,
            '/I' + str(out), '/I' + str(out / 'include'), '/I' + str(ROOT / 'include'), '/I' + str(native),
            str(native / 'pathing_los_smoke.cpp'),
            str(native / 'fnv_native_allocator.cpp'), str(native / 'fnv_native_global_new.cpp'),
            '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86',
        ], env=env, cwd=out, check=True)
        if not is_native_image(image, 'x86'):
            raise RuntimeError('Expected a Win32 pathing LOS image')
        subprocess.run([image], env=env, cwd=out, check=True, timeout=15)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out', type=Path, default=OUT)
    run(parser.parse_args().out)
