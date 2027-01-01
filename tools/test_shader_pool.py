#!/usr/bin/env python3
"""Win32 stage-pool regression. Uses the native allocator, no D3D device or retail EXE."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from x64_sources import prepare_selected_tree


# The surrounding renderer files also contain unrelated, not-yet-linked code.
# Compile the actual generated functions and fail if one moves or is missing.
UNITS = {
    'src/bsshader/bsshader.cpp': ('void AssignStageFromPool(',),
    'src/staging/blk_00e60000_o2.cpp': (
        'void __cdecl CreateStagePool(', 'void StagePool::AppendBlock(', 'void DestroyStagePool('),
    'src/staging/blk_00e80000_o2.cpp': (
        'void NiD3DTextureStageGroup_InitializePools(', 'void StageStatePool::Grow(',
        'BeamTextureState* AllocatePoolItem(', 'void BeamTextureState::ClearStageStates(',
        'void BeamTextureState::ClearSamplerStates(', 'void NiD3DTextureStageGroup_ShutdownPools('),
    'src/gamebryo2.2/corelibs/niconsolerenderer/nid3dpass.cpp': (
        'StageReturn::StageReturn(', 'BeamStage::~BeamStage(', 'void ResetAndRegister(BeamTextureState*'),
    'src/unmapped/nitarray.cpp': (
        'void BeamStage::ReleaseConstant(', 'void StageReturn::ReturnToPool(',
        'void BeamStage::ReturnToPool('),
}


def main():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-stage-pool-') as temp:
        out = Path(temp)
        prepare_selected_tree(ROOT, out, UNITS, 'x86')
        bodies = []
        for path, signatures in UNITS.items():
            text = (out / path).read_text(encoding='latin1')
            for signature in signatures:
                start = text.index('\n' + signature) + 1
                stop = text.index('\n}', start) + 2
                bodies.append(text[start:stop])
        (out / 'stage_bodies.inl').write_text('\n'.join(bodies), encoding='latin1')
        native = ROOT / 'tools/x64'
        subprocess.run([cl, '/nologo', '/MT', '/O2', '/EHsc', '/Gy', '/std:c++17',
                        '/I' + str(out), '/I' + str(out / 'include'),
                        str(native / 'shader_pool_smoke.cpp'), str(native / 'fnv_native_allocator.cpp'),
                        '/Fe:pool.exe', '/link', '/MACHINE:x86', '/OPT:REF'],
                       cwd=out, env=env, check=True)
        subprocess.run([str(out / 'pool.exe')], cwd=out, env=env, check=True, timeout=30)


if __name__ == '__main__':
    main()
