"""Win32 raw zero-vector copies and sphere record initialization, no virtual calls."""
from pathlib import Path
import subprocess
import time
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_scene_bounds import excerpt
from x64_startup_crt import numeric_storage


def run():
    point = 'src/gamebryo2.2/corelibs/nimain/nipoint3.cpp'
    sphere = 'src/gamebryo2.2/corelibs/nicollision/nispherebv.cpp'
    source = excerpt(point, 'const NiPoint3 NiPoint3::ZERO', ';') + '\n'
    source += excerpt(sphere, 'NiSphereBV* __fastcall InitSphereFromParams(', '\n}')
    crt = numeric_storage()
    source += '\n' + crt[crt.index('double FUN_00ec6054('):crt.index('\n', crt.index('float sqrt_004019b0('))]
    source += '\n' + '\n'.join((
        excerpt('src/staging/blk_00440000_od.cpp', 'float __cdecl NiSqrt_004579e0(float value)', '\n}'),
        excerpt('src/gamebryo2.2/corelibs/nimain/console/nipoint3.inl',
                'float NiPoint3::ComputeMagnitude() const', '\n}'),
        excerpt('src/gamebryo2.2/corelibs/niparticle/nipsysgravityfieldmodifier_od_variant.cpp',
                'void NiPoint3::Unitize()', '\n}'),
    ))
    native = ROOT / 'tools/x64'
    vectors = 'src/fallout/ai/combat/combatgroup_iso_variant.cpp'
    # Compare the old inline roll code to the retained native provider.
    roll = (ROOT / 'src/gamebryo2.2/corelibs/nianimation/nirollcontroller.cpp').read_text(encoding='latin1')
    roll = roll[roll.index('#define ROLL_M3_ROW'):roll.index('#undef ROLL_M3_ROW') + len('#undef ROLL_M3_ROW')]
    roll = roll.replace('NiMatrix3::MakeZRotation', 'TestRollMatrix::MakeZRotation')
    doors = '\n'.join((
        excerpt('src/fallout_shared/magic/effectitem.cpp', 'float __cdecl BSMAX_00404010(float fA, float fB)', '\n}'),
        excerpt('src/fallout_shared/extradatalist.cpp', 'TESObjectREFR* ExtraDataList::GetRandomTeleportMarker()', '\n}'),
        excerpt('src/fallout_shared/tesobjectrefr.cpp', 'TESObjectREFR* TESObjectREFR::GetRandomTeleportMarker()', '\n}'),
        excerpt(vectors, 'inline NiPoint3::NiPoint3(float', '\n{}'),
        excerpt(vectors, 'inline NiPoint3 NiPoint3::operator+(', '\n}'),
        excerpt('tools/x64/fnv_asm_helpers.h', 'inline void fnv_SinCos(', '\n}'),
        roll,
        excerpt('src/fallout_shared/tesobjectweap.cpp', 'void __cdecl NiSinCos_004169a0(float fRadians', '\n}'),
        excerpt('src/fallout_shared/tesnpc.cpp', 'void NiMatrix3::MakeZRotation(float fAngle)', '\n}'),
        excerpt('src/fallout_shared/globalfunc.cpp', '#define M3_ROW_DOT_V(i)', '#undef M3_ROW_DOT_V'),
        excerpt('src/fallout_shared/pathfinding/pathingrequestlos.cpp', 'float WrapAngle(float afAngle)', '\n}'),
        excerpt('src/fallout_shared/tesobjectrefr.cpp', 'NiPoint3 TESObjectREFR::GetDeltaForAngle(', '\n}'),
        excerpt('src/staging/blk_00500000_od.cpp', 'void __cdecl TESObjectDOOR_LinkRandomTeleportDoors(', '\n}'),
    ))
    extra = (native / 'fnv_native_tes_extra_list.inl').read_text()
    reference = (native / 'fnv_native_tes_reference_cell.inl').read_text()
    source += '\n' + '\n'.join((
        extra[extra.index('std::recursive_mutex& NativeExtraListLock'):extra.index('void SetPresent')],
        extra[extra.index('BSExtraData* FindExtra'):extra.index('struct CellEditorIDExtra')],
        extra[extra.index('BSExtraData* BaseExtraList::GetExtraData'):extra.index('ExtraActorCause::~ExtraActorCause')],
        next(line for line in reference.splitlines() if line.startswith('ExtraDataList* TESObjectREFR::GetExtraData()')),
        excerpt('src/fallout_shared/extradataobjects.cpp', 'ExtraTeleport::ExtraTeleport(TeleportableReference* p)', '\n}'),
        excerpt('src/fallout_shared/extradatalist.cpp', 'RadioReferenceData* FUN_004182e0_shell::', '\n}'),
        excerpt('src/bssystem/console/bscontentpackage_console.cpp', 'TeleportableReference* TESObjectREFR::GetTeleport()', '\n}'),
        excerpt('src/fallout_shared/teleportdata.cpp', 'void* TeleportableReference::GetTeleportSpace()', '\n}'),
        excerpt('src/fallout_shared/teleportdata.cpp', 'TESObjectCELL* TeleportableReference::GetTeleportCell()', '\n}'),
        excerpt('src/fallout_shared/teleportdata.cpp', 'void TeleportableReference::SetConnectedCellsPublic(', '\n}'),
        excerpt('tools/x64/fnv_native_tes_cell.inl', 'void TESObjectCELL::SetTempPublic(', '\n}'),
    ))
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-zero-') as temp:
        out = Path(temp)
        (out / 'point_zero_bodies.inl').write_text(source, encoding='latin1')
        (out / 'door_pair.inl').write_text(doors, encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = out / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'include'), '/I' + temp,
                            str(ROOT / 'tools/x64/point_zero_smoke.cpp'), '/Fe:' + str(exe),
                            '/link', '/MACHINE:X86', '/INCREMENTAL:NO'], cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise ValueError('expected a Win32 test executable')
            subprocess.run([exe], cwd=out, timeout=15, check=True)
            # Windows can briefly retain a mapping after the process exits.
            for attempt in range(21):
                try:
                    exe.unlink()
                    break
                except PermissionError:
                    if attempt == 20:
                        raise
                    time.sleep(0.1)


if __name__ == '__main__':
    run()
