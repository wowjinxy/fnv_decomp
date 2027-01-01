"""Exercise Win32 E802B0 with real pass storage and the pooled stage lifetime."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, is_native_image
from test_shader_pool import UNITS
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x64_sources import prepare_selected_tree
from x86_shader_packing import CONSOLE

PASS = CONSOLE + 'nid3dpass.cpp'
STAGES = 'src/staging/blk_00e80000_o2.cpp'


def fixture():
    units = {path: source(path) for path in UNITS}
    d3d = units[PASS]
    pools = [method(units[p], sig) for p, sigs in UNITS.items() for sig in sigs]
    # With the pass as the sole shader client we also instantiate the default
    # pixel shader handle destructor here (normally owned by another unit).
    refs = d3d[d3d.index('template <class T> static void ReleasePassReference'):
               d3d.index('bool BeamStage::ApplyRenderStateChanges(')]
    refs = refs.replace('extern template NiPointer<NiD3DPixelShader>::~NiPointer();', '')
    return '\n'.join([
        PREFIX, *pools, refs,
        d3d[d3d.index('void __cdecl FreePointerArray('):
            d3d.index('extern "C" { NiD3DPassPool* DAT_0126f72c')],
        method(d3d, 'NiD3DPass::NiD3DPass()'),
        method(d3d, 'NiD3DPass::~NiD3DPass()'),
        method(d3d, 'void __cdecl NiD3DPass_SetMaxTextureBlendStages('),
        method(d3d, 'unsigned int DAT_011bf560 = '),
        method(units[STAGES], 'int StageSet::NiD3DPass_SetStage('),
        '#include "fnv_win32_pass_stages.inl"',
        '#include "pass_stages_smoke.inl"',
    ])


def run():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='pass-stages-') as temp:
        work = Path(temp)
        tree = work / 'sources'
        prepare_selected_tree(ROOT, tree, UNITS, 'x86')
        allocator = compile_allocator(cl, env, work, tree)
        (work / 'stages.cpp').write_text(fixture(), encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            try:
                subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/Gy', '/std:c++17', '/' + mode,
                                '/Zc:sizedDealloc-', '/I' + str(tree / 'include'),
                                '/FI' + str(tree / 'include/fnv_x64.h'),
                                'stages.cpp', allocator, '/Fe:' + str(exe), '/link', '/OPT:REF'],
                               cwd=work, env=env, check=True)
                assert is_native_image(exe, 'x86')
                subprocess.run([exe], cwd=work, env=env, timeout=20, check=True)
                print('Win32', mode, 'pass stage ownership passed', flush=True)
            finally:
                if exe.exists():
                    release_image(exe, timeout=60)


PREFIX = r'''
#include <cassert>
#include <cstdlib>
#include <windows.h>
#include <d3d9.h>
#include "NiDX9Renderer.h"
#include "NiTArray.h"
#include "NiD3DPass.h"
#include "BSShaderStagePool.h"
#include "BSRenderStateGroupPool.h"
#include "NiD3DPixelShader.h"
#include "NiD3DVertexShader.h"
#include "NiD3DShaderConstantMap.h"
#include "fnv_native_allocator.h"

namespace BSStageState { unsigned maxBlendStages; }
StagePool* DAT_0126f6cc = nullptr;
StageStatePool* DAT_0126f9a0 = nullptr;
char* DAT_0109b220 = nullptr;
void FnvReleaseShaderConstantHandle(const char*) { std::abort(); }
void D3DRenderStateGroup::ReleaseRenderStateGroup(D3DRenderStateGroup* group) { assert(!group); }
// This test doesn't create a device or invoke the pass rendering slots.
unsigned NiD3DPass::SetupShaderPrograms(NiGeometry*, const NiSkinInstance*, void*,
    NiGeometryBufferData*, const NiPropertyState*, const NiDynamicEffectState*,
    const NiTransform*, const NiBound*, unsigned) { std::abort(); }
unsigned NiD3DPass::SetupRenderingPass(NiGeometry*, const NiSkinInstance*,
    NiGeometryBufferData*, const NiPropertyState*, const NiDynamicEffectState*,
    const NiTransform*, const NiBound*, unsigned) { std::abort(); }
unsigned NiD3DPass::PostProcessRenderingPass(unsigned) { std::abort(); }
'''


if __name__ == '__main__':
    run()
