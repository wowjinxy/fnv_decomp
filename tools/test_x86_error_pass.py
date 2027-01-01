"""Exercise E90850 with the Win32 pass, stage, render-state pools and actual slot maps."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from test_x86_pass_stages import CONSOLE, PASS, STAGES, UNITS, fixture as pass_fixture
from x64_sources import prepare_selected_tree


def fixture(observe=True):
    # Keep the pass fixture's unreachable device methods. Replace its null-only
    # group release check with the real allocator, group release and shutdown.
    base = pass_fixture().split('#include "pass_stages_smoke.inl"')[0]
    start = base.index('void D3DRenderStateGroup::ReleaseRenderStateGroup(')
    base = base[:start] + base[base.index('\n', start):]
    d3d = source(PASS)
    stages = source(STAGES)
    group = source(CONSOLE + 'nid3drenderstategroup.cpp')
    setup = source('src/staging/blk_00e60000_o2.cpp')
    grow = source('src/unmapped/nismartpointer_o2_variant.cpp')
    nitpool = source('src/gamebryo2.2/corelibs/nimain/nitpool.inl')
    shader = source(CONSOLE + 'nid3dshader.cpp')
    # Observe the pass at the point E90850 releases it. The real DestroyPass
    # erases these values, so post-return checks alone cannot prove them.
    destroy = method(d3d, 'void NiD3DPass::DestroyPass()')
    if observe:
        destroy = destroy.replace('{', '{\n    ObserveErrorPass(*this);', 1)
    return '\n'.join([
        base, '#include "BSShaderPassPool.h"',
        'NiD3DPass* DAT_0126f74c = nullptr;',
        method(d3d, 'unsigned int DAT_011bf55c = '),
        method(stages, 'unsigned short DAT_0126f92c[14];'),
        method(stages, 'void BeamTextureState::SetStageValue('),
        method(stages, 'void BeamTextureState::NiD3DTextureStageGroup_SetSamplerState('),
        method(setup, 'RenderStateGroupPool* DAT_0126f718 = '),
        method(setup, 'void __cdecl NiD3DRenderStateGroup_ShutdownPools('),
        method(setup, 'void DeleteRenderStateGroups('),
        method(setup, 'D3DRenderStateGroup::~D3DRenderStateGroup('),
        method(source('src/bsshader/bsshader.cpp'), 'D3DRenderStateGroup::D3DRenderStateGroup('),
        method(source(CONSOLE + 'nid3dpass_noehsc_variant.cpp'), 'D3DRenderStateGroup* CreateRenderStateGroups('),
        nitpool[nitpool.index('template <>'):],
        'template <> ' + method(setup, 'ShaderBlockPool<D3DRenderStateGroup>::Block::~Block()'),
        'template <> ' + method(d3d, 'ShaderBlockPool<RenderStateEntry>::Block::~Block()'),
        method(group, 'template <class Pool>'),
        method(group, 'D3DRenderStateGroup* D3DRenderStateGroup::GetCurrentRenderStateGroup('),
        method(source(CONSOLE + 'nid3dpass.inl'), 'void D3DRenderStateGroup::ReleaseEntries('),
        method(source(CONSOLE + 'nid3dpass.inl'), 'void D3DRenderStateGroup::ReleaseRenderStateGroup('),
        d3d[d3d.index('extern "C" { NiD3DPassPool* DAT_0126f72c'):
            d3d.index('}  // namespace fnv_00e80150') + 1],
        method(source('src/staging/blk_00e80000_o2_ehsc_noehsc_variant.cpp'),
               'NiD3DPass* __cdecl CreatePassArray('),
        grow[grow.index('template <>'):],
        'template <> ' + method(d3d, 'ShaderBlockPool<NiD3DPass>::Block::~Block()'),
        method(stages, 'void __cdecl ClearSpawnedObject()'),
        method(shader, 'void __cdecl NiD3DShader_InitializePools()'),
        method(shader, 'void __cdecl NiD3DShader_ShutdownPools()'),
        method(d3d, 'void NiD3DPass::CreateD3DPass(NiD3DPass*& output)'),
        'static void ObserveErrorPass(const NiD3DPass&);' if observe else '',
        destroy,
        '#include "fnv_win32_error_pass.inl"\n#include "error_pass_smoke.inl"' if observe else '',
    ])


def run(tree=None):
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='error-pass-') as temp:
        work = Path(temp)
        if tree is None:
            tree = work / 'sources'
            prepare_selected_tree(ROOT, tree, UNITS, 'x86')
        allocator = compile_allocator(cl, env, work, tree)
        (work / 'error_pass.cpp').write_text(fixture(), encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            try:
                subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/Gy', '/std:c++17', '/' + mode,
                                '/Zc:sizedDealloc-', '/I' + str(ROOT / 'tools/x64'),
                                '/I' + str(tree / 'include'), '/FI' + str(tree / 'include/fnv_x64.h'),
                                'error_pass.cpp', allocator, '/Fe:' + str(exe), '/link', '/OPT:REF'],
                               cwd=work, env=env, check=True)
                assert is_native_image(exe, 'x86')
                subprocess.run([exe], cwd=work, env=env, timeout=20, check=True)
                print('Win32', mode, 'error pass slots and lifetime passed', flush=True)
            finally:
                if exe.exists():
                    release_image(exe, timeout=60)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--tree', type=Path, help='Reuse a prepared Win32 source tree read-only')
    args = parser.parse_args()
    run(args.tree.resolve() if args.tree else None)
