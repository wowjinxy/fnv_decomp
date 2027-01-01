"""Win32 shader factory storage, DX9 lookup and AA0020 error dispatch."""
from x86_doors import block, edit
from x86_pool_locks import FACTORY

BASE = 'src/gamebryo2.2/corelibs/nimain/nishaderfactory.cpp'
REPORT = 'src/bsmenu/shader_o2_variant.cpp'
RELEASE = 'src/staging/blk_00aa0000_o2.cpp'
SHUTDOWN = 'src/staging/blk_00e80000_o2.cpp'
DX = 'src/gamebryo2.2/corelibs/niconsolerenderer/'
PROGRAM = DX + 'nid3dshaderprogram'
CREATOR = PROGRAM + 'creator'
HEADER = '#include "fnv_win32_shader_factory.h"\n'
SLOT = '#include "fnv_win32_shader_slot.h"\n'
MATERIAL = BASE.replace('nishaderfactory.cpp', 'nisingleshadermaterial.cpp')
LIBRARY = MATERIAL.replace('material.cpp', 'materiallibrary.cpp')


def shader_factory(text, path):
    if path == 'include/NiShaderFactory.h':
        text = edit(text, 'class ShaderForUnload;', 'class NiShader;\nclass NiShaderLibrary;')
        return block(text, '    virtual ~NiShaderFactory();', '    static NiShaderFactory*',
                     '#include "fnv_win32_shader_factory_slots.inl"\n\n')
    if path == MATERIAL:
        text = edit(text, 'reinterpret_cast<NiShader*>(factory->Create(apcString, -1, 0))',
                    'factory->RetrieveShader(apcString, ~0u, false)')
        text = edit(text, 'reinterpret_cast<NiShader*>(pManager->Create(h, uiMaterialExtraData, 1))',
                    'pManager->RetrieveShader(h, uiMaterialExtraData, true)')
        return block(text, '                // The shared factory', '                    return m_spCachedShader;',
                     '                if (pManager->IsDefaultImplementation(pCached))\n')
    if path == LIBRARY:
        # This unit's descriptor view reads the borrowed library's slot 5.
        for owner, first, following in (('pkFactory', 3, 3), ('factory', 1, 2)):
            for slot, method, count in ((14, 'GetFirstLibrary', first), (15, 'GetNextLibrary', following)):
                text = edit(text, f'{owner}->v{slot}()',
                            f'reinterpret_cast<RefCountedNamedObject*>({owner}->{method}())', count)
        return text
    if path == BASE:
        text = edit(text, 'ms_pShaderFactory->v8();', 'ms_pShaderFactory->RemoveAllShaders();')
        text = edit(text, 'ms_pShaderFactory->v13();', 'ms_pShaderFactory->RemoveAllLibraries();')
        return block(text, 'struct ShaderFactorySlot : NiShaderFactory', '// Constructor 0x00aa00d0',
                     SLOT + 'NiShaderFactory* NiShaderFactory::ms_pShaderFactory = nullptr;\n\n')
    if path == REPORT:
        text = block(text, 'extern void* DAT_011f6044;', '// @fnv 0x00aa0020', SLOT + '\n')
        text = block(text, '    va_start(args, fmt);', '\n}', '''    if (!ShaderFactorySlot::Get())
        return 0;
    va_start(args, fmt);
    vsprintf_s(buf, sizeof(buf), fmt, args);
    va_end(args);
    auto callback = ShaderFactorySlot::Get()->m_pfnErrorCallback;
    return callback ? callback(buf, a1, a2 != 0) : 0;''')
    elif path == RELEASE:
        text = edit(text, 'extern void* DAT_011f6044;\n', SLOT)
        return block(text, '    if (DAT_011f6044)', '\n}',
                     '    if (auto* factory = ShaderFactorySlot::Get())\n        factory->RemoveAllShaders();')
    elif path == DX + 'nid3dshaderinterface.cpp':
        # E81940 and E819F0 call the same E91F10 as the shader client.
        text = edit(text, 'NiD3DShaderFactory::GetShaderFactory()',
                    'static_cast<NiD3DShaderFactory*>(NiD3DShaderFactory_GetD3DShaderFactory())', 2)
    elif path == FACTORY:
        text = edit(text, 'extern void* DAT_0126fa0c;\nextern void* DAT_011f6044;\n',
                    'NiD3DShaderFactory* FnvShaderFactory::d3d = nullptr;\n')
        text = edit(text, 'DAT_0126fa0c = result;', 'FnvShaderFactory::d3d = static_cast<NiD3DShaderFactory*>(result);')
        text = edit(text, 'if (DAT_0126fa0c == 0)', 'if (!FnvShaderFactory::d3d)')
        text = edit(text, 'return DAT_0126fa0c;', 'return FnvShaderFactory::d3d;')
        text = edit(text, 'DAT_011f6044 = result;', 'ms_pShaderFactory = result;')
        text = edit(text, 'if (DAT_011f6044 == 0)', 'if (!ms_pShaderFactory)')
        text = edit(text, 'extern "C" void __cdecl NiShaderFactory_ReportError(int, int, const char*, ...);\n', '')
    elif path == SHUTDOWN:
        text = block(text, 'extern void* DAT_0126fa0c;', '// @fnv 0x00e92080', '')
        text = block(text, '    FUN_00e92080_This* p =', '\n}', '''    if (FnvShaderFactory::d3d) {
        delete FnvShaderFactory::d3d;
        FnvShaderFactory::d3d = nullptr;
    }''')
    elif path == DX + 'nid3dshader.cpp':
        text = edit(text, 'ShaderLibrary* NiD3DShaderFactory_GetD3DShaderFactory();\n', '')
        text = edit(text, 'ShaderLibrary* pkLib = NiD3DShaderFactory_GetD3DShaderFactory();',
                    'auto* pkLib = static_cast<ShaderLibrary*>(NiD3DShaderFactory_GetD3DShaderFactory());')
    elif path == DX + 'console/nid3dshaderprogramcreator_console.cpp':
        text = edit(text, 'int __cdecl NiShaderFactory_ReportError(int, int, const char*, long);\n', '')
    elif path == CREATOR + 'asm.cpp':
        text = edit(text, 'int NiShaderFactory_ReportError(int, int, const char*, long);\n', '', 3)
        text = edit(text, '(long)pcShaderName', 'pcShaderName', 3)
        text = edit(text, 'int __cdecl NiShaderFactory_ReportError(int eError, int bRecoverable, const char* pcFormat, ...);\n', '')
    elif path in (CREATOR + 'hlsl.cpp', PROGRAM + 'factory.cpp'):
        text = edit(text, 'int __cdecl NiShaderFactory_ReportError(int, bool, const char*, ...);\n',
                    '', 3 if path == CREATOR + 'hlsl.cpp' else 1)
    elif path == CREATOR + 'obj.cpp':
        text = edit(text, 'int __cdecl NiShaderFactory_ReportError(int a, int b, const char* c);\n', '')
        text = edit(text, 'typedef int(__cdecl* FUN_00aa0020_4args)(int, int, const char*, const char*);\n', '')
        text = edit(text, '((FUN_00aa0020_4args)NiShaderFactory_ReportError)', 'NiShaderFactory_ReportError', 2)
    else:
        return text
    return HEADER + text
