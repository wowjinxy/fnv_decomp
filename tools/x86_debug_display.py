"""Win32 Havok debug display process, handler list and secondary entries."""
from x86_doors import block, edit

PROCESS = 'src/havok/common/visualize/process/hkdebugdisplayprocess.cpp'
WORLD = 'src/havok/physics/dynamics/world/hkpworld.cpp'

HANDLERS = '''
static_assert(offsetof(hkDebugDisplay, m_debugDisplayHandlers) == 8);
static_assert(offsetof(hkDebugDisplay, m_arrayLock) == 0x14);

// @fnv 0x00c99590
void hkDebugDisplay::removeDebugDisplayHandler(hkDebugDisplayHandler* item)
{
    EnterCriticalSection(m_arrayLock);
    auto& list = m_debugDisplayHandlers;
    int i = list.indexOf(item);
    if (i >= 0) {
        int last = --list.m_iElementCount;
        if (last != i)
            list.m_data[i] = list.m_data[last];
    }
    LeaveCriticalSection(m_arrayLock);
}

// @fnv 0x00c99ce0
void hkDebugDisplay::addDebugDisplayHandler(hkDebugDisplayHandler* item)
{
    EnterCriticalSection(m_arrayLock);
    auto& list = m_debugDisplayHandlers;
    auto& router = hkMemoryRouter::getInstance();
    if (list.m_iElementCount == (list.m_iCapacityState & list.CAPACITY_MASK))
        hkArrayUtil::_reserveMore(router.heap(), &list, sizeof(item));
    list.m_data[list.m_iElementCount++] = item;
    LeaveCriticalSection(m_arrayLock);
}

'''

ENTRIES = '''
extern hkDebugDisplay* DAT_012681e0;
void __cdecl hkDebugDisplayProcess_registerProcess();

namespace DebugDisplayPC {
struct Process;
struct ProcessEntry {
    void* volatile vf;
    Process* Destroy(unsigned);
};
struct HandlerEntry {
    void* volatile vf;
    Process* Destroy(unsigned);
};
struct Process {
    void* vf;
    unsigned short size;
    short references;
    ProcessEntry process;
    unsigned char active;
    unsigned char rest[0x13];
    HandlerEntry handler;

    Process* Initialize();
    void Detach();
    Process* Destroy(unsigned);
};
static_assert(sizeof(Process) == 0x24);
static_assert(offsetof(Process, size) == 4 && offsetof(Process, references) == 6);
static_assert(offsetof(Process, process) == 8 && offsetof(Process, active) == 12);
static_assert(offsetof(Process, handler) == 0x20);

// @fnv 0x00ddcaf0
Process* Process::Initialize()
{
    references = 1;
    process.vf = &DAT_010d1508;
    active = 1;
    handler.vf = &DAT_010d7cfc;
    vf = &DAT_010d7ed0;
    process.vf = &DAT_010d7eb0;
    handler.vf = &DAT_010d7e5c;
    if (DAT_01269cdc == 0)
        hkDebugDisplayProcess_registerProcess();
    DAT_012681e0->addDebugDisplayHandler(reinterpret_cast<hkDebugDisplayHandler*>(&handler));
    return this;
}

// @fnv 0x00ddcb50
void Process::Detach()
{
    vf = &DAT_010d7ed0;
    process.vf = &DAT_010d7eb0;
    handler.vf = &DAT_010d7e5c;
    DAT_012681e0->removeDebugDisplayHandler(reinterpret_cast<hkDebugDisplayHandler*>(&handler));
    handler.vf = &DAT_010d7cfc;
    process.vf = &DAT_010d1508;
    vf = &DAT_0102e388;
}

// @fnv 0x00ddcc10
Process* Process::Destroy(unsigned flags)
{
    Detach();
    if (flags & 1)
        hkMemoryRouter::getInstance().heap().blockFree(this, size);
    return this;
}

// @fnv 0x00ddcbf0
Process* HandlerEntry::Destroy(unsigned flags)
{
    auto* base = reinterpret_cast<unsigned char*>(this) - offsetof(Process, handler);
    return reinterpret_cast<Process*>(base)->Destroy(flags);
}

// @fnv 0x00ddcc00
Process* ProcessEntry::Destroy(unsigned flags)
{
    auto* base = reinterpret_cast<unsigned char*>(this) - offsetof(Process, process);
    return reinterpret_cast<Process*>(base)->Destroy(flags);
}

// @fnv 0x00ddcb90
hkProcess* Create(const hkProcessFactory::Contexts&)
{
    void* storage = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Process));
    auto* full = ::new (storage) Process;
    full->size = sizeof(Process);
    auto* initialized = full->Initialize();
    return initialized ? reinterpret_cast<hkProcess*>(&initialized->process) : nullptr;
}
}

// @fnv 0x00ddcbc0
void __cdecl hkDebugDisplayProcess_registerProcess()
{
    DAT_01269cdc = DAT_01269cd0->RegisterProcess("Debug Display", DebugDisplayPC::Create);
}

'''


def debug_display(text, path):
    if path == WORLD:
        return block(text, 'class hkListenerListC995 {', 'class Ce52e0Helper', HANDLERS)
    if path != PROCESS:
        return text
    text = block(text, 'class ProcessManager\n', 'namespace fnv_00ddcbe0 {', ENTRIES)
    text = block(text, 'namespace fnv_00ddcc10 {', 'extern unsigned int g_01269cdc;', '')
    text = block(text, '// FUN_00ddcbf0: MSVC adjustor thunk', 'namespace fnv_00ddc900 {', '')
    text = block(text, 'namespace fnv_00ddcaf0 {', 'template <class T> class HavokElementArray;', '')
    # The per-process tag is in zero-filled storage, not the display singleton.
    text = edit(text, 'extern volatile int DAT_01269cdc;', '''#include <new>
#include "hkProcessFactory.h"
#include "hkDebugDisplay.h"
#include "hkMemoryRouter.h"
static volatile int DAT_01269cdc;''')
    text = edit(text, 'extern int DAT_01269cdc;', '')
    text = edit(text, 'extern unsigned int DAT_01269cdc;', '', 5)
    text = edit(text, 'extern int g_callbackContext;', '')
    text = edit(text, 'g_callbackContext', 'DAT_01269cdc')
    text = edit(text, 'extern unsigned int g_01269cdc;', '')
    return edit(text, 'g_01269cdc', 'DAT_01269cdc', 2)
