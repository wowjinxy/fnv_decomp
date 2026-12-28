#pragma once

#include "fnv_win32_task_queue.h"

// PC 00449240 is shared by queued references, distant 3D attachments and
// priority I/O tasks. All three payloads use the BSTask reference at +8.
namespace FnvReferenceQueue {
using FnvTaskQueue::Ptr;
struct Local : Ptr {
    explicit Local(FnvTaskReference::Task* task = nullptr) : Ptr{task}
    {
        if (p) FnvTaskReference::Retain(p);
    }
    Local(const Local&) = delete;
    Local& operator=(const Local&) = delete;
    ~Local() { if (p) FnvTaskReference::Release(p); }
};
struct Node {
    Node* volatile next;
    union {
        Ptr value;
        Node* retiredNext;
    };
    Node() : next(nullptr), value{} {}
    ~Node();
};
struct Core {
    virtual ~Core() = default;
    virtual void* CreateInterface(unsigned index) = 0;
    virtual void OnPush() = 0;
    virtual void OnPop() = 0;
    virtual unsigned Count() const = 0;
    Node* volatile head;
    Node* volatile tail;
    unsigned retireLimit;
    Node** hazards;
    FnvThreadInterface::Manager* manager;
    unsigned words18[2];
};
struct Queue : Core {
    RecursiveSpinLock lock;
    void Push(const Ptr& task);
    bool Pop(Ptr& output);
    void RemoveAll(bool destroying);
};
struct Priority {
    virtual ~Priority() = default;
    virtual void OnPush() = 0;
    Queue** items;
    void Push(int index, const Ptr& task);
};
struct Worker {
    Queue* queue;
    Node* volatile* hp0;
    Node* volatile* hp1;
    unsigned retiredCount;
    Node* retired;
    void Push(const Ptr& task);
    bool Pop(Ptr& output);
    void Retire(Node* node);
    void Scan();
    void Drain();
    void* Dispose(unsigned flags);
};

static_assert(sizeof(Local) == 4 && sizeof(Node) == 8 && offsetof(Node, value) == 4);
static_assert(sizeof(Core) == 0x20 && sizeof(Queue) == 0x40 && offsetof(Priority, items) == 4);
static_assert(offsetof(Queue, head) == 4 && offsetof(Queue, tail) == 8);
static_assert(offsetof(Queue, retireLimit) == 0xc && offsetof(Queue, hazards) == 0x10);
static_assert(offsetof(Queue, manager) == 0x14 && offsetof(Queue, lock) == 0x20);
static_assert(sizeof(Worker) == 0x14 && offsetof(Worker, hp0) == 4 && offsetof(Worker, hp1) == 8);
static_assert(offsetof(Worker, retiredCount) == 0xc && offsetof(Worker, retired) == 0x10);
}
