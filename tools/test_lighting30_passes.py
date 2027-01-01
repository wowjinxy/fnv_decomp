#!/usr/bin/env python3
"""Run Lighting30 pass setup with native x86 stage pools and recording shader handles."""

import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_shader_pool import UNITS as POOL
from test_stage_state import fixture as stage_group
from x64_sources import port_source


def fixture():
    def native(path):
        return port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')

    def body(source, signature):
        marker = '\n' + signature
        if source.count(marker) != 1:
            raise RuntimeError(f'Expected one {signature}')
        start = source.index(marker) + 1
        brace = source.index('{', start)
        first_line = source[brace:source.index('\n', brace)]
        if first_line.rstrip().endswith('}'):
            return source[start:brace] + first_line
        return source[start:source.index('\n}', start) + 2]

    # Exercise the same production pool and state table as the standalone tests.
    blocks = [stage_group()]
    for path, signatures in POOL.items():
        unit = native(path)
        for signature in signatures:
            if signature.startswith('void BeamTextureState::Clear'):
                continue  # Clear methods already supplied; no shader constants in the stage pool.
            blocks.append(body(unit, signature))

    renderer = 'src/gamebryo2.2/corelibs/niconsolerenderer/'
    d3d = native(renderer + 'nid3dpass.cpp')
    shader = native('src/bsshader/bsshader.cpp')
    tables = native('src/bsshader/lighting30shader.cpp')
    preset = native('src/bsshader/lighting30shader_preset.cpp')
    header = (ROOT / 'src/bsshader/lighting30shader.h').read_text(encoding='latin1')
    blocks.extend((
        body(native(renderer + 'niconsolerenderer.cpp'), 'void BSStageState::InitializeSamplers('),
        body(d3d, 'void BeamStage::ApplyPairToState('),
        body(d3d, 'void BeamStage::NiD3DTextureStage_SetFilterMode('),
        body(shader, 'void __cdecl ConfigureBeamStage('),
        body(native('src/staging/blk_00e80000_o2.cpp'), 'int StageSet::NiD3DPass_SetStage('),
        body(shader, 'void __cdecl SetStageMask('),
        body(native('src/staging/blk_00c00000_o2.cpp'), 'int PackBits(char a,'),
        body(header, 'inline void NiD3DPass::IncRefCount()'),
        body(header, 'inline void NiD3DPass::DecRefCount()'),
        'namespace Lighting30 {',
        tables[tables.index('NiPointer<NiD3DPixelShader> pixelShaders['):
               tables.index('NiPointer<NiShaderConstantMapEntry> vertexEntries[')] + '}',
        preset[preset.index('unsigned int DAT_01200868['):preset.index('void ResetPasses()')],
        body(preset, 'void ResetPasses()'),
        '}',
        body(preset, 'static unsigned FloatBits('),
        body(preset, 'void Lighting30Shader::PresetStages()'),
        body(tables, 'NiD3DPass* Lighting30Shader::SelectPass('),
    ))
    return '\n'.join(blocks)


def run():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-lighting30-') as tmp:
        out = Path(tmp)
        # Use the Win32 header overlay for allocator string handles: the
        # matching declarations in the original predate SDK interlocked macros.
        for header in ('NiFixedString.h', 'NiGlobalStringTable.h'):
            path = 'include/' + header
            source = (ROOT / path).read_text(encoding='latin1')
            (out / header).write_text(port_source(source, path, 'x86'), encoding='latin1')
        (out / 'lighting30_passes.inl').write_text(fixture(), encoding='latin1')
        image = out / 'lighting30_passes.exe'
        native = ROOT / 'tools/x64'
        subprocess.run([
            cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/O2', '/W4',
            '/I' + str(out), '/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'src/bsshader'),
            str(native / 'lighting30_passes_smoke.cpp'), str(native / 'fnv_native_allocator.cpp'),
            '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86',
        ], cwd=out, env=env, check=True)
        if not is_native_image(image, 'x86'):
            raise RuntimeError('Expected a Win32 Lighting30 test executable')
        subprocess.run([image], cwd=out, env=env, check=True, timeout=20)


if __name__ == '__main__':
    run()
