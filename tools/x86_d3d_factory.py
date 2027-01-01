"""Win32 D3D factory table 010F0CC4, borrowed renderer list and shader RTTI."""
from x86_doors import block, edit
from x86_shader_factory import DX, FACTORY

MAIN = 'src/gamebryo2.2/corelibs/nimain/'
TYPES = '#include "fnv_win32_d3d_shader_types.h"\n'
REGISTERED = '#include "fnv_win32_registered_shaders.h"\n'
SYSTEM = '#include "fnv_win32_shader_system.h"\n'


def d3d_factory(text, path):
    if path == 'include/NiD3DShaderFactory.h':
        first = '    unsigned GetMinorPixelShaderVersion(unsigned) override;'
        text = edit(text, first, '#include "fnv_win32_d3d_factory_slots.inl"\n' + first)
        text = block(text, '    virtual void vfn_70(GraphicsRenderer*);', '    static NiD3DShaderFactory*',
                     '''    virtual void SetRenderer(GraphicsRenderer*);
    virtual void PurgeAllShaderRendererData();
    virtual void RestoreAllShaderRendererData();

''')
        return block(text, '    void FUN_00aa0390();', ' // src: XBOX_RETAIL_PDB +0x24',
                     '\n    GraphicsRenderer* m_pkRenderer;')
    if path == FACTORY:
        return factory_body(text)
    if path == DX + 'niconsolerenderer.cpp':
        text = edit(text, 'void __cdecl InitializeShaderSystem(InitRenderer*);\n', '')
        text = edit(text, ' InitializeShaderSystem(this);', ''' static_assert(offsetof(InitRenderer, device) == 0x288);
 static_assert(offsetof(InitRenderer, vertices) == 0x8b8);
 NiD3DShaderInterface::InitializeShaderSystem(reinterpret_cast<GraphicsRenderer*>(this));''')
        text = block(text, 'struct FUN_00e752b0_shell {', 'struct VBase765 {', '')
        return block(text, 'struct ShaderList : ConsolePointerListBase<', 'class E757E0Renderer {',
                     '#include "fnv_win32_registered_shaders.inl"\n\n')
    if path == MAIN + 'nipersistentsrctexturerendererdata.cpp':
        text = edit(text, '    void NiDX9Renderer_PurgeAllD3DShaders() throw();\n', '')
        text = edit(text, '    NiDX9Renderer_PurgeAllD3DShaders();',
                    '    FnvRendererShaders::Purge(reinterpret_cast<::GraphicsRenderer*>(this));')
        text = edit(text, 'extern "C" int __cdecl NiD3DShaderInterface_ShutdownShaderSystem() throw();\n', '')
        return SYSTEM + REGISTERED + text
    if path in ('include/NiD3DShaderInterface.h', 'include/NiD3DShader.h'):
        cls = path.split('/')[-1][:-2]
        dtor = f'    virtual ~{cls}();'
        return edit(text, dtor, dtor + '\n    const NiRTTI* GetRTTI() const override;')
    if path == MAIN + 'nigeometry.cpp':
        text = edit(text, 'extern NiRTTI DAT_011f5d08;', TYPES)
        return edit(text, '&DAT_011f5d08', '&FnvShaderTypes::shader')
    if path == DX + 'nid3dshaderinterface.cpp':
        text = shader_system(text)
        text = edit(text, '->vfn_70(', '->SetRenderer(', 2)
        return block(text, 'extern const char* const g_0126f75c_arg1;',
                     'void NiShaderFactory_ReleaseAllShaders();', '')
    if path == DX + 'nid3dshader.cpp':
        return block(text, 'extern const char* const g_0126f754_arg1;',
                     'extern "C" void __cdecl BindShaderConstants(',
                     '#include "fnv_win32_shader_rtti.inl"\n\n')
    return text


