#!/usr/bin/env python3
"""Win32 blend NIF payload checks after tools/build_niobject.py."""

import argparse
import subprocess

from build_niobject import BUILD
from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_aabb_index import function, unit
from test_scene_bounds import excerpt
from test_audio_core import selected_bodies
from x64_sources import prepare_selected_tree
from x86_blend_loaders import BLEND, BOOL, COPY, CTOR, FLOAT, MANAGER
from x86_blend_point import POINT
from x86_blend_rotation import ROTATION
from x86_blend_color import COLOR, COLOR_IO
from x86_blend_transform import TRANSFORM, SINGLE, STORAGE
from x86_blend_tread import TREAD, STORAGE as TREAD_STORAGE
from x86_tread_track import TRACK, COPY as TRACK_COPY, LOAD as TRACK_LOAD
from x86_interpolator import KEYED
from x86_float_interp import KEY
from x86_spline_data import DATA as SPLINE, BASIS, COMPUTE
from x86_spline_interpolators import INTERP, FLOAT as SPLINE_FLOAT, COMPACT as SPLINE_COMPACT
from x86_spline_interpolators import POINT as SPLINE_POINT, COMP_POINT as SPLINE_COMP_POINT
from x86_spline_interpolators import COLOR as SPLINE_COLOR, COMP_COLOR as SPLINE_COMP_COLOR
from x86_spline_copies import TRANSFORM as SPLINE_TRANSFORM, COMP_TRANSFORM as SPLINE_COMP_TRANSFORM
from x86_color_data import CRT, DATA as COLOR_DATA, IMAGE, OWNER
from x86_key_ranges import KEY as RANGES, STREAM_COPY
from x86_color_interpolator import INTERP as COLOR_INTERP, KEY as COLOR_KEY
from x86_position_io import DATA as POSITION_DATA
from x86_position_data import POINT as POSITION_INTERP


OUT = ROOT / 'out/win32-dec14-blend-test'
ANIM = 'src/gamebryo2.2/corelibs/nianimation/'
QUAT = 'src/gamebryo2.2/corelibs/nimain/niquaternion.cpp'
PARTS = {
    ANIM + 'niblendaccumtransforminterpolator.cpp': (
        'inline NiQuatTransform& NiQuatTransform::operator=(',),
    ANIM + 'niquattransform.cpp': (
        'void NiQuatTransform::LoadBinary(', 'void NiQuatTransform::SaveBinary('),
    ANIM + 'niquattransform.inl': ('NiQuatTransform::NiQuatTransform()',),
    QUAT: ('inline float NiAbsA6E(', 'void NiQuaternion::Snap(', 'void NiQuaternion::SaveBinary(',
           'void NiQuaternion::MakeUnitLength('),
    'src/gamebryo2.2/corelibs/nimain/niquaternion_od_variant.cpp': (
        'void NiQuaternion::ToRotationMatrix(NiMatrix3&', 'void NiQuaternion::ToRotationMatrix(NiMatrix3*'),
    'src/fallout_shared/bgsdecalmanager.cpp': ('void NiMatrix3::SetCol(unsigned int uiIndex, float',),
}


