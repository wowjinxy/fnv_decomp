"""Win32 shader program factory, 0126FA10. Keep the x64 overlay independent."""
from x86_doors import block, edit
from x86_shader_factory import DX, SHUTDOWN, FACTORY

PROGRAM = DX + 'nid3dshaderprogram'
CACHE = '#include "fnv_win32_program_cache.h"\n'


def program_factory(text, path):
    if path == 'src/gamebryo2.2/corelibs/nimain/nistream.cpp':
        # A63480 calls the folded GetAt with an object key and an unsigned
        # link ID at +274h, not a string and shader. The native stream
        # already owns this method in fnv_native_nistream_load.cpp.
        return block(text, 'struct ShaderBufferRecord;\nstruct FUN_00a63480_holder',
                     'typedef void(__cdecl* NamedFunction)();', 'namespace fnv_00a634b0 {\n')
    if path == 'include/NiD3DShaderFactory.h':
        return edit(text, '    virtual void vfn_70(GraphicsRenderer*);', '''    unsigned GetMinorPixelShaderVersion(unsigned) override;
    unsigned GetMajorPixelShaderVersion(unsigned) override;
    unsigned CreatePixelShaderVersion(unsigned, unsigned) override;
    unsigned GetMinorVertexShaderVersion(unsigned) override;
    unsigned GetMajorVertexShaderVersion(unsigned) override;
    unsigned CreateVertexShaderVersion(unsigned, unsigned) override;
    const char* GetRendererString() override;
    const char* GetFirstProgramDirectory(void*&) override;
    const char* GetNextProgramDirectory(void*&) override;
    void AddProgramDirectory(const char*) override;
    void RemoveProgramDirectory(const char*) override;
    void RemoveAllProgramDirectories() override;
    virtual void vfn_70(GraphicsRenderer*);''')
    if path == FACTORY:
        text = block(text, 'struct FUN_00e91f40_shell :', 'struct NiConsoleRendererStub',
                     '#include "fnv_win32_program_directories.inl"\n\n')
        text = block(text, '// @fnv 0x00e91eb0', '// @fnv 0x00e91f10', '')
        return block(text, 'namespace fnv_00e91f20 {', 'extern char $SG6379[];', '')
    if path == 'include/NiD3DShaderProgram.h':
        # 010EF73C, 010EF7D4 and 010EF87C all have A38DE0 before CC0760.
        text = edit(text, '    char* GetVariableName(unsigned int);\n', '')
        return edit(text, '    virtual char* GetName();',
                    '    virtual char* GetVariableName(unsigned int);\n    virtual char* GetName();')
    if path == 'include/NiD3DShaderProgramFactory.h':
        text = edit(text, 'struct ShaderBufferRecord;', CACHE)
        return block(text, '    NiTStringPointerMap<ShaderBufferRecord*>* m_pkVertexShaderMap;',
                     '    static bool __cdecl RegisterCreator(', '''    NiTStringPointerMap<NiD3DVertexShader*>* m_pkVertexShaderMap;
    NiTStringPointerMap<NiD3DPixelShader*>* m_pkPixelShaderMap;

    NiD3DShaderProgramFactory();
    ~NiD3DShaderProgramFactory() override;
    const char* GetFirstName(void*&);
    const char* GetNextName(void*&);
    void AddProgramDirectory(const char*);
    void RemoveProgramDirectory(const char*);
    void RemoveAllProgramDirectories();

''')
    for kind in ('Vertex', 'Pixel'):
        if path == DX + 'nid3d' + kind.lower() + 'shader.cpp':
            return text + f'\nusing FnvPooledValueType = NiD3D{kind}Shader;\n#include "fnv_win32_program_cache.inl"\n'
    if path == DX + 'nid3dshaderinterface_decls.h':
        return block(text, 'class Program : public NiMemObject', '#endif',
                     '#include "NiD3DShaderProgramFactory.h"\n')
    if path == DX + 'nid3dshaderinterface.cpp':
        text = block(text, '        Program* p = (Program*)NiMemObject::operator new(28);',
                     '        if (!NiD3DShaderProgramFactory_ms_pkFactory)',
                     '        FnvProgramCache::instance = new NiD3DShaderProgramFactory;\n')
        return edit(text, 'NiD3DShaderProgramFactory_ms_pkFactory', 'FnvProgramCache::instance', 2)
    if path == PROGRAM + '.cpp':
        text = block(text, 'struct Direct3DDeviceInterface\n', 'void __cdecl _NiFreeAlias(', CACHE + '\n')
        text = edit(text, '__declspec(noinline) void RemoveDeviceFromMap(Direct3DDeviceInterface*);\n', '')
        return edit(text, 'RemoveDeviceFromMap((Direct3DDeviceInterface*)this);',
                    'FnvProgramCache::Release(reinterpret_cast<NiD3DVertexShader*>(this));')
    if path == DX + 'niconsolerenderer_noehsc_variant.cpp':
        # E7D5B0 uses the same E6E8A0 pool as the head and middle paths.
        return block(text, '    PoolAllocatorBase<unsigned int>::ms_kPoolState.Lock(0);',
                     '    --m_kItemCount.m_uiCount;', '    m_kItemCount.Deallocate(node);\n')
    if path == SHUTDOWN:
        # 0126FA10 and both cache policies now have their own typed providers.
        text = block(text, 'template class NiTStringTemplateMap<NiTPointerMap<const char*, NiD3DVertexShader*>',
                     '#include <new>', '')
        return block(text, 'struct Program {', 'struct FUN_00e94070_Class {', '')
    if path.startswith(SHUTDOWN[:-4] + '_') and path.endswith('_variant.cpp'):
        return block(text, 'extern Program* NiD3DShaderProgramFactory_ms_pkFactory;',
                     'void __cdecl NiD3DShaderProgramFactory_ReleasePixelShader(Program* pkShader);', '').replace(
            'void __cdecl NiD3DShaderProgramFactory_ReleasePixelShader(Program* pkShader);\n', '')
    if path == PROGRAM + 'factory_od_variant.cpp':
        return block(text, 'struct Program;', 'void NiD3DShaderProgramFactory__SDMInit();', '')
    if path == PROGRAM + 'factory.cpp':
        return factory_body(text)
    return text


