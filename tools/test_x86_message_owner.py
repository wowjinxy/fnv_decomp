"""Win32 pre-main and dynamic handler lifetimes; never touch real warning files."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_message_owner import BASE, HANDLER, VARIANT, MODEL, TESFILE


def run():
    core, handler, variant = map(source, (BASE, HANDLER, VARIANT))
    check('message_owner', '\n'.join([
        '#include "MessageHandler.h"\n#include "fnv_system_file.h"\n#include <cassert>\n#include <new>',
        FIXTURE,
        core[core.index('// The base and derived deleting destructors'):],
        method(source(TESFILE), 'const char* MessageHandler_GetWarningFileName()'),
        method(handler, 'MessageHandler::MessageHandler(bool'),
        method(handler, 'int __cdecl MessageHandler::Report('),
        next(line for line in handler.splitlines() if line.startswith('int MessageHandler::vf04(')),
        method(handler, 'MessageHandler::~MessageHandler()'),
        method(variant, 'void __cdecl MessageHandler_InitSDM()\n{'),
        method(source('src/staging/blk_00860000_od.cpp'), 'void __cdecl DestroyMessageHandler()'),
        method(source(MODEL), 'BSCoreMessage* BSCoreMessage_GetInstance()'),
        TEST,
    ]), headers=['include/BSCoreMessage.h', 'include/MessageHandler.h'])


FIXTURE = r'''
struct RecordingHeap {
    int allocs = 0, releases = 0;
    bool fail = false;
    void* Allocate(unsigned n) {
        assert(n == 8);
        if (fail) return nullptr;
        ++allocs;
        return ::operator new(n);
    }
    void Deallocate(void* p) {
        assert(p);
        ++releases;
        ::operator delete(p);
    }
} g_memoryManager;
MessageHandler* MessageHandler::pHandler;
BSCoreMessage* g_coreMessage;
char DAT_01202c50[260] = "warning-test";
unsigned __int64 length;
int error, removed;
int BSSystemFile::GetFileSize(const char* name, Size& bytes) {
    assert(name == DAT_01202c50);
    bytes = length;
    return error;
}
int BSSystemFile_DeleteFileA(const char* path) {
    assert(path == DAT_01202c50);
    ++removed;
    return 0;
}
'''


TEST = r'''
MessageHandler beforeMain(true);
__declspec(noinline) void Dispatch(BSCoreMessage& handler)
{
    handler.vf01(4);
    assert(!handler.vf02(1));
    assert(!handler.Report("file", 123, "message"));
    assert(!handler.vf04(2));
    assert(!handler.Log(4, "msg", 0, 0, 0));
}
int main()
{
    auto& current = MessageHandler::pHandler;
    assert(current == &beforeMain && current->bStatic && !BSCoreMessage_GetInstance());
    DestroyMessageHandler();
    assert(current == &beforeMain && !g_memoryManager.releases);
    Dispatch(*current);
    {
        MessageHandler earlier(true);
        MessageHandler_InitSDM();
        assert(current && !current->bStatic && current != &earlier);
        g_coreMessage = current;
        Dispatch(*BSCoreMessage_GetInstance());
    }
    assert(current && current == g_coreMessage);
    length = 0x100000046ULL;
    DestroyMessageHandler();
    assert(!current && !removed && g_memoryManager.releases == 1);
    g_coreMessage = nullptr;
    length = 70;
    error = 1;
    MessageHandler_InitSDM();
    DestroyMessageHandler();
    assert(!removed && !current);
    error = 0;
    MessageHandler_InitSDM();
    DestroyMessageHandler();
    DestroyMessageHandler();
    assert(!current && removed == 1 && g_memoryManager.releases == 3);
    length = 0;
    g_memoryManager.fail = true;
    MessageHandler_InitSDM();
    assert(!current && g_memoryManager.allocs == 3);
}
'''


if __name__ == '__main__':
    run()
