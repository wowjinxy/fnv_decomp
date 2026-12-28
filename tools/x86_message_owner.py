"""Use native Win32 message objects for both CRT and InitSDM registration."""
from x86_doors import block, edit
from x86_warning_context import CORE, HANDLER

VARIANT = HANDLER.replace('.cpp', '_ob1_variant.cpp')
BASE = 'src/bscore/bscoremessage.cpp'
MODEL = 'src/fallout_shared/modelloader.cpp'
SHADER = 'src/gamebryo2.2/corelibs/niconsolerenderer/nid3dshaderfactory.cpp'
HAVOK = 'src/havok/unplaced/havokstream.cpp'
TESFILE = 'src/fallout_shared/tesfile.cpp'
GLOBALS = 'src/generated/global_object_initializers.cpp'
API = '#include "BSCoreMessage.h"\n'


# 010A2708 / 010C14A8. 0062593D invokes +0C with the receiver on
# the stack. 0043BC3B and 00E920A9 invoke +14 with the receiver in ECX.
INTERFACE = '''    BSCoreMessage();
    virtual ~BSCoreMessage();
    virtual void vf01(int);
    virtual int vf02(int);
    virtual int __cdecl Report(const char*, int, const char*);
    virtual int vf04(int);
    virtual BSCoreMessage* Log(int, const char*, int, int, int);
    static void operator delete(void*) noexcept;
    void ProcessState_00aa4ce0();
    void ProcessState_00aa4ca0(unsigned, unsigned, float, unsigned, unsigned);
'''

BODY = '''
// The base and derived deleting destructors (00AA4D00, 00C3C430)
// both use the game heap. The other entries below are PC return values.
BSCoreMessage::BSCoreMessage() = default; // 00AA4C60
BSCoreMessage::~BSCoreMessage() = default; // 00AA4C80
void BSCoreMessage::operator delete(void* p) noexcept { g_memoryManager.Deallocate(p); }
void BSCoreMessage::vf01(int) {} // 00AA4A50
int BSCoreMessage::vf02(int) { return 0; } // 00AA7890
int __cdecl BSCoreMessage::Report(const char*, int, const char*) { return 0; } // 00AA4D30
int BSCoreMessage::vf04(int) { return 0; } // 00AA7890
BSCoreMessage* BSCoreMessage::Log(int, const char*, int, int, int) { return nullptr; } // 00AA4D40
'''

CONSTRUCTOR = '''// 00C3BCF0. The CRT object is static, the InitSDM replacement isn't.
static_assert(sizeof(BSCoreMessage) == 4 && sizeof(MessageHandler) == 8);
static_assert(offsetof(MessageHandler, bStatic) == 4);
MessageHandler::MessageHandler(bool isStatic) : bStatic(isStatic)
{
    pHandler = this;
}

// 00C3C070
int MessageHandler::vf04(int) { return 0; }

'''

DESTRUCTOR = '''// 00C3BDA0. Compare the full 64-bit size, not just its low word.
MessageHandler::~MessageHandler()
{
    BSSystemFile::Size size;
    if (BSSystemFile::GetFileSize(MessageHandler_GetWarningFileName(), size) == 0 && size == 0x46)
        BSSystemFile_DeleteFileA(MessageHandler_GetWarningFileName());
    if (pHandler == this)
        pHandler = nullptr;
}

'''


def handler(text):
    text = block(text, 'extern const void* DAT_010c14a8;', 'unsigned char DAT_011af49c = 1;', CONSTRUCTOR)
    text = edit(text, 'int __cdecl Object_ComputeValue_00c3c200()',
                'int __cdecl MessageHandler::Report(const char*, int, const char*)')
    text = block(text, '// @fnv 0x00c3c430', 'extern MemoryManager g_memoryManager;', '')
    text = edit(text, 'extern unsigned int DAT_01202d74;\nextern unsigned int DAT_011f6388;',
                'BSCoreMessage* g_coreMessage = nullptr; // 011F6388')
    text = edit(text, '    DAT_011f6388 = DAT_01202d74;', '    g_coreMessage = MessageHandler::pHandler;')
    text = edit(text, 'int* __cdecl MessageHandler_GetWarningFileName();', 'const char* MessageHandler_GetWarningFileName();')
    text = block(text, 'int __cdecl GetFileSize(int* buf, int* out);', '// @fnv 0x00c3be40', DESTRUCTOR)
    return '#include "fnv_system_file.h"\n' + text


