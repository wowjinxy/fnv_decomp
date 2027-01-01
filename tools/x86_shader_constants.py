"""Win32 shader constants: typed fixed-string map and owned payloads."""
from x86_doors import block, edit
from x86_shader_factory import BASE, RELEASE, DX

PASS = DX + 'nid3dpass.cpp'
CONSTANTS = DX + 'nid3dshaderconstantmap.cpp'
ARRAY = 'src/unmapped/nitarray.cpp'
HEADER = '#include "fnv_win32_shader_constants.h"\n'


def shader_constants(text, path):
    if path == BASE:
        text = edit(text, 'void __cdecl __Dummy_00b6fef0(void* p, unsigned int size);\n', '')
        text = edit(text, '__Dummy_00b6fef0(pkFactory, 0x24);',
                    'NiMemObject::operator delete(pkFactory, sizeof(NiShaderFactory));')
        text = block(text, 'extern char* _EmptyFS;\n\nstruct ShaderConstantMap', '#include "fnv_win32_shader_slot.h"', '')
        text = edit(text, '    void* Destroy(int flag);',
                    '    ~NiGlobalConstantEntry() override;\n    void ResizeAndCopy(unsigned bytes, const void* data);')
        text = block(text, 'void* __cdecl Object_DispatchCommandFour(', '// @fnv 0x00aa0400',
                     '#include "fnv_win32_shader_constant_entry.inl"\n\n')
        text = block(text, 'bool __cdecl NiShaderFactory_RegisterGlobalShaderConstant(', 'struct SpawnedArgBase', '''bool __cdecl NiShaderFactory_RegisterGlobalShaderConstant(
    const NiFixedString& key, unsigned type, unsigned bytes, const void* data)
{
    auto* factory = ShaderFactorySlot::Get();
    if (!factory)
        return false;
    NiGlobalConstantEntry* entry = nullptr;
    if (factory->m_kGlobalConstantMap.GetAt(key, entry) && entry) {
        if (entry->m_eType != type)
            return false;
        entry->IncRefCount();
        return true;
    }
    void* storage = NiMemObject::operator new(sizeof(NiGlobalConstantEntry));
    if (!storage)
        return false;
    entry = new (storage) NiGlobalConstantEntry(key.m_kHandle, type, bytes, data);
    entry->IncRefCount();
    NiFixedString copy(key);
    ShaderFactorySlot::Get()->m_kGlobalConstantMap.SetAt(copy, entry);
    return true;
}

''')
        text = block(text, 'void NiFree(void* p) throw();', '// @fnv 0x00aa05a0', '')
        text = edit(text, 'GlobalConstantMapOperations& kMap = static_cast<GlobalConstantMapOperations&>(m_kGlobalConstantMap);',
                    'auto& kMap = m_kGlobalConstantMap;')
        text = edit(text, 'FixedStr kName;', 'NiFixedString kName;')
        text = edit(text, 'NiShaderFactory_ReleaseGlobalShaderConstant(&kName.m_kHandle);',
                    'NiShaderFactory_ReleaseGlobalShaderConstant(kName);')
        text = block(text, 'extern int DAT_010a2148;', '// Returns 0 regardless of its three arguments.', '')
        text = block(text, 'extern char* _EmptyFS;', '// Finds the global constant entry', '')
        text = block(text, 'bool NiShaderFactory_ReleaseGlobalShaderConstant(const NiFixedString* kKey)', '\n}', '''bool __cdecl NiShaderFactory_ReleaseGlobalShaderConstant(const NiFixedString& key)
{
    auto* factory = ShaderFactorySlot::Get();
    NiGlobalConstantEntry* entry = nullptr;
    if (!factory || !factory->m_kGlobalConstantMap.GetAt(key, entry) || !entry)
        return false;
    NiFixedString copy(key);
    if (entry->m_uiRefCount == 1)
        ShaderFactorySlot::Get()->m_kGlobalConstantMap.RemoveAt(copy);
    entry->DecRefCount();
    return true;''')
    elif path == RELEASE:
        # The actual entry and its payload are now owned by the factory unit.
        text = block(text, 'void* __cdecl _memmove(void*, const void*, unsigned int);',
                     'void __cdecl FUN_00aa1d10();', '')
        text = block(text, 'extern "C" char* DAT_0109b220;', 'extern "C" void __cdecl BSTextureSet_RegisterStreamables();', '')
        text = block(text, 'static inline void DecRefStringAA0(', 'struct ProcessingState', '')
        # AA0390's map is the same instantiation as the factory's member.
        return block(text, 'void* __cdecl NiMallocAA3(', 'extern "C" size_t __cdecl strlen(',
                     '#include "fnv_win32_shader_factory_base.inl"\n\n')
    elif path == PASS:
        text = block(text, 'extern int DAT_0109b220;', 'void __cdecl ResetAndRegister(', '')
        text = block(text, '            if (h->name != DAT_0109b220)', '\n        }',
                     '            FnvReleaseShaderConstantHandle(reinterpret_cast<const char*>(h->name));')
    elif path == CONSTANTS:
        text = edit(text, 'void __cdecl NiShaderFactory_ReleaseGlobalShaderConstant(char**);\n', '')
        text = block(text, '            if (e->m_kKey.m_kHandle != NiGlobalStringTable::ms_pcEmptyString)',
                     '\n        }', '            FnvReleaseShaderConstantHandle(e->m_kKey.m_kHandle);')
        text = edit(text, 'bool __cdecl NiShaderFactory_RegisterGlobalShaderConstant(const NiFixedString&, unsigned int, unsigned int, const void*) throw();\n', '')
    elif path == ARRAY:
        text = edit(text, 'void __cdecl NiShaderFactory_ReleaseGlobalShaderConstant(char** kKey);\n', '')
        text = edit(text, 'void __cdecl NiShaderFactory_ReleaseGlobalShaderConstant(void** kKey);\n', '')
        text = edit(text, 'NiShaderFactory_ReleaseGlobalShaderConstant(&k.m_kHandle);',
                    'NiShaderFactory_ReleaseGlobalShaderConstant(k);')
        text = edit(text, 'NiShaderFactory_ReleaseGlobalShaderConstant(&p->m_kKey.m_kHandle);',
                    'NiShaderFactory_ReleaseGlobalShaderConstant(p->m_kKey);')
        text = block(text, '    void* ref = m_pConstant->m_08;', '    m_pConstant = nullptr;',
                     '    FnvReleaseShaderConstantHandle(static_cast<const char*>(m_pConstant->m_08));\n')
    else:
        return text
    return HEADER + text