def shader_system(text):
    # Keep the old state-vtable path confined to the original InitRenderer.
    # The native state is not a PC NiDX9RenderState and has no slot 64.
    text = block(text, '    Direct3DDeviceInterface* device = pkD3DRenderer->m_pD3DDevice;',
                 '    NiD3DTextureStage_SetD3DRenderer(renderer);', '''    auto* state = pkD3DRenderer->m_pD3DDevice; // +8B8, not +288
    FnvShaderSystem::BindDevices(reinterpret_cast<NiDX9Renderer*>(pkD3DRenderer));
    state->vfn_100();
    FnvShaderSystem::AttachLibraries(pkD3DRenderer);
    return 0;
}

void FnvShaderSystem::BindDevices(NiDX9Renderer* renderer)
{
    auto* pkD3DRenderer = reinterpret_cast<GraphicsRenderer*>(renderer);
    NiD3DPass_SetD3DRenderer(pkD3DRenderer);
''')
    text = edit(text, '    device->vfn_100();', '''}

void FnvShaderSystem::AttachLibraries(GraphicsRenderer* pkD3DRenderer)
{''')
    text = edit(text, '    return 0;\n}\n\nextern int vftable_NiRefObject;', '}\n\nextern int vftable_NiRefObject;')
    text = edit(text, '    NiD3DPass_SetD3DRenderer(0);', '''    FnvShaderSystem::DetachPass();
    DestroyProgram();
    FnvShaderSystem::DetachDevices();
    return 0;
}

void FnvShaderSystem::DetachPass()
{
    NiD3DPass_SetD3DRenderer(0);''')
    text = edit(text, '    DestroyProgram();\n    NiD3DShaderProgramFactory_SetD3DRenderer(0);',
                '''}

void FnvShaderSystem::DetachDevices()
{
    NiD3DShaderProgramFactory_SetD3DRenderer(0);''')
    return SYSTEM + edit(text, '    NiD3DPass::SetActiveRenderer(0);\n    return 0;',
                         '    NiD3DPass::SetActiveRenderer(0);')


def factory_body(text):
    text = edit(text, 'extern unsigned char kVtbl_NiD3DShaderFactory;\n', '')
    text = block(text, '        NiD3DShaderFactory* factory = static_cast<NiD3DShaderFactory*>(',
                 '        ms_pShaderFactory = result;', '''        auto* result = new NiD3DShaderFactory;
        FnvShaderFactory::d3d = result;
''')
    text = block(text, 'NiShaderFactory* NiD3DShaderFactory::Create()',
                 '    FnvSync::InitializeCriticalSection(m_kShaderMapLock);',
                 'NiD3DShaderFactory::NiD3DShaderFactory() : m_pkRenderer(nullptr)\n{\n')
    text = block(text, '    m_pkLibraryMap = CreateFactoryMap<ShaderLibraryStringMap>(37, false);',
                 '\n}', '    m_pkLibraryMap = CreateFactoryMap<ShaderLibraryStringMap>(37, false);')
    # Keep the two map iteration policies, library string ownership, and
    # separate material cache. The local factory replicas have no other users.
    text = block(text, 'struct NiConsoleRendererStub', '// @fnv 0x00e91f10', '')
    text = block(text, 'extern char $SG6379[];', '// @fnv 0x00e92590', '')
    text = block(text, 'extern char const* const g_0126f754_arg1;', '// @fnv 0x00b57f20', '')
    text = block(text, 'extern "C" void(__stdcall* fnv_EnterCriticalSection)', '// @fnv 0x00e92910', '')
    text = block(text, 'struct ShaderLibrary_92c40', 'template <>\nNiTStringTemplateMap<NiTPointerMap<const char*, NiPointer<NiShaderLibrary> >,', '')
    text = block(text, 'extern "C" void _ReadWriteBarrier();', 'struct ShaderRGB', '')
    head, marker, tail = text.partition('extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);')
    if not marker or not tail.rstrip().endswith('LeaveCriticalSection(&m_lock);\n    return result;\n}'):
        raise ValueError('Review D3D shader factory tail')
    return head + '#include "fnv_win32_d3d_factory.inl"\n'