def run(reuse_headers, sources=None, mode='Od'):
    cl, env = find_msvc('x86')
    OUT.mkdir(parents=True, exist_ok=True)
    sources = sources or OUT / 'sources'
    support = ROOT / 'tools/x64'
    providers = ('NiObject', 'NiRefObject', 'NiMemObject', 'NiViewerStrings', 'NiRTTI',
                 'NiStreamGroup', 'NiStrings', 'NiMatrix3', 'NiPoint3')
    libs = [BUILD / (name + '.lib') for name in providers]
    if not all(lib.is_file() for lib in libs):
        raise SystemExit('Run tools/build_niobject.py before the blend stream test')
    units = (BLEND, CTOR, COPY, FLOAT, BOOL, POINT, ROTATION, COLOR, TRANSFORM, SINGLE,
             TRACK, TRACK_COPY, TRACK_LOAD, KEYED, TREAD, TREAD_STORAGE, SPLINE, COMPUTE,
             INTERP, SPLINE_FLOAT, SPLINE_COMPACT, SPLINE_POINT, SPLINE_COMP_POINT,
             SPLINE_COLOR, SPLINE_COMP_COLOR, SPLINE_TRANSFORM, SPLINE_COMP_TRANSFORM,
             COLOR_DATA, ANIM + 'nicolordata_h_unit.cpp', RANGES, ANIM + 'nieulerrotkey.cpp',
             COLOR_INTERP, COLOR_KEY, POSITION_DATA, ANIM + 'niquaternioninterpolator.cpp',
             ANIM + 'nitransforminterpolator.cpp', ANIM + 'bsrotaccumtransfinterpolator.cpp')
    if not reuse_headers:
        # The two generated test units include this local header through
        # extracted bodies, outside the source tree's include traversal.
        prepare_selected_tree(ROOT, sources, [
            *units, MANAGER, STORAGE, KEY, BASIS, QUAT, POSITION_INTERP, ANIM + 'niposkey_decls.h',
            ANIM + 'nirotdata.cpp', ANIM + 'nirotkey.cpp',
            ANIM + 'nitransformdata.cpp',
        ], 'x86')
    # Exercise the full data owner and real streamed deep copy.
    callbacks = unit(OWNER)
    channels = unit(ANIM + 'nigeommorphercontroller.cpp')
    slots = [line for line in unit(CRT).splitlines()
             if ('[19] =' in line or '[23] =' in line) and 'FnvKeys::registry.' in line
             and any(tag in line for tag in ('.sizes', '.registered', '::Equal]', '::Create]',
                                             '::Save]', '::Delete]', '::Allocate]', '::Copy]',
                                             '::Interpolate]', '::Insert]'))]
    if len(slots) != 20:
        raise ValueError('Check color track registry')
    positions = [line for path in (CRT, MANAGER) for line in unit(path).splitlines()
                 if 'FnvKeys::registry.' in line and any(f'[{i}] =' in line for i in (7, 8, 9, 11))
                 and any(tag in line for tag in ('.sizes', '.registered', '::Create]', '::Save]',
                                                 '::Allocate]', '::Copy]', '::Delete]'))]
    if len(positions) != 28:
        raise ValueError('Check position track registry')
    rotations = [line for line in unit(CRT).splitlines()
                 if 'FnvKeys::registry.' in line and any(f'[{i}] =' in line for i in (13, 14, 15, 17))
                 and any(tag in line for tag in ('.sizes', '.registered', '::Create]', '::Save]',
                                                 '::Allocate]', '::Copy]', '::Delete]'))]
    if len(rotations) != 28:
        raise ValueError('Check rotation track registry')
    fills = [line for line in unit(CRT).splitlines()
             if 'FnvKeys::registry.functions[FnvKeys::Fill]' in line and 'FnvRotation::' in line]
    if len(fills) != 5:
        raise ValueError('Check rotation fill callbacks')
    rotations.extend(fills)
    equals = [line for line in unit(CRT).splitlines()
              if 'FnvKeys::registry.functions[FnvKeys::Equal]' in line
              and any(f'[{i}] =' in line for i in (12, 13, 14, 15, 17))]
    if len(equals) != 5:
        raise ValueError('Check rotation equality callbacks')
    rotations.extend(equals)
    sample = [line for line in unit(CRT).splitlines()
              if ('FnvKeys::Interpolate]' in line or 'FnvKeys::Insert]' in line)
              and any(f'[{i}] =' in line for i in (12, 13, 14, 15, 17)) and 'nullptr' not in line]
    if len(sample) != 9:
        raise ValueError('Review Win32 quaternion sampling and insertion slots')
    rotations.extend(sample)
    rot_key = unit(ANIM + 'nirotkey.cpp')
    quat = unit(QUAT)
    keys = 'src/staging/blk_00a20000_o2.cpp'
    for address, key_mode in (('a2aa50', 1), ('a28620', 2), ('a2baa0', 3), ('a2d5b0', 5)):
        body = callbacks.split('// @fnv 0x00' + address)[1].split('\n}')[0]
        first = body.split('(int ')[1].split(',')[0]
        second = body.split(', int ')[1].split(')')[0]
        positions.append(f'    {{ int {first} = 1, {second} = {key_mode};')
        positions.extend(line for line in body.splitlines()
                         if line.strip().startswith(('int iVar1 =', 'unsigned int idx =')))
        for op in ('Equal', 'Fill', 'Interpolate', 'Insert'):
            positions.append(next(line for line in body.splitlines()
                                  if f'FnvKeys::registry.functions[FnvKeys::{op}]' in line))
        positions.append('    }')
    (OUT / 'color_data_bodies.inl').write_text('\n'.join([
        '#include "NiColorData.h"', '#include "fnv_win32_color_keys.h"', '#include "fnv_equal_four.h"',
        '#include "fnv_win32_key_release.h"', '#include "MemoryManager.h"', 'extern MemoryManager g_memoryManager;',
        function(unit(IMAGE), 'const NiRTTI* NiColorData::GetRTTI()'),
        '#include "NiColorInterpolator.h"',
        function(unit(IMAGE), 'void NiColorInterpolator::SetColorData('),
        function(channels, 'unsigned int NiColorInterpolator::GetColorKeyCount('),
        function(channels, 'unsigned char NiColorInterpolator::GetColorKeySize('),
        function(callbacks, 'bool NiAnimationKey::FindKeyIndex('),
        function(unit(STREAM_COPY), 'void NiObject::ResolveObjectPointer('),
        function(callbacks, 'void __cdecl Runtime_CopyFloatAndTail('),
        function(callbacks, 'void __cdecl NiStepPosKey_DeleteArray('),
        function(callbacks, 'int __cdecl AreFloatsEqual(const float*'),
        function(unit('src/gamebryo2.2/corelibs/niconsolerenderer/niconsoledirect3dtexture.cpp'),
                 'bool __cdecl CompareHelpers('),
        function(callbacks, 'bool __cdecl Object_CompareHelpers_Thunk('),
        'static void RegisterTestColors() {', *slots, '}',
        '#include "NiPosData.h"', '#include "NiPoint3Interpolator.h"', '#include "fnv_win32_position_io.h"',
        '#include "niposkey_decls.h"',
        function(unit(ANIM + 'niposkey.cpp'), 'NiPoint3 PositionKeyInterpolator::InterpolatePosition('),
        '#include "fnv_position_curve.h"', '#include "fnv_position_curve.inl"',
        function(unit(ANIM + 'niposkey.cpp'), 'bool AreDataEqual(const A27760Data*'),
        function(callbacks, 'bool __cdecl Object_AreDataEqual_Thunk('),
        function(callbacks, 'bool __cdecl EqualBezierPosition('),
        function(callbacks, 'bool __cdecl EqualTCBPosition('),
        excerpt('src/gamebryo2.2/corelibs/nimain/nitimecontroller.cpp', 'void __cdecl Object_DoNothing()\n', '{}'),
        '#include "fnv_position_insert.inl"',
        excerpt('src/staging/blk_00a40000_o2.cpp', 'void __cdecl NiInterpScalar_AdjustBezier(float a0,', '\n}'),
        excerpt(ANIM + 'niposkey.cpp', 'static const NiPoint3 defaultPosition', ';'),
        function(unit(ANIM + 'niposkey.cpp'), 'NiPoint3 __cdecl GetKeyPosAtTime('),
        'static void RegisterTestPositions() {', *positions, '}',
        '#include "fnv_win32_rotation_io.inl"',
        '#include <fnv_asm_helpers.h>', '#include "fnv_win32_rotation_fill.inl"',
        unit(QUAT)[unit(QUAT).index('// @fnv 0x00a6dd50'):unit(QUAT).index('// @fnv 0x00a6e1f0')],
        function(unit('src/staging/blk_00a80000_o2.cpp'), 'NiQuaternion __cdecl NiQuaternion_Exp('),
        '#include "NiRotData.h"', '#include "fnv_win32_rotation_data.inl"',
        '#include "NiTransformData.h"', '#include "fnv_win32_transform_data.inl"',
        excerpt(keys, 'static bool EqualRotationKey(', 'return EqualRotationKey(*apObjA, *apObjB);\n}'),
        excerpt(keys, 'bool NiBezRotKey_Equal(', 'key1->intermediate);\n}'),
        excerpt(keys, 'bool BezRotKeyEqual(', 'kB.controls[1]);\n}'),
        excerpt(keys, 'bool Object_ForwardCall_00a2d680(', '\n}'),
        rot_key[:rot_key.index('// 22-byte covered span:')],
        '#undef KEY_AT', '#undef KEY_TIME',
        function(quat, 'void NiQuaternion::Slerp('),
        function(quat, 'inline float QuaternionSqrt('),
        next(line for line in quat.splitlines() if line.startswith('static constexpr unsigned int DAT_011a9e98')),
        function(quat, 'void NiQuaternion::FromRotationMatrix('),
        quat[quat.index('static constexpr double DAT_0109c9d0'):quat.index('static inline float isqrt_approx_in_neighborhood(')],
        '#include "fnv_win32_rotation_sample.inl"',
        'static void RegisterTestRotations() {', *rotations, '}',
    ]), encoding='latin1')
    # Exercise the four production loaders in order on the real NiStream.
    # Isolate the payload from the unrelated controller update vtables.
    time = 'src/gamebryo2.2/corelibs/nimain/nitimecontroller'
    time_header = unit(time + '.h')
    transform = (ROOT / 'tools/x64/fnv_win32_transform_controller.inl').read_text()
    transforms = function(transform, 'void NiTransformController::LoadBinary(')
    main = 'src/gamebryo2.2/corelibs/nimain/'
    rtti = unit(main + 'niintegersextradata_ob1_variant.cpp')
    (OUT / 'transform_playback.inl').write_text(''.join([
        function(rtti, 'inline const NiRTTI* NiRTTI::GetBaseRTTI() const'),
        function(rtti, 'inline bool NiObject::IsKindOfType('),
        function(unit(main + 'niobject.h'), 'NiObject* NiObject::DynamicCast('),
        function(transform, 'static NiQuatTransform LocalPose(')
        .replace('static_cast<const NiAVObject*>', 'reinterpret_cast<const TestNode*>'),
        *(function(transform, signature).replace('NiTransformController::', 'TestPlayback::')
          .replace('NiUpdateData&', 'PlaybackTime&')
          .replace('static_cast<NiAVObject*>', 'reinterpret_cast<TestNode*>')
          for signature in ('void NiTransformController::Update(',
                            'NiInterpolator* NiTransformController::GetInterpolatorAtIndex(',
                            'void NiTransformController::SetInterpolatorForTarget(',
                            'bool NiTransformController::ControlsTransform(',
                            'NiBlendInterpolator* NiTransformController::GetBlendInterpolator('))
    ]), encoding='latin1')
    time_code = unit(time + '.cpp')
    single_code = unit(ANIM + 'nisingleinterpcontroller.cpp')
    (OUT / 'controller_read_bodies.inl').write_text(''.join([
        time_code[time_code.index('template <class T> inline void BinarySave_a6d730'):
                  time_code.index('void NiTimeController::SaveBinary(')].replace('NiTimeController', 'TestTimeLink'),
        function(time_code, 'void NiTimeController::Start(').replace('NiTimeController', 'TestTimeLink'),
        *(function(body, ret + owner + '::' + name + '(')
          .replace('NiTimeController', 'TestTimeLink').replace('NiSingleInterpController', 'TestSingleLink')
          for body, owner in ((time_code, 'NiTimeController'), (single_code, 'NiSingleInterpController'))
          for ret, name in (('bool ', 'RegisterStreamables'), ('void ', 'SaveBinary'), ('bool ', 'IsEqual'))),
        time_header[time_header.index('inline unsigned int NiStream::GetFileVersion()'):
                    time_header.index('inline void NiTimeController::SetControllerActive')],
        function(unit(time + '.cpp'), 'void NiTimeController::LoadBinary(')
        .replace('NiTimeController::', 'TestTimeLink::'),
        function(unit(ANIM + 'niinterpcontroller.cpp'), 'void NiInterpController::LoadBinary(')
        .replace('NiTimeController::', 'TestTimeLink::').replace('NiInterpController::', 'TestInterpLink::'),
        function(unit(ANIM + 'nisingleinterpcontroller.cpp'), 'void NiSingleInterpController::LoadBinary(')
        .replace('NiInterpController::', 'TestInterpLink::').replace('NiSingleInterpController::', 'TestSingleLink::'),
        transforms.replace('NiTransformController::LoadBinary', 'TestTransformLink::LoadBinary')
        .replace('NiSingleInterpController::', 'TestSingleLink::'),
        function(unit(ANIM + 'nitransformcontroller_o2_nood_variant.cpp'),
                 'void NiTransformController::LinkObject(')
        .replace('NiTransformController::', 'TestTransformLink::')
        .replace('NiSingleInterpController::', 'TestSingleLink::'),
        function(transform, 'void NiTransformInterpolator::SetPoseValue('),
    ]), encoding='latin1')
    # Compile the production interpolator separately from its unrelated VATS neighbor.
    point = (sources / POSITION_INTERP).read_text(encoding='latin1')
    (OUT / 'point.cpp').write_text(
        '#define FNV64_NIPOINTER_INLINE_BODIES\n#include "NiRefObject_inline.h"\n'
        + point[point.index('#include "fnv_win32_position_interp.inl"'):], encoding='latin1')
    # Exclude the unrelated array allocator from the basis unit.
    basis = (sources / BASIS).read_text(encoding='latin1')
    (OUT / 'spline_basis_bodies.inl').write_text(
        basis[:basis.index('extern int DAT_0109a2a4;')]
        + function(unit('src/staging/blk_00a80000_o2.cpp'), 'void NiCompUtility_DecompressFloatArray('),
        encoding='latin1')
    keys = (sources / KEY).read_text(encoding='latin1')
    (OUT / 'blend_key_bodies.inl').write_text(
        keys[keys.index('typedef void(__cdecl* FloatKeyInterpolation'):keys.index('// Selects a key interval')]
        + function(keys, 'float NiFloatKey::InterpolatePosition('), encoding='latin1')
    # Run both controller methods with actual NiBlendTransformInterpolator
    # arrays, without requiring the unrelated controller virtual table.
    storage = (sources / STORAGE).read_text(encoding='latin1')
    (OUT / 'blend_storage_bodies.inl').write_text(''.join(
        function(storage, 'void NiMultiTargetTransformController::' + method + '(')
        .replace('NiMultiTargetTransformController::', 'TestTargets::')
        for method in ('AllocateStorage', 'ClearInterpolators')), encoding='latin1')
    manager = (sources / MANAGER).read_text(encoding='latin1')
    view = OUT / 'blend_view.cpp'
    lookup = 'bool NiTMapBase<NiTPointerAllocator<unsigned int>, NiObject*, NiObject*>::GetAt('
    view.write_text('#include "NiControllerManager.h"\n#include "NiControllerSequence.h"\n#include "NiTPointerMap.h"\n'
                    + 'template <>\n' + function(manager, lookup) + '\n'
                    + function(manager, 'struct ItemBinding').rstrip() + ';\n'
                    + function(manager, 'NiControllerSequence* __fastcall FindItemByBindingId(')
                    + manager[manager.index('#include "fnv_win32_blend_view.h"'):], encoding='latin1')
    # Compile the production accumulated blend; A574B0 is an unrelated
    # filesystem helper in the same unit, with its own CRT dependency.
    accum = unit(ANIM + 'niblendaccumtransforminterpolator.cpp')
    accum = accum[:accum.index('void _fnv_CopyFilePath(')] + accum[accum.index('// @fnv 0x00a39530'):]
    accum = accum.replace('../../../../include/', '')
    (OUT / 'accum.cpp').write_text(accum, encoding='latin1')
    constants = []
    for path, name in ((QUAT, 'g_fSnapEpsilonA6E'), (ANIM + 'niquattransform.cpp', 'kInvalidTransformValue')):
        declaration, = (line for line in (ROOT / path).read_text(encoding='latin1').splitlines()
                        if line.startswith('static ') and f'float {name} =' in line)
        constants.append(declaration)
    colors = unit(COLOR_IO)
    comparison = unit('src/fallout_shared/bgsprimitive.cpp')
    quaternion = (sources / QUAT).read_text(encoding='latin1')
    constants += [
        '#include "fnv_native_viewer_strings.inl"',
        '#include "NiColorA.h"',
        function(unit('src/bsshader/imagespaceeffectparam.h'), 'NiColorA::NiColorA('),
        function(comparison, 'bool NiColorA::operator==('),
        function(comparison, 'bool NiColorA::operator!=('),
        function(unit(QUAT), 'void NiColorA::LoadBinary('),
        colors[colors.index('struct FUN_00a698a0_stream;'):colors.index('void NiColorA::SaveBinary(')],
        function(colors, 'void NiColorA::SaveBinary('),
        function(unit('src/gamebryo2.2/corelibs/nisystem/console/nisystem.inl'), 'int __cdecl NiSprintf('),
        function(colors, 'char* NiColorA::GetViewerString('),
        function(unit(QUAT), 'char* NiQuaternion::GetViewerString('),
        function(quaternion, 'static inline float isqrt_approx_in_neighborhood('),
        function(quaternion, 'void NiQuaternion::FastNormalize('),
        '#include "fnv_win32_quat_transform_view.inl"',
        excerpt('src/fallout_shared/globalfunc.cpp', 'inline NiPoint3::NiPoint3(float fX', '{}'),
        excerpt('src/fallout_shared/globalfunc.cpp', '#define M3_ROW_DOT_V(i)', '#undef M3_ROW_DOT_V'),
        '#include "fnv_win32_quat_math.inl"',
        function(unit(ANIM + 'niblendaccumtransforminterpolator.inl'),
                 'void NiBlendAccumTransformInterpolator::ClearAccumulatedTransform('),
        '#include "fnv_invalid_rotation.h"', '#include "NiQuaternionInterpolator.h"',
    ]
    (OUT / 'blend_stream_bodies.inl').write_text(
        '\n'.join(constants) + '\n' + selected_bodies(ROOT, PARTS), encoding='latin1')
    image = OUT / 'blend-stream.exe'
    subprocess.run([
        cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Zc:sizedDealloc-', '/MP4', '/FIintrin.h',
        '/FI' + str(sources / 'include/fnv_x64.h'),
        '/DFNV_TEST_COMPILED_NIOBJECT', '/I' + str(sources / 'include'), '/I' + str(sources / ANIM),
        '/I' + str(OUT), '/' + mode, str(support / 'blend_stream_smoke.cpp'),
        *(str(sources / unit) for unit in units), str(view), str(OUT / 'accum.cpp'), str(OUT / 'point.cpp'),
        *(str(support / (name + '.cpp')) for name in (
            'fnv_native_nistream', 'fnv_native_nistream_load', 'fnv_native_nistream_strings',
            'fnv_native_global_new')),
        *map(str, libs), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86',
    ], cwd=OUT, env=env, check=True)
    if not is_native_image(image, 'x86'):
        raise RuntimeError('Expected a Win32 blend test executable')
    subprocess.run([image], cwd=OUT, env=env, check=True, timeout=15)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--reuse-headers', action='store_true', help='Reuse the existing native test header tree')
    parser.add_argument('--mode', choices=('Od', 'O2'), default='Od')
    args = parser.parse_args()
    run(args.reuse_headers, mode=args.mode)
