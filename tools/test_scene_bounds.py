"""Exercise the Win32 getter and scene-bound consumers in isolation."""
from pathlib import Path
import subprocess
import time
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from x64_sources import port_source


def excerpt(path, begin, end):
    original = (ROOT / path).read_text(encoding='latin1')
    code = port_source(original, path, 'x86')
    first = code.index(begin)
    return code[first:code.index(end, first) + len(end)]


def run():
    # Use the actual definitions and arithmetic of the reconstructed units.
    sphere = 'src/staging/blk_00ea0000_o2.cpp'
    bodies = [
        excerpt('src/fallout_shared/bipedanim.cpp', 'unsigned int NiMaterialProperty_GetType()\n{', '\n}'),
        excerpt('src/gamebryo2.2/corelibs/nimain/niavobject_od_variant.cpp',
                'int __cdecl NiShadeProperty_GetType()\n{', '\n}'),
        excerpt('src/fallout_shared/tesscriptfunctions.cpp', 'int __cdecl NiStencilProperty_GetType()\n{', '\n}'),
        excerpt('src/staging/blk_00420000_od.cpp', 'int __cdecl NiZBufferProperty_GetType()\n{', '\n}'),
        # Native support headers are copied verbatim, not passed through port_source.
        (ROOT / 'tools/x64/fnv_menu_shade.h').read_text().split('#include "NiShadeProperty.h"', 1)[1],
        excerpt('tools/x64/fnv_scene_emittance.inl', '// 00569410:', '\n}'),
        excerpt('src/gamebryo2.2/corelibs/nimain/nibound.cpp',
                'NiBound::NiBound() = default;', 'NiBound DAT_011f4288;'),
        excerpt('src/fallout/ai/combat/combatthreatmap.cpp',
                'struct FUN_0043d450_Owner\n', 'return pBound;\n}'),
        excerpt('src/staging/blk_00c60000_o2.cpp', 'inline float BC6D6B0Sqrtf(',
                'm_fHitDistance = fDist > 0.0f ? fDist : 0.0f;\n}'),
        excerpt(sphere, 'class FloatMatrix3;\n\nclass LocalVector3\n', '\n};'),
        excerpt(sphere, 'struct SphereBound\n', 'return projection * projection >= distance * directionSquared;\n}'),
        excerpt('src/bsshader/bsfadenodeculler.cpp', 'struct SpawnedObject\n',
                'pTarget->m_uiObjectFlags = uFlags;\n}'),
    ]
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='scene-bounds-') as temp:
        out = Path(temp)
        (out / 'scene_bound_bodies.inl').write_text('\n'.join(bodies), encoding='latin1')
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), '/I' + temp,
                            str(ROOT / 'tools/x64/scene_bound_smoke.cpp'), '/Fe:' + str(image),
                            '/link', '/MACHINE:X86', '/INCREMENTAL:NO'], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise ValueError('expected a Win32 executable')
            subprocess.run([image], cwd=out, check=True, timeout=15)
            # A just-exited Win32 image may briefly remain mapped.
            for attempt in range(21):
                try:
                    image.unlink()
                    break
                except PermissionError:
                    if attempt == 20:
                        raise
                    time.sleep(0.1)


if __name__ == '__main__':
    run()
