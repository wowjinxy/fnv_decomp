"""Win32 melee targeting: compile the real procedure bodies against observed actor inputs."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import section


def run():
    cl, env = find_msvc('x86')
    ai = 'src/fallout/ai/'
    melee = ai + 'combat/combatprocedureattackmelee.cpp'
    engine = 'src/gamebryo2.2/corelibs/'
    renderer = engine + 'nimain/nirenderer.cpp'
    paths = 'src/fallout_shared/pathfinding/'
    refs = 'src/staging/blk_00c40000_od_ob1_variant.cpp'
    bodies = [
        section('tools/x64/fnv_native_nirefobject.inl', 'void NiRefObject::IncRefCount()',
                'void NiRefObject::DecRefCount()'),
        section(refs, 'inline void PathingSolution::IncRefCount('),
        section(refs, 'inline void PathingSolution::DecRefCount('),
        section(engine + 'nimain/nipoint3.cpp', 'const NiPoint3 NiPoint3::ZERO{};', end=';'),
        section(renderer, 'inline NiPoint3 NiPoint3::operator+('),
        section(renderer, 'inline NiPoint3 NiPoint3::operator-('),
        section(engine + 'niparticle/nipsysturbulencefieldmodifier.cpp', 'inline float NiPoint3::SqrLength() const'),
        section(ai + 'movement/actormover.cpp', 'unsigned int ActorMover::GetPreferredMoveModeType('),
        section(ai + 'movement/actormover.cpp', 'unsigned int ActorMover::GetMoveMode('),
        section(ai + 'movement/actormover.cpp', 'unsigned int ActorMover::GetPreferredMoveMode('),
        section(ai + 'movement/actormover.cpp', 'void ActorMover::ForceMoveMode('),
        section(ai + 'movement/actormover.cpp', 'void ActorMover::UpdateTurnTimer('),
        section(ai + 'movement/actormover.cpp', 'bool PathingSolution::PathingSolution_IsValid('),
        section(ai + 'movement/actormover.cpp', 'bool ActorMover::HasPathingSolution('),
        section(ai + 'movement/actormover.cpp', 'bool ActorMover::IsPathingComplete('),
        section('src/fallout_shared/teleportdata.cpp', 'bool Actor::IsPathingComplete('),
        section(paths + 'pathsmootherpov.cpp', 'bool PathingSolution::IsIncomplete('),
        section(paths + 'pathingsolution.cpp', 'unsigned int PathingSolution::GetVirtualNodeCount('),
        section(paths + 'pathingsolution.cpp', 'unsigned int PathingSolution::GetNodeCount('),
        section(paths + 'pathmanager.cpp', 'ActorPathingMessage::ActorPathingMessage()'),
        section(paths + 'pathmanager.cpp', 'ActorPathingMessage::ActorPathingMessage(PATHING_MESSAGE_TYPE'),
        section(paths + 'pathmanager.cpp', 'ActorPathingMessage& ActorPathingMessage::operator=('),
        section(paths + 'pathmanager.h', 'ActorPathingMessage::~ActorPathingMessage()'),
        section(ai + 'movement/playermover.cpp', 'void PlayerMover::UpdateTurnTimer('),
        section(ai + 'movement/playermover.cpp', 'void PlayerMover::SetMoveModePreference('),
        section(ai + 'movement/playermover.cpp', 'void PlayerMover::ClearMoveModePreference('),
        section(ai + 'movement/playermover.cpp', 'void PlayerMover::UpdatePlayerStatus('),
        section(ai + 'movement/playermover.cpp', 'void PlayerMover::ClearMode('),
        section(melee, 'void Actor::ForceMoveMode('),
        section('src/staging/blk_006a0000_od.cpp', 'bool PathingLocation::QUnused('),
        section('src/fallout_shared/pathfinding/pathfind.cpp', 'void PathingLocation::SetUnused('),
        section('src/staging/blk_008c0000_od.cpp', 'void PathingRequest::PathingRequest_SetNoDestination('),
        section(ai + 'movement/actormover.cpp', 'PathingLocation* ActorMover::GetPathingLocation('),
        section('src/fallout_shared/tesobjectcell.cpp', 'unsigned int PlayerMover::GetActorStateFlags('),
        section(ai + 'actor.cpp', 'unsigned int Actor::GetActorStateFlags('),
        section(ai + 'actor.cpp', 'bool ::Actor::IsMoving_004938e0('),
        section(ai + 'combatcontroller.cpp', 'Actor* CombatController::GetAttacker('),
        section(ai + 'combatcontroller.cpp', 'CombatActor* CombatController::CombatController_GetTarget('),
        section(ai + 'actor.cpp', 'Actor* CombatProcedure::GetAttacker('),
        section(ai + 'combat/combatprocedure.cpp', 'Actor* CombatProcedure::GetTarget('),
        section(melee, 'float CombatProcedureAttackMelee::GetFacingTargetDistance('),
        section(melee, 'bool CombatProcedureAttackMelee::IsTargetMovingAway('),
    ]
    with TemporaryDirectory(prefix='combat-melee-') as folder:
        out = Path(folder)
        (out / 'melee_bodies.inl').write_text('\n'.join(bodies), encoding='latin1')
        exe = out / 'melee.exe'
        for opt in ('/Od', '/O2'):
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/FIintrin.h', opt,
                            '/I' + str(out), '/I' + str(ROOT / 'include'),
                            str(ROOT / 'tools/x64/combat_melee_smoke.cpp'), '/Fe' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 test image')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {opt}: path replies, completion, 256 destination flags, movement dispatch, melee roles, cache and distance passed')


if __name__ == '__main__':
    run()
