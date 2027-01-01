"""Win32 shader base / COM binding and generated dispatch table regression."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x64_sources import prepare_selected_tree
from x86_geometry_groups import DX



def run():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='shader-abi-') as folder:
        work = Path(folder)
        tree = work / 'sources'
        prepare_selected_tree(ROOT, tree, [DX + 'nid3dshaderinterface_decls.h'], 'x86')
        allocator = compile_allocator(cl, env, work, tree)
        body = '\n'.join([
            SETUP,
            method(source(DX + 'nid3dshader.cpp'), 'NiD3DShaderInterface::NiD3DShaderInterface()'),
            method(source(DX + 'nid3dshaderinterface.cpp'), 'bool NiD3DShaderInterface::Initialize()'),
            method(source(DX + 'nid3dshaderinterface.cpp'), 'void NiD3DShaderInterface::SetShaderObject('),
            TEST,
        ])
        (work / 'dispatch.cpp').write_text(body, encoding='ascii')
        images = []
        try:
            for mode in ('Od', 'O2'):
                exe = work / (mode + '.exe')
                images.append(exe)
                subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/Gy', '/bigobj', '/std:c++17',
                                '/permissive', '/Zc:sizedDealloc-', '/' + mode,
                                '/I' + str(tree / DX), '/I' + str(tree / 'include'), '/FI' + str(tree / 'include/fnv_x64.h'),
                                'dispatch.cpp', allocator, '/Fe:' + str(exe)],
                               cwd=work, env=env, check=True)
                subprocess.run([exe], cwd=work, env=env, timeout=15, check=True)
                print('Win32', mode, 'shader dispatch passed', flush=True)
        finally:
            for image in images:
                release_image(image, timeout=60)


SETUP = r'''
#include <cassert>
#include <intrin.h>
#include "nid3dshaderinterface_decls.h"
#include "fnv_native_nirtti.inl"
#include "fnv_native_nirefobject.inl"
#include "fnv_native_string_table.inl"
#include "fnv_win32_shader_rtti.inl"
#include "fnv_win32_shader_base.inl"
#include "fnv_win32_shader_interface.inl"
NiRenderer* NiRenderer::ms_pRenderer;
'''

TEST = r'''
static unsigned refs, releases;
static NiD3DShaderInterface* bound;
static bool teardown;
static unsigned long __stdcall add(void* p)
{
    assert(p == bound->m_pkD3DDevice && !refs);
    return ++refs;
}
static unsigned long __stdcall release(void* p)
{
    assert(p == bound->m_pkD3DDevice && refs == 1);
    if (teardown)
        assert(!bound->m_pkD3DRenderer && !bound->m_pkD3DRenderState);
    ++releases;
    return --refs;
}

__declspec(noinline) void baseQueries(NiShader* shader)
{
    assert(!shader->IsNiNode() && !shader->IsFadeNode() && !shader->IsGeometry());
    assert(!shader->IsBhkLimitedHingeConstraint() && !shader->IsBhkRigidBody());
    assert(shader->SetupGeometry(nullptr) && !shader->StreamCanSkip());
    assert(!shader->HasPasses() && !shader->GetMaxPasses());
    NiFixedString empty;
    unsigned pass = 17, program = 24, sampler = 9;
    assert(!shader->GetNextPass(pass) && pass == 17);
    assert(!shader->SetUsesVertexShader(true));
    assert(!shader->BindGPUProgram(pass, nullptr, program) && program == 24);
    assert(!shader->ResolveSamplerId(pass, sampler, empty, empty, 4) && sampler == 9);
    assert(!shader->GetShaderInstanceDesc());
}

int main()
{
    assert(!NiRefObject::ms_lObjectCount);
    char* handle;
    {
        NiShader shader;
        assert(NiRefObject::ms_lObjectCount == 1 && !shader.m_uiRefCount);
        assert(shader.GetRTTI() == &FnvShaderTypes::shader);
        assert(!shader.GetFilename().m_kHandle && !shader.IsFormInitialized());
        handle = NiGlobalStringTable::AddString("Shader lifetime");
        shader.m_kName.m_kHandle = handle;
        assert(shader.GetFilename().m_kHandle == handle && StringRecord(handle)->refs == 1);
        assert(shader.Initialize() && shader.IsFormInitialized());
        baseQueries(&shader);
    }
    assert(!NiRefObject::ms_lObjectCount && StringRecord(handle)->refs == 0);
    NiGlobalStringTable_FreeUnusedStrings();

    GraphicsRenderer renderer{};
    void* vtable[] = {nullptr, (void*)add, (void*)release};
    ShaderPassRenderer dev{vtable};
    renderer.m_pCurrentRenderState = &dev; // private view +288: device, not state
    renderer.m_pD3DDevice = reinterpret_cast<Direct3DDeviceInterface*>(&renderer);
    static_assert(offsetof(GraphicsRenderer, m_pD3DDevice) == 0x8b8);
    static_assert(offsetof(GraphicsRenderer, m_pCurrentRenderState) == 0x288);
    bound = new NiD3DShaderInterface;
    bound->IncRefCount();
    baseQueries(bound);
    assert(bound->GetRTTI() == &FnvShaderTypes::interfaceType);
    assert(!bound->Initialize() && !bound->IsFormInitialized());
    assert(!bound->IsShaderEnabled() && !bound->IsShaderSupported());
    bound->SetIsBest(true);
    assert(bound->IsShaderEnabled());
    NiRenderer::ms_pRenderer = reinterpret_cast<NiRenderer*>(&renderer);
    assert(bound->Initialize() && bound->IsFormInitialized());
    assert(refs == 1 && !releases && bound->m_pkD3DRenderer == &renderer);
    assert(bound->m_pkD3DRenderState == reinterpret_cast<ShaderPassRenderer*>(&renderer));
    assert(bound->Initialize() && releases == 1 && refs == 1);
    bound->HandleResetDevice();
    bound->HandleLostDevice();
    assert(!bound->SelectVertexDeclaration());
    bound->SetShaderObject(nullptr);
    assert(!refs && releases == 2 && !bound->m_pkD3DDevice && !bound->m_pkD3DRenderState);
    assert(bound->Initialize() && refs == 1);
    teardown = true;
    bound->DecRefCount();
    assert(!refs && releases == 3 && !NiRefObject::ms_lObjectCount);
}
'''


if __name__ == '__main__':
    run()
