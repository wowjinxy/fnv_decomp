"""Win32 native sphere and union tables, scalar dispatch and child ownership."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_collision_stream import COLLISION, SPHERE, UNION_UNITS
from x86_collision_tables import OWNER, READER

HEADERS = ['include/NiBoundingVolume.h', 'include/NiSphereBV.h', 'include/NiUnionBV.h']


def volumes():
    sphere = source(SPHERE)
    point = source('src/gamebryo2.2/corelibs/nimain/nipoint3.cpp')
    plane = source('src/gamebryo2.2/corelibs/nimain/niplane.cpp')
    assert '#include "fnv_win32_sphere_volume.inl"' in sphere
    assert '#include "fnv_win32_volume_stream.inl"' in source(READER)
    return '\n'.join([
        '#include <cassert>\n#include <cstring>\n#include "fnv_sphere_init.h"',
        '#include "NiSphereBV.h"\n#include "NiTPrimitiveArray.h"',
        '#include "fnv_win32_collision_tables.inl"\n#include "fnv_win32_volume_stream.inl"',
        '#include "fnv_native_stream_bytes.h"\n#include "fnv_native_viewer_strings.inl"',
        '#include "NiViewerStrings.h"',
        method(source('tools/x64/fnv_native_niobject.inl'), 'void AppendViewerString('),
        next(line for line in point.splitlines() if line.startswith('const NiPoint3 NiPoint3::ZERO')),
        method(point, 'char* NiPoint3::GetViewerString_00a59af0('),
        method(source('tools/x64/fnv_win32_skin_points.inl'), 'void NiPoint3::LoadBinary('),
        method(plane, 'void NiSphere::LoadBinary('), method(plane, 'void NiSphere::SaveBinary('),
        sphere[sphere.index('class LocalPt3\n'):sphere.index('inline NiPoint3 NiPoint3::operator-')].replace(
            '#include "../../../../include/NiPoint3.h"', ''),
        '#include "fnv_win32_sphere_volume.inl"',
    ])


def run():
    units = [source(COLLISION + name) for name in UNION_UNITS]
    units[0] = units[0][units[0].index('#include "NiUnionBV.h"'):]
    setup = [s for s in source(OWNER).splitlines() if 'tables.loaders[' in s
             and 'reinterpret_cast<PFN>(FnvCollision::Load' in s]
    assert len(setup) == 3
    check('collision_stream', '\n'.join([
        volumes(), '#include "NiUnionBV.h"', 'void install() { using PFN = FnvCollision::Callback;',
        *setup, '}', '#include "collision_stream_smoke.inl"',
    ]), HEADERS, native_allocator=True, companions=units)


if __name__ == '__main__':
    run()
