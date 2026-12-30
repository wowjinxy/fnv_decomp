"""Exercise the PC message-handler state and warning-context access paths."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_warning_context import CORE, HANDLER, MENU


def run():
    core, handler, menu = map(source, (CORE, HANDLER, MENU))
    context = source('src/staging/blk_00860000_od.cpp')
    queue = source('src/staging/blk_00440000_od.cpp')

    def declaration(unit, start):
        line, = (line for line in unit.splitlines() if line.startswith(start))
        return line

    check('warning_context', '\n'.join([
        '#include "fnv_win32_warning_context.h"\n#include <cassert>\n#include <cstring>',
        declaration(handler, 'unsigned char FnvWarnings::disabled'),
        declaration(context, 'int DAT_011f638c'),
        declaration(queue, 'unsigned char DAT_01202d62'),
        method(context, 'int __cdecl MessageHandler_GetWarningContext()'),
        method(queue, 'void MessageHandler_SetWarningQueueing('),
        *(declaration(handler, 'unsigned char DAT_011af49' + c) for c in 'cdef'),
        declaration(handler, 'unsigned char DAT_01202d55'),
        declaration(menu, 'unsigned char DAT_01202d54'),
        declaration(handler, 'using NativeMessageBox ='),
        declaration(handler, 'NativeMessageBox DAT_01202d5c'),
        declaration(handler, 'int DAT_01202d70'),
        FIXTURE,
        method(core, 'void FnvWarnings::SetDisabled('),
        method(core, 'unsigned char FnvWarnings::IsDisabled('),
        method(core, 'unsigned char __thiscall FUN_00aa4c10_class::CheckWarningDisabled('),
        method(core, 'void __thiscall MessageHandler::BSCoreMessage_DisableContextMessages('),
        method(menu, 'void MessageHandler_SetYesToAll('),
        method(handler, 'void __cdecl Object_ProcessEntries_00c3c0c0('),
        method(handler, 'void __cdecl MessageHandler_Init('),
        method(handler, 'int __cdecl MessageHandler_DoMessageBox('),
        method(handler, 'int __cdecl MessageHandler_MenuMessageBoxYesNo('),
        method(handler, 'int __cdecl MessageHandler_MenuMessageBoxYesNoAll('),
        TEST,
    ]))


FIXTURE = r'''
struct MessageHandler {
    static MessageHandler* pHandler;
    void BSCoreMessage_DisableContextMessages(unsigned);
};
MessageHandler* MessageHandler::pHandler;
MessageHandler installed;
MessageHandler* g_coreMessage;
struct FUN_00aa4c10_class { unsigned char CheckWarningDisabled(int); };
void MessageHandler_InitSDM() { MessageHandler::pHandler = &installed; }
void MessageHandler_InstallMessageBoxHook() { DAT_01202d70 = 1; }
void MessageHandler_RemoveMessageBoxHook() { DAT_01202d70 = 0; }
int Confirm(const char* text, const char* caption, unsigned flags) {
    assert(!std::strcmp(text, "test") && !std::strcmp(caption, "Confirm"));
    assert(DAT_01202d55 == 1 && DAT_01202d54 == 0x7d);
    assert(DAT_01202d70 == (flags == 0x2033));
    return flags;
}
'''

TEST = r'''
int main()
{
    static_assert(sizeof(DAT_011f638c) == 4 && sizeof(DAT_01202d62) == 1);
    assert(!MessageHandler_GetWarningContext() && !DAT_01202d62);
    DAT_011f638c = 0x12345678;
    for (unsigned i = 0; i < 256; ++i) {
        MessageHandler_SetWarningQueueing(static_cast<unsigned char>(i));
        assert(DAT_01202d62 == i && MessageHandler_GetWarningContext() == 0x12345678);
    }
    DAT_011f638c = 0;
    MessageHandler_SetWarningQueueing(0);
    assert(DAT_011af49c == 1 && DAT_011af49d == 1 && DAT_011af49e == 1 && DAT_011af49f == 1);
    assert(!DAT_01202d54 && !DAT_01202d55 && !DAT_01202d70 && !DAT_01202d5c);
    assert(MessageHandler_MenuMessageBoxYesNo("test") == 0 && !DAT_01202d55);
    MessageHandler handler;
    FUN_00aa4c10_class reader;
    for (unsigned i = 0; i < 24; ++i) {
        assert(!reader.CheckWarningDisabled(i));
        handler.BSCoreMessage_DisableContextMessages(i);
        assert(reader.CheckWarningDisabled(i) == 1);
        FnvWarnings::SetDisabled(i, static_cast<unsigned char>(0xe0 + i));
    }
    for (unsigned i = 0; i < 24; ++i) assert(reader.CheckWarningDisabled(i) == 0xe0 + i);
    MessageHandler_Init(3, 5, 7, 9, Confirm);
    assert(g_coreMessage == &installed && DAT_01202d5c == Confirm);
    for (unsigned i = 0; i < 24; ++i) {
        assert(!reader.CheckWarningDisabled(i));
        FnvWarnings::SetDisabled(i, 1);
    }
    MessageHandler_SetYesToAll(0x7d);
    assert(!DAT_01202d55 && DAT_011af49c == 3);
    assert(MessageHandler_MenuMessageBoxYesNo("test") == 0x2034 && !DAT_01202d55);
    assert(MessageHandler_MenuMessageBoxYesNoAll("test") == 0x2033 && !DAT_01202d55);
    assert(!DAT_01202d70 && DAT_01202d54 == 0x7d);
    Object_ProcessEntries_00c3c0c0();
    for (unsigned i = 0; i < 24; ++i) assert(!reader.CheckWarningDisabled(i));
    assert(!DAT_011af49c && DAT_011af49d == 5 && DAT_011af49e == 7 && DAT_011af49f == 9);
}
'''


if __name__ == '__main__':
    run()
