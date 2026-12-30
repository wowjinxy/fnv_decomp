"""Win32 string formatting: a variadic member, not unrelated local free functions."""
from x86_doors import block, edit

HEADER = '#include "fnv_win32_string_format.h"\n'
CORE = 'src/bscore/bsstring.cpp'
SHARED = 'src/fallout_shared/'
HAVOK = 'src/staging/blk_00ca0000_o2.cpp'

# Move the existing 00406F90 body to BSCore alongside the native setter.
VS_FORMAT = '''template <> int BSStringT<char>::VSPrintF(const char* apFormat, va_list aList)
{
    int res = 0;
    char buf[1024];

    res = BSvsprintf(buf, apFormat, aList);
    Set(buf, 0);
    return res;
}'''

FORMATTERS = '''
#include <cstdio>

// 00407000 -> 00EC6CC4: standard narrow CRT vsprintf; no extra size argument.
int __cdecl BSvsprintf(char* buffer, const char* format, va_list arguments)
{
    return std::vsprintf(buffer, format, arguments);
}

// 00406F90: Set computes the stored length independently of the result.
''' + VS_FORMAT + '''

// 00406F60: variadic members take this on the stack in this ABI.
template <> int __cdecl BSStringT<char>::PrintfString(const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    int result = VSPrintF(format, arguments);
    va_end(arguments);
    return result;
}
'''


def string_format(s, path):
    if path == CORE:
        return HEADER + s + FORMATTERS
    if path == SHARED + 'modelloader.cpp':
        if s.count(VS_FORMAT) != 1:
            raise ValueError('Unexpected ModelLoader VSPrintF body')
        return block(s, 'int __cdecl BSvsprintf(char*, const char*, char*);',
                     'namespace fnv_0043b1b0 {', '')
    if path == SHARED + 'magic/effectitemlist.cpp':
        return block(s, 'int __cdecl FUN_00ec6cc4(char*, const char*, char*);',
                     'extern int DAT_01070020;', '')
    if path == 'src/fallout/interface/interface.cpp':
        return block(s, 'struct FUN_00406f90_this\n', 'namespace fnv_00703030 {', '')
    if path == SHARED + 'tesobjectrefr.cpp':
        s = edit(s, 'struct FUN_00406f90_this;\n'
                 'int BSStringT_char_SPrintF(FUN_00406f90_this*, const char*, ...);\n', '')
        s = edit(s, 'FUN_00406f90_this* aString', 'BSStringT<char>* aString', 2)
        return edit(s, 'BSStringT_char_SPrintF(aString, ', 'aString->PrintfString(')
    if path == 'src/fallout/audio/falloutradio.cpp':
        s = edit(s, 'void BSStringT_char_SPrintF(::BSStringT<char>*, const char*, ...);\n', '')
        return edit(s, 'BSStringT_char_SPrintF(&message3, ', 'message3.PrintfString(')
    if path == 'src/fallout/misc/saveload/bgssaveloadhistory_decls.h':
        return HEADER + edit(s, 'int BSvsprintf(char* buffer, const char* format, char* arguments);\n', '')
    if path == SHARED + 'tesscriptrunmanager.cpp':
        s = edit(s, 'int __cdecl BSvsprintf(char* buffer, char const* format, char* varArgs);\n', '')
        s = edit(s, 'char* varArgs;\n\n    varArgs = (char*)(&apFormat + 1);',
                 'va_list varArgs;\n    va_start(varArgs, apFormat);')
        return HEADER + edit(s, 'BSvsprintf(buffer, apFormat, varArgs);\n    varArgs = 0;',
                             'BSvsprintf(buffer, apFormat, varArgs);\n    va_end(varArgs);')
    if path == SHARED + 'tesscriptcompiler.cpp':
        # 005AEA90 constructs one eight-byte temporary, but the script name is
        # an existing string in a non-owning compiler view. Read only its data.
        s = block(s, 'struct StrBuf8\n', 'int __cdecl ConvertFromUni(', '')
        s = edit(s, 'void* args = (char*)&pcFormat + sizeof(pcFormat);',
                 'va_list args;\n    va_start(args, pcFormat);')
        s = edit(s, 'char m_kScriptName[8];',
                 'struct { char* data; unsigned short length, capacity; } m_kScriptName;')
        s = edit(s, 'args = 0;\n    StrBuf8 strBuf;', '''va_end(args);
    static_assert(offsetof(CStringArgument, m_kScriptName) == 0xC, "script name");
    static_assert(offsetof(CStringArgument, m_uiLastLineNumber) == 0x1C, "script line");
    BSStringT<char> strBuf;''')
        s = edit(s, 'BSStringT_char_SPrintF(&strBuf, ', 'strBuf.PrintfString(')
        s = edit(s, '((ScriptNameRef*)&self->m_kScriptName)->GetName()', 'self->m_kScriptName.data')
        return HEADER + '#include <stddef.h>\n' + edit(s, 'strBuf.GetText()', 'strBuf.pString', 2)
    if path == 'src/speedtree/frondengine.cpp':
        s = edit(s, 'int __cdecl FUN_00ec6cc4(char* dst, char const* fmt, char* args);\n', '')
        s = edit(s, 'char* ap4;\n    ctx.flags = 0;', 'va_list ap4;\n    ctx.flags = 0;')
        return '#include <cstdio>\n#include <stdarg.h>\n' + edit(s, '''ap4 = reinterpret_cast<char*>(&szBuffer) + sizeof(szBuffer);
    FUN_00ec6cc4(buf2, szBuffer, ap4);''', '''va_start(ap4, szBuffer);
    std::vsprintf(buf2, szBuffer, ap4);
    va_end(ap4);''')
    if path == HAVOK:
        s = edit(s, 'int __cdecl FUN_00ec6cc4(char*, const char*, char*);\n', '')
        return HEADER + '#include <cstdio>\n' + edit(s, '''void __cdecl hkString_sprintf(char* buf, const char* fmt, char* vlist)
{
    FUN_00ec6cc4(buf, fmt, (char*)&vlist);
}''', '''int __cdecl hkString_sprintf(char* buf, const char* fmt, ...)
{
    va_list vlist;
    va_start(vlist, fmt);
    int count = std::vsprintf(buf, fmt, vlist);
    va_end(vlist);
    return count;
}''')
    if path == 'src/staging/blk_00d80000_o2.cpp':
        return HEADER + edit(s, 'int __cdecl hkString_sprintf(char* buf, const char* fmt, ...);\n', '')
    return s
