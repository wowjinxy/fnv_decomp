#pragma once

#include "fnv_win32_thread_interface.h"
#include "RecursiveSpinLock.h"

namespace FnvObstacleQueue {
struct Node {
    Node* volatile next;
    union {
        void* body;       // borrowed, unlike an I/O queue's owning task reference
        Node* retiredNext;
    };
};
struct Core {
    virtual ~Core() = default;
    virtual void* CreateInterface(unsigned int index) = 0;
    virtual void OnPush() = 0;
    virtual void OnPop() = 0;
    virtual unsigned int Count() const = 0;
    Node* volatile head;
    Node* volatile tail;
    unsigned int retireLimit;
    Node** hazards;
    FnvThreadInterface::Manager* manager;
    unsigned int words18[2];
};
struct Queue : Core {
    RecursiveSpinLock lock;
    void Push(void* const& body);
    bool Pop(void** out);
    void RemoveAll(bool destroying);
};
struct Worker {
    Queue* queue;
    Node* volatile* hp0;
    Node* volatile* hp1;
    unsigned int retiredCount;
    Node* retired;

    void Push(void* const& body);
    bool Pop(void** out);
    void Retire(Node* node);
    void Scan();
    void Drain();
    void* Dispose(unsigned int flags);
};

static_assert(sizeof(Node) == 8 && offsetof(Node, body) == 4);
static_assert(sizeof(Core) == 0x20 && sizeof(Queue) == 0x40);
static_assert(offsetof(Queue, head) == 4 && offsetof(Queue, tail) == 8);
static_assert(offsetof(Queue, retireLimit) == 0xc && offsetof(Queue, hazards) == 0x10);
static_assert(offsetof(Queue, manager) == 0x14 && offsetof(Queue, lock) == 0x20);
static_assert(sizeof(Worker) == 0x14 && offsetof(Worker, hp0) == 4 && offsetof(Worker, hp1) == 8);
static_assert(offsetof(Worker, retiredCount) == 0xc && offsetof(Worker, retired) == 0x10);
}
