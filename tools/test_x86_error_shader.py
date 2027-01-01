"""Exercise the Win32 error shader across the pass pool and DX9 vertex declaration."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from test_x86_error_pass import fixture as pass_fixture, UNITS, CONSOLE, PASS
from test_x86_shader_declaration import declaration_fixture, DECL, DATA
from x64_sources import prepare_selected_tree
from x86_curve_owners import definition


def pass_unit():
    setup = source('src/staging/blk_00e60000_o2.cpp')
    group = source(CONSOLE + 'nid3drenderstategroup.cpp')
    return '\n'.join([
        pass_fixture(observe=False),
        method(source('src/bsshader/bsshader.cpp'), 'D3DRenderStateGroup::NiD3DRenderStateEntry::NiD3DRenderStateEntry()'),
        'template <> ' + method(source(PASS), 'ShaderBlockPool<RenderStateEntry>::Block::Block('),
        method(setup, 'void RenderStateEntryPool::Grow('),
        method(setup, 'static RenderStateEntry* UnlinkRenderStateEntry('),
        method(setup, 'RenderStateEntry* D3DRenderStateGroup::RemoveRSEntryFromSavedList('),
        method(setup, 'RenderStateEntry* D3DRenderStateGroup::RemoveRSEntryFromNoSaveList('),
        method(source(PASS), 'RenderStateEntry* D3DRenderStateGroup::FindRenderStateEntry('),
        method(group, 'void D3DRenderStateGroup::SetRenderState('),
        '#define FNV_TEST_ERROR_SHADER\n#include "error_pass_smoke.inl"',
    ])


def shader_unit():
    shader = source(CONSOLE + 'nid3dshader.cpp')
    interface = source(CONSOLE + 'nid3dshaderinterface.cpp')
    native = ROOT / 'tools/x64'
    device = (native / 'declaration_smoke.inl').read_text()
    return '\n'.join([
        declaration_fixture(), device[:device.index('static void checkInputs(')],
        '#include "src/gamebryo2.2/corelibs/niconsolerenderer/nid3dshaderinterface_decls.h"',
        '#include "fnv_native_string_table.inl"',
        '#include "fnv_native_pointer_pool.inl"',
        '#include "fnv_win32_shader_rtti.inl"',
        '#include "fnv_win32_shader_base.inl"',
        '#include "fnv_win32_shader_interface.inl"',
        '#include "fnv_win32_registered_shaders.inl"',
        '#include "fnv_win32_shader_factory.h"',
        'extern NiD3DPass* DAT_0126f74c;',
        '#include "fnv_win32_shader_cleanup.inl"',
        method(source('src/unmapped/nitlargearray.cpp'), 'inline NiFixedString& NiFixedString::operator='),
        method(shader, 'NiD3DShaderInterface::NiD3DShaderInterface()'),
        method(interface, 'bool NiD3DShaderInterface::Initialize()'),
        method(interface, 'void NiD3DShaderInterface::SetShaderObject('),
        method(shader, 'void __fastcall UseShaderDeclaration('),
        '#include "NiD3DShaderConstantMap.h"',
        method(source('src/bsshader/beamshader.cpp'), 'inline void NiD3DShaderConstantMap::IncRefCount()'),
        method(shader, 'inline void NiD3DShaderConstantMap::DecRefCount()'),
        method(shader, 'NiD3DShader::~NiD3DShader()'),
        method(shader, 'unsigned int NiD3DShader::IsRendererActive()'),
        definition((native / 'fnv_native_scene_stream.cpp').read_text(), 'NiTransform::NiTransform()'),
        'NiBound::NiBound() = default;',
        '#include "fnv_dx9_render_state.h"',
        'namespace FnvStartup { static NiDX9Renderer* shaderServiceRenderer; }',
        'NiPoint3 DAT_011f474c;',
        method(source(CONSOLE + 'nid3dshaderconstantmap.cpp'), 'void BuildTransformMatrix('),
        '#include "fnv_win32_world.inl"',
        shader[shader.index('struct RenderState\n'):shader.index('namespace fnv_00e811d0 {')],
        # A new bone palette is only needed on pass zero for skinned
        # geometry. These tests check unskinned and existing palettes.
        'void RenderState::NiDX9Renderer_CalculateBoneMatrices(void*, void*, int, int, int) { std::abort(); }',
        '#include "error_shader_smoke.inl"',
    ])


def run(tree=None):
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='error-shader-') as temp:
        work = Path(temp)
        if tree is None:
            tree = work / 'sources'
            prepare_selected_tree(ROOT, tree, [*UNITS, DECL, DATA, CONSOLE + 'nid3dshaderinterface_decls.h'], 'x86')
        allocator = compile_allocator(cl, env, work, tree)
        (work / 'shader.cpp').write_text(shader_unit(), encoding='latin1')
        (work / 'pass.cpp').write_text(pass_unit(), encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            try:
                subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/Gy', '/bigobj', '/std:c++17',
                                '/Zc:sizedDealloc-', '/' + mode, '/I' + str(tree / 'include'),
                                '/I' + str(tree), '/FI' + str(tree / 'include/fnv_x64.h'),
                                'shader.cpp', 'pass.cpp', tree / DECL, allocator, '/Fe:' + str(exe),
                                '/link', '/OPT:REF'], cwd=work, env=env, check=True)
                assert is_native_image(exe, 'x86')
                subprocess.run([exe], cwd=work, env=env, timeout=20, check=True)
                print('Win32', mode, 'error shader lifecycle passed', flush=True)
            finally:
                if exe.exists():
                    release_image(exe, timeout=60)


if __name__ == '__main__':
    run()
