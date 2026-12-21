#!/usr/bin/env python3
"""Compare native scene and combat storage tests on Windows x86 and x64 independently of VS."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from x64_sources import prepare_selected_tree
from test_pass_pool import section


UNITS = ('fnv_native_tile_lookup', 'fnv_native_allocator', 'fnv_native_scene_stream',
         'fnv_native_nistream', 'fnv_native_nistream_strings', 'fnv_native_extradata',
         'fnv_native_nistream_load', 'fnv_native_packed_collision', 'tile_lookup_smoke', 'sky_lifetime_smoke',
         'combat_storage_smoke')


def combat_target_bodies(out):
    """Compile the production target methods without pulling unrelated AI into the scene test."""
    group = 'src/fallout/ai/combat/combatgroup.cpp'
    variant = 'src/fallout/ai/combat/combatgroup_iso_variant.cpp'
    grid = 'src/staging/blk_00960000_od.cpp'
    cover = 'src/staging/blk_00980000_od.cpp'
    parts = [
        section('src/fallout/ai/actor.cpp', 'float DAT_011f1bf0;', 'float CombatTimer_GetTimer()'),
        section('src/fallout_shared/extradataobjects.cpp', 'float CombatTargetTimestamp::GetElapsedTime()'),
        section('src/fallout/ai/combat/combatproceduremove.cpp', 'void CombatState::SetThreatsConsideredTimeStamp('),
        section(grid, 'template <>\nCombatTarget* BSSimpleArray<CombatTarget>::GetAtPointer('),
        section(variant, 'template <>\nCombatTarget& BSSimpleArray<CombatTarget>::GetAt('),
        section(cover, 'template <>\nvoid BSSimpleArray<CombatTarget>::MoveItems('),
        section(group, 'template <>\nvoid BSSimpleArray<CombatTarget>::RemoveFast('),
        section('src/gamebryo2.2/corelibs/nimain/nirenderer.cpp', 'inline NiPoint3::NiPoint3(float',
                'inline NiPoint3 NiPoint3::operator-(const NiPoint3&'),
        # tile_lookup_smoke already compiles nipoint3.cpp via archive_nif_test_stream.inl.
        section('src/fallout_shared/tesland.cpp', 'NiPoint3 NiPoint3::ProcessAndReturnValue_0053d280('),
        'template <>\n' + section('src/bscore/bssimplearray.h',
                                  'void BSSimpleArray<PathingAvoidNode, 1024>::_InitialSetup('),
        section('src/fallout_shared/pathfinding/navmesh.cpp',
                'PathingAvoidNode::PathingAvoidNode(const NiPoint3& position,', end='{}'),
        section(group, 'PathingAvoidNodeArray* ActorCombatGroup::CombatGroup_CreateMovementAvoidNodeArray('),
        section('src/fallout_shared/teleportdata.cpp', 'BGSWorldLocation::BGSWorldLocation('),
        section('src/fallout_shared/bgsworldlocation.cpp', 'float BGSWorldLocation::GetDistanceSquared('),
        section('src/fallout_shared/tesworldspace.cpp', 'bool TESObjectCELL::IsCellInterior() const'),
        section('tools/x64/fnv_native_tes_cell_offset.inl', 'TESWorldSpace* TESObjectCELL::GetParentWorldSpace()'),
        section('src/fallout_shared/tesobjectrefr.cpp', 'TESForm* TESObjectREFR::TESObjectREFR_GetSpace('),
        section('src/fallout_shared/tesobjectrefr.cpp', 'BGSWorldLocation TESObjectREFR::GetWorldLocation('),
        section('src/staging/blk_00440000_od.cpp', 'float __cdecl NiSqrt_004579e0(float value)'),
        section(group, 'PathingAvoidNodeArray* ActorCombatGroup::CombatGroup_CreateFleeAvoidNodeArray('),
        section(group, 'PathingAvoidNodeArray* ActorCombatGroup::CombatGroup_CreateFlankingAvoidNodeArray('),
        section('tools/x64/fnv_combat_game.inl', 'unsigned ActorCombatGroup::GetCount('),
        section('tools/x64/fnv_combat_game.inl', 'Actor* ActorCombatGroup::GetIntAt('),
        section(group, 'static void InitializeCombatBounds(', 'void ActorCombatGroup::ComputeTargetBoundingBox('),
        section(group, 'float ActorCombatGroup::ComputeMemberBoundingSphere('),
        section(group, 'float ActorCombatGroup::ComputeTargetBoundingSphere('),
        section(grid, 'Actor* ActorCombatGroup::CombatGroup_GetTarget('),
        section(group, 'unsigned int ActorCombatGroup::CombatGroup_GetTargetCount('),
        section(group, 'CombatTarget* ActorCombatGroup::CombatGroup_GetCombatTarget('),
        section(group, 'CombatTarget* ActorCombatGroup::CombatGroup_GetCombatTargetForNumericID('),
        section(group, 'CombatTarget* ActorCombatGroup::CombatGroup_GetCombatTargetForActor('),
        section(group, 'bool ActorCombatGroup::GetDetectedTargetLocation('),
        section(group, 'unsigned char ActorCombatGroup::CombatGroup_IsTarget('),
        section(group, 'void ActorCombatGroup::CombatGroup_RemoveTarget('),
        section(group, 'void ActorCombatGroup::RemoveByTarget('),
        section(cover, 'bool ReservedCoverLocation::CanReserveCoverLocation('),
        section(group, 'template <>\nvoid BSSimpleArray<Actor*>::SetSize('),
        section(group, 'void ActorCombatGroup::FillTargetArray('),
        section(group, 'void ActorCombatGroup::FillMemberArray('),
        section('src/fallout/ai/combat/combatstate.cpp', 'bool ActorCombatGroup::CombatGroup_IsSearching('),
        section('src/fallout/ai/combatcontroller.cpp', 'ActorCombatGroup* CombatController::GetCombatGroup('),
        section('src/fallout/ai/combatcontroller.cpp', 'CombatState* CombatController::GetCombatState('),
        section('src/fallout/ai/combatcontroller.cpp', 'Actor* CombatController::GetAttacker('),
        section('src/fallout/ai/combatcontroller.cpp', 'CombatActor* CombatController::CombatController_GetTarget('),
        section('src/fallout/ai/combatcontroller.cpp', 'bool __fastcall CombatController_IsSearching('),
        section('src/fallout/ai/actor.cpp', 'Actor* CombatProcedure::GetAttacker('),
        section('src/fallout/ai/combat/combatprocedure.cpp', 'Actor* CombatProcedure::GetTarget('),
        section('src/fallout/ai/actor.cpp', 'CombatController* Actor::GetCombatController('),
        section('src/fallout/ai/actor.cpp', 'void Actor::UpdateCombatData('),
    ]
    (out / 'combat_target_bodies.inl').write_text('\n'.join(parts), encoding='latin1')


def menu_root_bodies(out):
    roots = 'src/fallout/misc/main.cpp'
    getters = 'src/staging/blk_005a0000_od.cpp'
    cleanup = 'src/staging/blk_004c0000_od.cpp'
    parts = (
        section(roots, 'NiPointer<SceneGraph> Main::spMenuRoot;', end=';'),
        section(roots, 'NiPointer<SceneGraph> Main::spMenuSceneGraph;', end=';'),
        section('src/fallout/interface/forenderedterminal.cpp',
                'NiPointer<NiNode> FORenderedTerminal::spGeometry;', end=';'),
        section(getters, 'SceneGraph* TESMain_GetMenuRoot()'),
        section(getters, 'SceneGraph* TESMain_Get3DMenuRoot()'),
        section(cleanup, 'void InterfaceSceneGraph_Destroy()'),
        section(cleanup, 'void __cdecl Interface3DSceneGraph_Destroy()'),
    )
    (out / 'menu_root_bodies.inl').write_text('\n'.join(parts), encoding='latin1')


def scene_support(out):
    # Same production definitions as the game, without pulling in the other
    # property factories or the plane implementation from the point unit.
    core = 'src/gamebryo2.2/corelibs/nimain/'
    point = core + 'console/nipoint3.inl'
    support = out / 'tile_scene_support.cpp'
    support.write_text('\n'.join((
        '#include "NiPropertyState.h"',
        '#include "RecursiveSpinLock.h"',
        '#include "NiPoint3.h"',
        '#include "NiMathTolerance.h"',
        '#include <cmath>',
        section(core + 'nipropertystate.cpp', 'RecursiveSpinLock NiPropertyState::ms_kPropertyLock;', end=';'),
        section(point, 'float NiPoint3::ComputeMagnitude() const'),
        section(point, 'float NiPoint3::UnitizeGetLength()'),
    )), encoding='latin1')
    return support


def run(arch, directory, optimize='/O2'):
    cl, env = find_msvc(arch)
    out = directory / arch
    out.mkdir(parents=True, exist_ok=True)
    prepare_selected_tree(ROOT, out, [], arch)
    flags = ['/nologo', '/MT', optimize, '/EHsc', '/Gy', '/MP4', '/std:c++17', '/Zc:sizedDealloc-',
             '/W4', '/WX', '/wd4099', '/wd4201', '/FIintrin.h']
    if arch == 'x86':
        flags.append('/wd4324')  # Intentional 16-byte alignment of heap blocks on Win32.
    # IntelliSense reads the original headers. Check them independently of
    # the generated game tree, including callers that use packed records.
    for packing in (4, 8):
        alignment = 4 if arch == 'x86' else packing
        subprocess.run([cl, *flags, '/Zs', f'/Zp{packing}', f'/DFNV_TEST_SCENE_PACK={alignment}',
                        '/I' + str(ROOT / 'include'), str(ROOT / 'tools/x64/sky_lifetime_smoke.cpp')],
                       cwd=out, env=env, check=True)
    flags.append('/I' + str(out / 'include'))
    sources = [str(ROOT / 'tools/x64' / (name + '.cpp')) for name in UNITS]
    sources.append(str(ROOT / 'src/fallout_shared/sky/skyobject.cpp'))
    if arch == 'x86':
        combat_target_bodies(out)
        menu_root_bodies(out)
        flags.extend(['/DFNV_TEST_COMBAT_TARGETS', '/DFNV_TEST_MENU_ROOTS', '/I' + str(out)])
        sources.append(str(ROOT / 'tools/x64/combat_target_smoke.cpp'))
        flags.append('/DFNV_TEST_SCENE_CSTRING')
        sources.append(str(ROOT / 'src/fallout_shared/bipedanim_ob1_variant.cpp'))
    # The lock lives in two game units; avoid importing unrelated perk and heap code.
    lock_source = out / 'combat_lock_bodies.cpp'
    base = 'src/staging/blk_00aa0000_od.cpp'
    cover = 'src/staging/blk_00980000_od.cpp'
    lock_source.write_text('\n'.join((
        '#include "BSReadWriteLock.h"',
        '#include "CombatCoverMap.h"',
        'extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();',
        'extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);',
        section(base, 'BSReadWriteLock::BSReadWriteLock()', end='{}'),
        section(base, 'void BSReadWriteLock::LockForRead('),
        section(base, 'bool BSReadWriteLock::IsWritingThread('),
        section('src/bscore/bsreadwritelock.cpp', 'void BSReadWriteLock::UnlockWrite(',
                'void BSReadWriteLock::UnlockRead('),
        section(cover, 'void CombatCoverMap::UnlockForWrite('),
        section(cover, 'bool CombatCoverMap::IsCurrentThreadWriting('),
        section('src/fallout/ai/combat/combatstate.cpp', 'void CombatCoverMap::LockForWrite('),
    )), encoding='latin1')
    sources.append(str(lock_source))
    sources.extend((str(scene_support(out)), str(ROOT / 'src/bscore/bsspinlock_h_unit.cpp')))
    image = out / 'tile.exe'
    subprocess.run([cl, *flags, *sources, '/Fe' + str(image), '/link', '/INCREMENTAL:NO',
                    '/OPT:REF', '/MACHINE:' + arch, 'user32.lib'], cwd=out, env=env, check=True)
    result = subprocess.run([str(image)], cwd=out, env=env, check=True, timeout=30,
                            stdout=subprocess.PIPE, text=True)
    print(f'{arch}:\n{result.stdout}', end='', flush=True)
    return result.stdout


def main():
    with TemporaryDirectory(prefix='fnv-scene-') as scratch:
        directory = Path(scratch)
        if run('x86', directory) != run('x64', directory):
            raise SystemExit('Native scene behavior differs between Windows x86 and x64')
    print('CELL, Tile, sky, weather and combat storage matched on both Windows targets.')


if __name__ == '__main__':
    main()
