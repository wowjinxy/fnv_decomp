"""Win32 PC I/O queue: connect priority, pop, worker and retired-node scan."""
from x86_doors import block, edit
from x86_queue_reset import priority_clear, destroy_entries, queue_reset
from x86_thread_interface import MANAGER
from x86_task_reference import DEQUEUE, LOOKUP, TASKS, VARIANT

POP = 'src/fallout_shared/tessaveloadgame_ob1_variant.cpp'
HEADER = '#include "fnv_win32_task_queue.h"\n'


def dequeue(text):
    text = block(text, 'struct Elem00c3e420\n', 'struct Container00c3e420\n', '')
    text = edit(text, 'Elem00c3e420** items;', 'FnvTaskQueue::Queue** items;')
    text = edit(text, 'items[i]->LockFreeQueue_NiPointer_IOTask_Pop_00c3e490(arData)',
                'items[i]->Pop(reinterpret_cast<FnvTaskQueue::Ptr*>(arData))')
    text = block(text, 'struct ObjA\n{\n    int unk00, unk04;\n    volatile long count;',
                 '// @fnv 0x00c3ea60', '')
    text = edit(text, 'bool Worker::TryDequeue(Ptr* output)', 'bool FnvTaskQueue::Worker::TryDequeue(Ptr* output)')
    text = block(text, '            if (output->p != 0)\n            {\n                if (output->p)',
                 '            return false;', '            output->Assign(nullptr);\n')
    text = block(text, '        {\n            Ptr* source = &next->value;',
                 '        {\n            Node* expected = head;', '        output->Assign(next->value.p);\n')
    text = block(text, '                {\n                    Ptr* output = &next->value;',
                 '                break;', '                next->value.Assign(nullptr);\n')
    return edit(text, '    UpdateReferenceState_00c3f090(head);', '    Retire(head);')


def scan(text):
    text = block(text, 'struct FUN_00c42b60_class\n{', 'void __cdecl EnsureArenaAllocated(void*);', '')
    text = edit(text, 'struct FUN_00c42b60_class;\n', '')
    text = edit(text, '    FUN_00c42b60_class* m_pObject;', '    FnvTaskQueue::Worker* m_pObject;')
    # Retired nodes no longer own a task. The original zeroes the union
    # before the inlined reference destructor; only the node storage is freed.
    return block(text, 'namespace fnv_00c42b80 {', 'void FnvStartup::DestroySceneExtraData', '''namespace fnv_00c42b80 {
struct C42Guard {
    int previous;
    C42Guard() : previous(FnvMemory::SetContext(6)) {}
    ~C42Guard() { FnvMemory::SetContext(previous); }
};
}  // namespace fnv_00c42b80

// @fnv 0x00c42b80
void FnvTaskQueue::Worker::Scan()
{
    fnv_00c42b80::C42Guard context;
    unsigned int slots = queue->manager->capacity * 2;
    // C42C03: checked array allocation saturates the byte count on overflow.
    size_t bytes = slots > SIZE_MAX / sizeof(Node*) ? SIZE_MAX : slots * sizeof(Node*);
    auto* snapshot = static_cast<Node**>(FnvMemory::Allocate(bytes));
    memmove(snapshot, queue->hazards, slots * sizeof(Node*));
    Node* retained = nullptr;
    unsigned int count = 0;
    while (retired) {
        Node* node = retired;
        retired = node->retiredNext;
        bool found = false;
        for (unsigned int i = 0; i < slots; ++i) {
            if (snapshot[i] == node) {
                found = true;
                break;
            }
        }
        if (found) {
            node->retiredNext = retained;
            retained = node;
            ++count;
        } else {
            node->retiredNext = nullptr;
            FnvMemory::Free(node);
        }
    }
    FnvMemory::Free(snapshot);
    retired = retained;
    retiredCount = count;
}

''')


def task_queue(text, path):
    if path == MANAGER:
        # 0044DFC0: this is the other enqueue specialization. Its next
        # and empty value occupy two words. No I/O destructor is needed.
        text = edit(text, '    HandlerRegistration();',
                    '    HandlerRegistration() : pNext(nullptr), kValue{} {}')
        return text
    if path == DEQUEUE:
        text = priority_clear(dequeue(text))
    elif path == POP:
        text = block(text, 'extern "C" void BSTask_int64_DecRefCount(void* p);',
                     'extern MemoryManager g_memoryManager;', '''// @fnv 0x00c3e490
bool FnvTaskQueue::Queue::Pop(Ptr* output)
{
    lock.Lock(nullptr);
    bool result = FnvThreadInterface::Get<Worker>(this)->TryDequeue(output);
    lock.Unlock();
    return result;
}

''')
    elif path == LOOKUP:
        text = block(text, 'struct Obj090\n{', 'struct FUN_00c41610_Obj', '''// @fnv 0x00c3f090
void FnvTaskQueue::Worker::Retire(Node* node)
{
    node->value.Assign(nullptr);
    node->retiredNext = retired;
    retired = node;
    if (++retiredCount == queue->retireLimit)
        Scan();
}

''')
    elif path == TASKS:
        text = block(text, 'struct FUN_00c42b60_class {', 'void __cdecl EnsureArenaAllocated(void*);',
                     '''// @fnv 0x00c42b60
void FnvTaskQueue::Worker::Drain()
{
    while (retiredCount)
        Scan();
}

''')
        text = edit(text, 'struct FUN_00c42b60_class;\n', '')
        text = destroy_entries(text)
    elif path == VARIANT:
        text = queue_reset(scan(text))
    else:
        return text
    return HEADER + text
