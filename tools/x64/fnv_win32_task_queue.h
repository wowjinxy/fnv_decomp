#pragma once

#include "fnv_win32_task_reference.h"
#include "fnv_win32_thread_interface.h"
#include "RecursiveSpinLock.h"

namespace FnvTaskQueue {
struct Ptr {
    FnvTaskReference::Task* p;

    void Assign(FnvTaskReference::Task* const& other)
    {
        if (p != other) {
            if (p) FnvTaskReference::Release(p);
            p = other;
            if (p) FnvTaskReference::Retain(p);
        }
    }
};
struct Node {
    Node* volatile next;
    // +4 owns a task while queued. Only after releasing it may the worker
    // store the next retired node here. That link never owns a task.
    union {
        Ptr value;
        Node* retiredNext;
    };
};
struct Worker;
struct QueueCore {
    virtual ~QueueCore() = default;
    virtual void* CreateInterface(unsigned int index) = 0;
    virtual void Reserved2() = 0;
    virtual void dec() = 0;
    Node* volatile head;
    Node* volatile tail;
    unsigned int retireLimit;
    Node** hazards;
    FnvThreadInterface::Manager* manager;
    unsigned int words18[2];
};
// Keep the vfptr and queue fields in the unaligned prefix. An aligned
// lock declared in that same prefix makes MSVC pad after the vfptr.
struct Queue : QueueCore {
    RecursiveSpinLock lock;

    bool Pop(Ptr* output);
    void RemoveAll(bool destroying);
};
struct Worker {
    Queue* queue;
    volatile unsigned long* hazardHead;
    volatile unsigned long* hazardNext;
    unsigned int retiredCount;
    Node* retired;

    bool TryDequeue(Ptr* output);
    void Retire(Node* node);
    void Scan();
    void Drain();
};
static_assert(sizeof(Ptr) == 4 && sizeof(Node) == 8 && offsetof(Node, value) == 4);
static_assert(sizeof(QueueCore) == 0x20);
static_assert(sizeof(Queue) == 0x40 && offsetof(Queue, words18) == 0x18);
static_assert(offsetof(Queue, head) == 4 && offsetof(Queue, tail) == 8);
static_assert(offsetof(Queue, retireLimit) == 0xc && offsetof(Queue, hazards) == 0x10);
static_assert(offsetof(Queue, manager) == 0x14 && offsetof(Queue, lock) == 0x20);
static_assert(offsetof(Worker, hazardHead) == 4 && offsetof(Worker, hazardNext) == 8);
static_assert(offsetof(Worker, retiredCount) == 0xc && offsetof(Worker, retired) == 0x10);
}
