"""Win32 integer and text stream operations; the PC writer has no size prefix."""

STRINGS = 'src/havok/common/base/container/string/hkstring.cpp'
STREAM = 'src/havok/common/base/container/string/hkstringptr.cpp'
MESH = 'src/havok/common/internal/geometryprocessing/mesh/hkgpmesh.cpp'
PRINTF = 'src/havok/common/base/system/io/ostream/hkostream_gs_ehsc_nogs_noehsc_variant.cpp'
FORMAT = 'src/staging/blk_00d80000_o2.cpp'


def port_hk_text(source, path):
    if path not in (STRINGS, STREAM, MESH, PRINTF, FORMAT):
        return source

    def change(old, new):
        nonlocal source
        if source.count(old) != 1:
            raise ValueError(f'Review Havok text in {path}: {old}')
        source = source.replace(old, new)

    if path == PRINTF:
        start = source.index('extern "C" void __cdecl hkString_vsnprintf(')
        end = source.index('// @fnv 0x00cc0410', start)
        source = (source[:start] + '#include "fnv_win32_hk_format.h"\n'
                  '#include "fnv_win32_hk_text.h"\n\n' + source[end:])
        change('writeString((hkWriter0080*)self->m_writer, buf);',
               'FnvHkText::writeString(self->m_writer, buf);')
        return source
    if path == FORMAT:
        change('int __cdecl hkString_vsnprintf(char* buf, int size, const char* fmt, va_list args);', '')
        return '#include "fnv_win32_hk_format.h"\n' + source
    if path == STRINGS:
        # CB10D0 is a global length read; no native caller uses the private namespace.
        change('namespace fnv_00cb10d0 {\n', '')
        change('}  // namespace fnv_00cb10d0', '')
        # ECDDF1 uses the legacy bounded printf contract, including truncation.
        change('void __cdecl FUN_00ecddf1(int a, int b, int c, int d);',
               '#include "fnv_win32_hk_format.h"\n#include <stdio.h>')
        change('void __cdecl hkString_vsnprintf(int a, int b, int c, int d)',
               'int __cdecl hkString_vsnprintf(char* buf, int n, const char* fmt, va_list args)')
        change('FUN_00ecddf1(a, b, c, d);',
               'return _vsnprintf(buf, static_cast<unsigned int>(n), fmt, args);')
        change('extern "C" int __cdecl FUN_00ecddf1(char* buf, unsigned int n, const char* fmt, va_list args);', '')
        change('int ret = FUN_00ecddf1(buf, n, fmt, args);',
               'int ret = _vsnprintf(buf, static_cast<unsigned int>(n), fmt, args);')
        return source

    if path == STREAM:
        change('static __declspec(noinline) void writeString(hkStreamWriter* sb, const char* s)',
               'void FnvHkText::writeString(hkStreamWriter* sb, const char* s)')
        change('writeString(w, s);\n    writeString(w, s);',
               'FnvHkText::writeString(w, s);\n    FnvHkText::writeString(w, s);')
        change('writeString(m_writer, text);', 'FnvHkText::writeString(m_writer, text);')
    else:
        # Avoid shadowing hkResult's enumerators in the local QhkVector4 code.
        change('enum QhkResult\n', 'enum class QhkResult\n')
        change('return HK_SUCCESS;', 'return QhkResult::HK_SUCCESS;')
        change('return HK_FAILURE;', 'return QhkResult::HK_FAILURE;')
        change('normalize3IfNotZero()==HK_SUCCESS', 'normalize3IfNotZero()==QhkResult::HK_SUCCESS')
        start = source.index('// Text writer: format an integer into a scratch buffer')
        end = source.index('// @fnv 0x00cc0280', start)
        source = source[:start] + source[end:]
        change('CC0280Writer& CC0280Writer::WriteInt(int i)', 'hkOstream& hkOstream::WriteInt(int i)')
        change('CC0280WriteString(m_pDataStream, pcBuffer);', 'FnvHkText::writeString(m_writer, pcBuffer);')
    return '#include "fnv_win32_hk_text.h"\n' + source
