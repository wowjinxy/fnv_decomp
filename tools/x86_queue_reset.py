"""Win32 I/O queue reset, including task-specific TLS disposal."""
from x86_doors import block, edit


def priority_clear(text):
    text = edit(text, '    unsigned int count;\n    bool LockFreePriorityQueue_NiPointer_IOTask_Pop',
                '    unsigned int count;\n    unsigned int size;\n    void Clear();\n    bool LockFreePriorityQueue_NiPointer_IOTask_Pop')
    text = block(text, 'struct FUN_00c41330_holder\n', '// Destructor that calls DeleteAllEntries', '')
    return edit(text, '// Iterates the container\'s items and returns true as soon as',
                '''// @fnv 0x00c3ea10
void Container00c3e420::Clear()
{
    size = 0;
    for (unsigned int i = 0; i < count; ++i)
        items[i]->RemoveAll(false);
}

// Iterates the container's items and returns true as soon as''')


def destroy_entries(text):
    return block(text, 'typedef void (__stdcall *S_00c422d0_IAT_Fn)(void*);',
                 'class FUN_00c42b40_cls\n', '''extern "C" __declspec(dllimport) int __stdcall TlsFree(unsigned long);

// @fnv 0x00c422d0
void FnvThreadInterface::Manager::DestroyTaskEntries()
{
    for (unsigned int i = 0; i < capacity; ++i) {
        auto* worker = static_cast<FnvTaskQueue::Worker*>(entries[i].value);
        if (worker) {
            worker->Drain();
            FnvMemory::Free(worker);
        }
    }
    FnvMemory::Free(entries);
    TlsFree(tlsIndex);
}

''')


def queue_reset(text):
    text = '#include <new>\n' + text
    text = block(text, 'typedef void(__stdcall* S_00c422d0_IAT_Fn)(void*);',
                 'class FUN_00c42b40_cls\n', '''extern "C" __declspec(dllimport) int __stdcall TlsFree(unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall TlsAlloc();
''')
    text = edit(text, 'DAT_0fdf050((void*)tls);', 'TlsFree(tls);')
    text = block(text, 'struct FNV_Base_c40aa0\n', 'typedef void* HANDLE;', '''struct FUN_00c40aa0 : FnvTaskQueue::Queue
{
    ~FUN_00c40aa0() override;
};

// @fnv 0x00c40aa0
FUN_00c40aa0::~FUN_00c40aa0()
{
    RemoveAll(true);
    FnvMemory::Free(hazards);
}

''')
    text = block(text, 'struct MM\n{', '#pragma function(memcpy)\nnamespace fnv_00c416a0',
                 '''// @fnv 0x00c41330
void FnvTaskQueue::Queue::RemoveAll(bool destroying)
{
    using FnvThreadInterface::Manager;
    lock.Lock(nullptr);
    int previous = FnvMemory::SetContext(6);
    unsigned int capacity = manager->capacity;
    manager->DestroyTaskEntries();
    FnvMemory::Free(manager);
    manager = nullptr;
    words18[0] = 0;
    while (Node* current = head) {
        Node* next = current->next;
        current->value.Assign(nullptr);
        FnvMemory::Free(current);
        head = next;
    }
    // On destruction the PC never reads or resets the old tail again.
    if (!destroying) {
        void* storage = FnvMemory::Allocate(sizeof(Node));
        Node* sentinel = storage ? ::new (storage) Node{nullptr, {Ptr{nullptr}}} : nullptr;
        head = sentinel;
        tail = sentinel;
        storage = FnvMemory::Allocate(sizeof(Manager));
        if (storage) {
            auto* fresh = ::new (storage) Manager;
            fresh->Initialize(capacity);
            manager = fresh;
        }
    }
    lock.Unlock();
    FnvMemory::SetContext(previous);
}

''')
    return block(text, 'namespace fnv_00c42180 {\nstruct TlsMem\n', 'int __cdecl FinishScriptRunLock(void*);',
                 '''// @fnv 0x00c42180
void FnvThreadInterface::Manager::Initialize(unsigned int count)
{
    int previous = FnvMemory::SetContext(6);
    claimed = 0;
    capacity = count;
    size_t bytes = count > SIZE_MAX / sizeof(Entry) ? SIZE_MAX : count * sizeof(Entry);
    auto* slots = static_cast<Entry*>(FnvMemory::Allocate(bytes));
    if (slots) {
        for (unsigned int i = 0; i < count; ++i)
            ::new (slots + i) Entry{};
    }
    entries = slots;
    tlsIndex = TlsAlloc();
    FnvMemory::SetContext(previous);
}

''')
