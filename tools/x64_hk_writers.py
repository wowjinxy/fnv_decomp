"""Verified 32-bit CC0080 writers and CB0F60 callers outside hkstring.cpp."""
HULL = 'src/havok/common/internal/geometryprocessing/convexhull/hkgpconvexhull_gs_ehsc_nogs_noehsc_variant.cpp'
POINTER = 'src/havok/common/serialize/data/native/hkdataobjectnative.cpp'
SCALARS = 'src/staging/blk_00cc0000_o2.cpp'
MONITOR = 'src/havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer'
LEAK = 'src/havok/common/base/memory/allocator/checking/hkleakdetectallocator.cpp'
ERROR = 'src/havok/common/base/system/error/hkdefaulterror.cpp'
MONITORS = {MONITOR + suffix + '.cpp' for suffix in
            ('', '_ehsc_noehsc_full_variant', '_ehsc_noehsc_variant')}


def port_hk_writers(source, path):
    if path not in MONITORS and path not in (HULL, POINTER, SCALARS, LEAK, ERROR):
        return source

    def change(old, new):
        nonlocal source
        if source.count(old) != 1:
            raise ValueError(f'Review stream output in {path}: {old}')
        source = source.replace(old, new)

    # The E0FEC0 copies of E0CB80/E0CBE0 call the same CB0FA0 as
    # the other child lookups, not a namespace-private comparator.
    if path in MONITORS and 'namespace fnv_00e0fec0 {' in source:
        change('int __cdecl hkString_strCmp(const char*, const char*);\n'
               '// src: HAVOK_LIB 0x00e0cb80', '// src: HAVOK_LIB 0x00e0cb80')

    def drop_private(start, addr):
        nonlocal source
        a = source.index(start)
        b = source.index('// @fnv 0x00' + addr, a)
        if '// @fnv ' in source[a:b]:
            raise ValueError(f'Unexpected routine before {addr} in {path}')
        source = source[:a] + source[b:]

    if path in MONITORS or path in (LEAK, ERROR):
        if path == LEAK:
            change('extern "C" int __cdecl hkString_snprintf(char* buf, unsigned int n, const char* fmt, ...);', '')
            change('int __cdecl hkString_snprintf(char* buf, int n, const char* fmt, ...);', '')
        elif path == ERROR:
            change('extern "C" int __cdecl hkString_snprintf(char* buf, unsigned size, const char* fmt, ...);', '')
        else:
            change('int __cdecl hkString_snprintf(char* buffer, unsigned int size, const char* format, ...);', '')
        return '#include "fnv_win32_hk_format.h"\n' + source

    if path == HULL:
        drop_private('int __cdecl hkString_snprintf(void* buf, int size,', 'cc02d0')
        change('FUN_00cc02d0_cls* FUN_00cc02d0_cls::EvaluateValue_00cc02d0(int u)',
               'hkOstream& hkOstream::operator<<(unsigned int u) throw()')
        change('hkString_snprintf(buf, 0x2728, str_010c1a98, u);\n    writeString(m_08, buf);\n    return this;',
               'hkString_snprintf(buf, sizeof(buf), "%u", u);\n    FnvHkText::writeString(m_writer, buf);\n    return *this;')
    elif path == POINTER:
        drop_private('extern "C" int __cdecl hkString_snprintf(char* pcBuffer,', 'cc0120')
        change('str_010a5824, pvPointer', '"%p", pvPointer')
        change('writeString(reinterpret_cast<TextWriteDispatch*>(m_writer),', 'FnvHkText::writeString(m_writer,')
    else:
        drop_private('extern "C" int __cdecl hkString_snprintf(char* dst,', 'cc0370')
        drop_private('struct CC0280Stream {', 'cc0170')
        drop_private('int __cdecl hkString_strLen(int);', 'cc01e0')
        change('writeString((CC0280Stream*)self->m_writer,', 'FnvHkText::writeString(self->m_writer,')
        change('writeString(reinterpret_cast<WriterObj*>(self->m_writer),', 'FnvHkText::writeString(self->m_writer,')
        for args in ('self->m_writer, (char*)buf', 'self->m_writer, (const char*)&buffer',
                     'm_writer, (const char*)buf', 'self->m_writer, (const char*)buf'):
            change(f'    writeString({args});' if '&buffer' not in args else f'\twriteString({args});',
                   f'    FnvHkText::writeString({args});')
        change('extern const char str_01094cf0[];', '')
        change('extern const char str_010c9328[];', '')
        change('str_01094cf0, f', '"%f", f')
        change('str_010c9328, v', '"%I64u", v')
        change('CcScratchBuf buffer;', 'CcScratchBuf buffer;\n    static_assert(sizeof(buffer) == 0x2728);')
        change('10024, "%u", w', 'sizeof(buffer), "%u", static_cast<unsigned>(w)')
    return '#include "fnv_win32_hk_text.h"\n' + source
