"""Win32 NiD3DShaderDeclaration packing arrays and callback ABI."""
import re
from x86_doors import block, edit
from x86_shader_creators import CONSOLE, INIT, STOP

OWNER = CONSOLE + 'niconsolerenderer_decl_variant.cpp'
PACKERS = CONSOLE + 'niconsolerenderer.cpp'
HEADER = '#include "fnv_win32_shader_packing.h"\n'


def shader_packing(text, path):
    if path == INIT:
        return HEADER + edit(text, 'void __cdecl NiD3DShaderDeclaration__SDMInit();',
                             'using ::NiD3DShaderDeclaration__SDMInit;')
    if path == STOP:
        return HEADER + edit(text, 'extern "C" void __cdecl DestroyBucketTable();', '')
    if path not in (PACKERS, OWNER):
        return text
    text = block(text, 'extern void* DAT_0126f550;\nextern const void* DAT_010ee898;',
                 'extern int DAT_0126f0ec;', '')
    text = block(text, 'extern "C" const char DAT_010ee8a0[];',
                 'extern "C" void __cdecl _NiFreeAlias(void*);', '')
    if path == OWNER:
        # Unused local prototype disagrees with the CRT's errno_t return.
        text = edit(text, 'extern "C" char* __cdecl strcat_s(char* dest, size_t size, const char* src);', '')
        text = block(text, 'template <class T, class TAlloc> __forceinline NiTArray<T, TAlloc>::~NiTArray()',
                     'struct FUN_00a62af0_cls : NiBaseObject_niconsolerenderer', '')
        # Retain the variant's unrelated list and spin-lock methods.
        a = text.index('struct FnvSlotTable;')
        if text[a:].count('// @fnv ') != 1 or not text.rstrip().endswith('return true;\n}'):
            raise ValueError('Unexpected declaration unit tail')
        return '#include "fnv_win32_shader_packing.inl"\n' + text[:a]
    text = block(text, 'template <class T, class TAlloc> inline T& NiTArray<T, TAlloc>::GetAt(',
                 'class NiBaseObject {', '')
    text = block(text, 'struct FUN_00e7a610 {', 'struct D3DCapsStandIn;', '')
    source_declarations = text
    text = block(text, 'typedef void (__cdecl *Callback)();', 'struct StreamE788 {', '')
    text = block(text, 'struct E7Context {', 'struct E7Descriptor {', '')
    a = text.index('// @fnv 0x00e7a200')
    b = text.index('\n}', a)
    reader = text[a:b].replace('E7Context info;', 'FnvPacking::Parameters info{};')
    reader = edit(reader, 'E7Bucket* bucket=static_cast<E7Registry*>(DAT_0126f550)->buckets[format];',
                  'auto* bucket=FnvPacking::table->m_pBase[format];')
    reader = edit(reader, 'E7Converter converter=bucket->converters[sourceFormat];',
                  'auto converter=bucket->callbacks.m_pBase[sourceFormat];')
    reader = edit(reader, 'return converter(&info);', 'return converter(info);')
    reader = reader.replace('info.sourceStride', 'info.sourceBytes').replace(
        'info.elementSize', 'info.sourceStride').replace('info.semantic', 'info.destBytes')
    text = text[:a] + reader + text[b:]
    # Scope the EC61C0/EC44D0 CRT names to the verified conversion bodies.
    callbacks = re.findall(r'void __cdecl cb_(e7[0-9a-f]{4})\(\);', source_declarations)
    if len(callbacks) != 30 or callbacks[-1] != 'e7cd40':
        raise ValueError('Unexpected packing callbacks')
    for address in callbacks[:-1]:
        a = text.index('// @fnv 0x00' + address)
        b = text.index('\n}', text.index('{', a))
        body = re.sub(r'\b(?:_?fnv_zlib_memset|FUN_00ec61c0)\(', 'memset(', text[a:b])
        if address == 'e78e30':
            body = edit(body, 'memcpy(', 'memmove(', 2)
        text = text[:a] + body + text[b:]
    return HEADER + text + '\n#include "fnv_win32_default_packing.inl"\n'