def init(text):
    text = edit(text, 'int __cdecl Object_ComputeValue_00c3c200();\n', '')
    text = edit(text, 'extern unsigned int DAT_01202d74;\nextern unsigned int DAT_011f6388;\n', '')
    text = edit(text, 'int* __cdecl MessageHandler_GetWarningFileName();', 'const char* MessageHandler_GetWarningFileName();')
    text = edit(text, 'int __cdecl GetFileSize(int* buf, int* out);\n', '')
    text = block(text, 'struct MH\n', '// @fnv 0x00c3c460', '')
    # This unit already declares placement new; <new> would redeclare it.
    return edit(text, '    MessageHandler::pHandler = (MessageHandler*)new MH(false);',
                '''    void* storage = g_memoryManager.Allocate(sizeof(MessageHandler));
    MessageHandler::pHandler = storage ? ::new (storage) MessageHandler(false) : nullptr;''')


def message_owner(text, path):
    if path == 'include/BSCoreMessage.h':
        return (block(text, '    virtual ~BSCoreMessage();', '};', INTERFACE) +
                '\nextern BSCoreMessage* g_coreMessage;\nBSCoreMessage* BSCoreMessage_GetInstance();\n')
    if path == 'include/MessageHandler.h':
        text = edit(text, '    virtual ~MessageHandler();', '''    explicit MessageHandler(bool isStatic);
    ~MessageHandler() override;
    int __cdecl Report(const char*, int, const char*) override;
    int vf04(int) override;''')
        return block(text, '    void* __thiscall BSCoreMessage_BSCoreMessage();', '};', '')
    if path == BASE:
        text = block(text, '// @fnv 0x00aa4d30', '    return this;\n}', BODY)
        return edit(text, '    return this;\n}', '')
    if path == CORE:
        text = block(text, 'extern "C" void* DAT_010a2708;', '// @fnv 0x00aa4ce0', '')
        text = edit(text, 'AbstractHeapLogger::ProcessState_00aa4ce0', 'BSCoreMessage::ProcessState_00aa4ce0')
        text = block(text, 'struct FUN_00aa4ca0_class\n', '// @fnv 0x00aa4ca0', '')
        text = edit(text, 'FUN_00aa4ca0_class::ProcessState_00aa4ca0', 'BSCoreMessage::ProcessState_00aa4ca0')
        text = edit(text, '((FUN_00aa4ca0_class*)DAT_011f6388)', 'DAT_011f6388')
        return edit(text, 'DAT_011f6388', 'g_coreMessage', 4)
    if path == CORE.replace('.cpp', '_ob1_variant.cpp'):
        return edit(text, 'extern AbstractHeapLogger* DAT_011f6388;\n', '')
    if path == HANDLER:
        return handler(text)
    if path == VARIANT:
        return init(text)
    if path == 'include/original_global_object_initializers.h':
        return edit(text, 'extern GlobalObject_00c3bcf0 g_011c5f68;', 'class MessageHandler;\nextern MessageHandler g_011c5f68;')
    if path == GLOBALS:
        return '#include "MessageHandler.h"\n' + edit(text, 'GlobalObject_00c3bcf0 g_011c5f68(1);',
                                                      'MessageHandler g_011c5f68(true);')
    if path == TESFILE:
        text = edit(text, 'extern int DAT_01202c50;', 'extern char DAT_01202c50[260];')
        text = edit(text, 'int* MessageHandler_GetWarningFileName()', 'const char* MessageHandler_GetWarningFileName()')
        return edit(text, '    return &DAT_01202c50;', '    return DAT_01202c50;')
    if path == 'src/fallout_shared/tesdatahandler.cpp':
        return edit(text, 'int* __cdecl MessageHandler_GetWarningFileName();', 'const char* MessageHandler_GetWarningFileName();')
    if path == MODEL:
        text = block(text, 'struct _LogStub0043bd00\n', 'void __cdecl _FNV_Warning', '')
        text = edit(text, '_LogStub0043bd00* __cdecl BSCoreMessage_GetInstance();\n', '')
        text = edit(text, 'BSCoreMessage_GetInstance()->vfn_14(', 'BSCoreMessage_GetInstance()->Log(')
        text = edit(text, 'struct AbstractHeapLogger;\nextern AbstractHeapLogger* DAT_011f6388;\n', '', 2)
        text = edit(text, 'namespace fnv_0043bd00 {\n', '')
        text = edit(text, '}  // namespace fnv_0043bd00\n', '')
        text = edit(text, 'AbstractHeapLogger* BSCoreMessage_GetInstance()', 'BSCoreMessage* BSCoreMessage_GetInstance()')
        return API + edit(text, 'DAT_011f6388', 'g_coreMessage', 2)
    if path == HAVOK:
        return block(text, 'struct LogStub6257\n', 'struct FUN_00622570\n', '')
    if path == SHADER:
        text = block(text, 'class Logger\n', 'class ShaderFactory\n', '')
        return API + edit(text, 'DAT_011f6388', 'g_coreMessage', 2)
    return text