def factory_body(text):
    text = block(text, 'struct DirectoryEntry\n', '// @fnv 0x00e93e70',
                 '#include "fnv_win32_program_factory.inl"\n\n')
    text = block(text, 'struct Program;', 'void NiD3DShaderProgramFactory__SDMInit()', '')
    text = block(text, 'extern "C" void __cdecl __Dummy_00b6fef0(', 'namespace fnv_00e92ee0 {', '')
    text = block(text, '// @fnv 0x00e93020', 'namespace fnv_00e92f30 {', '')
    text = block(text, 'struct ShaderArg\n', '#include "fnv_win32_shader_devices.h"', '')
    text = block(text, '#include "fnv_win32_shader_devices.h"', '// @fnv 0x00e93260',
                 '#include "fnv_win32_shader_devices.h"\n\n')
    text = block(text, 'extern "C" void* __cdecl MemSet_00e93ad0(', 'namespace fnv_00e93850 {', '')
    text = block(text, '    ShaderBufferRecord* pkEntry =', '    if (pkEntry)',
                 '    auto* pkEntry = PixelCache::Find(FnvProgramCache::instance->m_pkPixelShaderMap, pcShaderName);\n')
    text = edit(text, 'reinterpret_cast<FUN_00e93820_shell*>(NiD3DShaderProgramFactory_ms_pkFactory)->RegisterShader(pkShader);',
                'PixelCache::Insert(FnvProgramCache::instance->m_pkPixelShaderMap, pkShader);')
    text = block(text, '    ShaderArg* pkShader = (ShaderArg*)((ShaderFactoryCacheView*)', '    if (pkShader)',
                 '''    auto* pkShader = reinterpret_cast<ShaderArg*>(
        VertexCache::Find(FnvProgramCache::instance->m_pkVertexShaderMap, pcShaderName));
''')
    text = edit(text, '((FUN_00e937f0_shell*)NiD3DShaderProgramFactory_ms_pkFactory)->AddShader(pkNewShader);',
                '''VertexCache::Insert(FnvProgramCache::instance->m_pkVertexShaderMap,
                        reinterpret_cast<NiD3DVertexShader*>(pkNewShader));''')
    text = block(text, 'typedef NiTListItem<const char* > ShPF_Node;', '// @fnv 0x00e930a0', '')
    text = edit(text, 'NiD3DShaderProgramFactory_ms_pkFactory', 'FnvProgramCache::instance', 4)
    text = edit(text, 'ShPF_Node* kIter;', 'void* kIter;')
    text = edit(text, 'ShPF_Get()', 'NiD3DShaderProgramFactory_GetInstance()', 3)
    text = edit(text, '->GetFirstDir(kIter)', '->GetFirstName(kIter)')
    return edit(text, '->GetNextDir(kIter)', '->GetNextName(kIter)')
