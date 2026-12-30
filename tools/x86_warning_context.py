"""Win32 warning context indexes, startup defaults and message-menu callbacks."""
from x86_doors import block, edit

CORE = 'src/staging/blk_00aa0000_od.cpp'
HANDLER = 'src/staging/blk_00c20000_od.cpp'
MENU = 'src/fallout/interface/menus/messagemenu.cpp'
YES = MENU.replace('.cpp', '_rtm_variant.cpp')
HEADER = '#include "fnv_win32_warning_context.h"\n'


def warning_context(text, path):
    # Separate zero-filled PC .data slots. The current 32-bit context
    # follows g_coreMessage; queueing is a byte just before the bad-form
    # flag. Neither belongs to the 24-byte disabled-context array.
    if path == 'src/staging/blk_00860000_od.cpp':
        return edit(text, 'extern int DAT_011f638c;', 'int DAT_011f638c = 0;')
    if path == 'src/staging/blk_00440000_od.cpp':
        return edit(text, 'extern unsigned char DAT_01202d62;', 'unsigned char DAT_01202d62 = 0;')
    if path == CORE:
        text = edit(text, 'extern "C" unsigned char DAT_011f6370[];',
                    HEADER + '#include "MessageHandler.h"')
        text = edit(text, 'void SetByteAtOffset(char* p, char c)',
                    'void FnvWarnings::SetDisabled(unsigned context, unsigned char value)')
        text = edit(text, '    p[(int)DAT_011f6370] = c;', '    disabled[context] = value;')
        text = edit(text, 'extern "C" void __cdecl BSCoreMessage_IsWarningDisabled(int);\n', '')
        text = edit(text, '    BSCoreMessage_IsWarningDisabled(local);',
                    '    return FnvWarnings::IsDisabled(local);')
        text = edit(text, 'void __thiscall CheckWarningDisabled(int arg);',
                    'unsigned char __thiscall CheckWarningDisabled(int arg);')
        text = edit(text, 'void __thiscall FUN_00aa4c10_class::CheckWarningDisabled',
                    'unsigned char __thiscall FUN_00aa4c10_class::CheckWarningDisabled')
        text = block(text, 'extern "C" void __cdecl SetByteAtOffset(int, int);',
                     '// @fnv 0x00aa4c40', '')
        text = edit(text, 'FUN_00aa4c40_class::BSCoreMessage_DisableContextMessages(int aWarningContext)',
                    'MessageHandler::BSCoreMessage_DisableContextMessages(unsigned aWarningContext)')
        text = edit(text, 'SetByteAtOffset(aWarningContext, 1);', 'FnvWarnings::SetDisabled(aWarningContext, 1);')
        text = edit(text, 'unsigned char __cdecl BSCoreMessage_IsWarningDisabled(char* aWarningContext)',
                    'unsigned char FnvWarnings::IsDisabled(unsigned context)')
        return edit(text, '    return aWarningContext[(int)DAT_011f6370];', '    return disabled[context];')
    if path == CORE.replace('.cpp', '_ob1_variant.cpp'):
        text = block(text, 'void SetByteAtOffset(char* p, char c);', 'extern "C" void* DAT_010a2708;', '')
        return edit(text, 'unsigned char __cdecl BSCoreMessage_IsWarningDisabled(char* aWarningContext);', '')
    if path == HANDLER:
        text = edit(text, 'extern "C" unsigned char DAT_011f6370[];',
                    HEADER + 'unsigned char FnvWarnings::disabled[24]{}; // 011F6370')
        text = edit(text, 'extern unsigned char DAT_011f6370[0x18];\n', '')
        text = edit(text, '((unsigned char*)DAT_011f6370)[i]', 'FnvWarnings::disabled[i]')
        text = edit(text, 'DAT_011f6370[i]', 'FnvWarnings::disabled[i]')
        for last in 'cdef':
            name = 'DAT_011af49' + last
            text = edit(text, 'extern "C" unsigned char ' + name + ';',
                        'unsigned char ' + name + ' = 1;')
        text = edit(text, 'extern NativeMessageBox DAT_01202d5c;', 'NativeMessageBox DAT_01202d5c = nullptr;')
        text = edit(text, 'extern "C" unsigned char DAT_01202d55;', 'unsigned char DAT_01202d55 = 0;')
        text = edit(text, 'extern unsigned char DAT_01202d55;\n', '')
        text = edit(text, 'extern int DAT_01202d70;\n', '', 2)
        return edit(text, 'using NativeMessageBox =', 'int DAT_01202d70 = 0;\nusing NativeMessageBox =')
    if path == HANDLER.replace('.cpp', '_ob1_variant.cpp'):
        for last in 'cdef':
            text = edit(text, 'extern "C" unsigned char DAT_011af49' + last + ';\n', '')
        text = edit(text, 'extern unsigned char DAT_011f6370[0x18];\n', '')
        return edit(text, 'extern "C" unsigned char DAT_01202d55;\n', '')
    if path == MENU:
        return HEADER + edit(text, 'extern char DAT_01202d54;', 'unsigned char DAT_01202d54 = 0;')
    if path == YES:
        return '#include <cstddef>\n' + HEADER + edit(
            text, 'void __cdecl MessageHandler_SetYesToAll(bool);',
            'static_assert(offsetof(MessageQueueEntryView, m_uiMessageFlags) == 0x2c);')
    return text
