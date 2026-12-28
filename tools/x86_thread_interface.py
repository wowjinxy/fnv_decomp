"""Win32 TLS-backed interface ownership for the lock-free queues and maps."""
from x86_doors import block, edit

MANAGER = 'src/staging/blk_00440000_od.cpp'
LOADER = 'src/fallout_shared/modelloader.cpp'
HEADER = '#include "fnv_win32_thread_interface.h"\n'
STRUCTURES = 'src/bsmain/threadsafestructures_h_unit.cpp'
CONTEXT_USERS = {
    MANAGER, 'src/fallout_shared/speedtree/bstreemanager.cpp',
    'src/staging/blk_00520000_od.cpp', 'src/staging/blk_006c0000_od.cpp',
    'src/unmapped/threadsafestructures.cpp',
}


def contexts(text, path):
    # PC 010173F8 is a read-only character array passed to AutoMemContext.
    # Use BSMain's existing C linkage, including inside fnv_006c6e60.
    if path == STRUCTURES:
        return text + r'''
extern "C" const char kThreadSafeStructuresSourceFile[] =
    R"(d:\_fallout3\platforms\common\code\bsmain\ThreadSafeStructures.inl)";
'''
    if path in CONTEXT_USERS:
        if path == 'src/unmapped/threadsafestructures.cpp':
            text = edit(text, '_kThreadSafeStructuresSourceFile', 'kThreadSafeStructuresSourceFile', 11)
            count = 2
        else:
            count = 1
        text = edit(text, 'extern const char kThreadSafeStructuresSourceFile[];\n', '', count)
        return 'extern "C" const char kThreadSafeStructuresSourceFile[];\n' + text
    return text


def thread_interface(text, path):
    text = contexts(text, path)
    if path == MANAGER:
        text = block(text, 'void __cdecl TlsGetValue_(unsigned int a)', 'struct S_0044dbc0', '''void* __cdecl TlsGetValue_(unsigned int index)
{
    return TlsGetValue(index);
}

// @fnv 0x0044d5c0
void* FnvThreadInterface::Manager::Get(Owner* owner)
{
    void* value = TlsGetValue_(tlsIndex);
    return value ? value : Add(owner);
}

''')
        text = block(text, 'struct FUN_0044e3a0_Arg\n{', 'struct FUN_0044f420_class', '''int _TlsSetValue(unsigned long index, void* value);

// @fnv 0x0044e3a0
void* FnvThreadInterface::Manager::Add(Owner* owner)
{
    // PC reserves first, including on overflow. Never roll back this counter.
    unsigned int index = static_cast<unsigned int>(_InterlockedIncrement(&claimed)) - 1u;
    if (index >= capacity)
        return nullptr;

    void* value = owner->CreateInterface(index);
    entries[index].value = value;
    entries[index].threadId = gm_GetCurrentThreadId();
    _TlsSetValue(tlsIndex, value);
    return value;
}

''')
        return HEADER + text
    if path == LOADER:
        text = block(text, 'void __fastcall ThreadSpecificInterfaceManager_GetInterface(',
                     'namespace fnv_00449fa0 {', '''// @fnv 0x00449f80
void* __fastcall LockFreeMap_GetInterface_0(FnvThreadInterface::Owner* owner)
{
    return owner->manager->Get(owner);
}

''')
        return HEADER + text
    return text
