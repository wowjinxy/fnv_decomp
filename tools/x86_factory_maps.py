"""Win32 DX9 factory: build both pooled string maps with their real policies."""
from x86_doors import block, edit
from x86_pool_locks import FACTORY


def factory_maps(text, path):
    if path != FACTORY:
        return text
    text = block(text, 'extern void* DAT_010f0bc0;\nextern void* DAT_010f0c20;',
                 'static_assert(offsetof(NiD3DShaderFactory, m_kShaderMapLock)', '''static_assert(offsetof(NiD3DShaderFactory, m_pkShaderMap) == 0x28);
static_assert(offsetof(NiD3DShaderFactory, m_kLibraryIter) == 0x2c);
static_assert(offsetof(NiD3DShaderFactory, m_pkLibraryMap) == 0x30);
''')
    text = block(text, 'extern "C" void* __cdecl fnv_zlib_memset(',
                 'template <>\ninline NiPointer<NiShaderLibrary>::~NiPointer()', '')
    # Publish the two original library policies ahead of instantiation.
    marker = 'const char kFailedShaderFactoryMessage[]'
    text = edit(text, marker, '''#include "fnv_win32_factory_maps.inl"

''' + marker)
    text = block(text, '    ShaderStringMap* shaderMap;\n    ShaderStringMap* shaderStorage =',
                 '\n}', '''    m_pkShaderMap = CreateFactoryMap<ShaderStringMap>(59, true);
    m_pkLibraryMap = CreateFactoryMap<ShaderLibraryStringMap>(37, false);
    return this;''')
    # The compiler now emits all base/pool/string deleting destructors. These
    # recovered vtable shells had no direct callers outside this group.
    text = block(text, 'namespace fnv_00e92520 {\nvoid __fastcall DestroyMap(',
                 'extern char const* const g_0126f754_arg1;', '')
    text = block(text, 'template <>\n__forceinline NiTMapBase<NiTPointerAllocator<unsigned int>, const char*, NiPointer<NiShaderLibrary> >::~NiTMapBase()',
                 'template <>\nNiTStringTemplateMap<NiTPointerMap<const char*, NiPointer<NiShaderLibrary> >,', '')
    text = block(text, '    if (m_pkShaderMap)\n        delete static_cast<ShaderMapBase*>',
                 '    m_pkShaderMap = 0;', '''    DestroyFactoryMap<ShaderStringMap>(m_pkShaderMap);
    DestroyFactoryMap<ShaderLibraryStringMap>(m_pkLibraryMap);

''')
    text = block(text, 'struct RetainedShaderLibraryArgument\n', 'struct ShaderFactory_e92a40', '')
    text = block(text, '        typedef void (__thiscall* SetLibraryAt)', '\n    }',
                 '''        static_cast<ShaderLibraryMapBase*>(m_pkLibraryMap)->SetAt(
            static_cast<const char*>(pkLibrary->FUN_00d47a30()),
            ShaderLibraryValue(reinterpret_cast<NiShaderLibrary*>(pkLibrary)));''')
    return text
