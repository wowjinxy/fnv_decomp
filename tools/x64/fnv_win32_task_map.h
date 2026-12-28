#pragma once
#include "fnv_win32_task_queue.h"
#include "fnv_win32_map_worker.h"

// PC map operations for a single unsigned word key and an owning task.
// Keys are passed directly; nodes use the low bit of next as a deletion mark.
namespace FnvTaskMap {
using FnvTaskQueue::Ptr;

struct Node {
    unsigned key;
    union {
        Ptr value;
        Node* retiredNext;
    };
    volatile unsigned next;
    Node(unsigned key, const Ptr& task);
    ~Node() { if (value.p) FnvTaskReference::Release(value.p); }
};

// PC 0044CC10 / 004499C0. The key outlives the node removed by Take.
struct Iterator {
    virtual ~Iterator() = default;
    unsigned index = 0;
    unsigned key = 0;
    unsigned char flags = 0;
    bool Started() const { return (flags & 1) != 0; }
    bool Finished() const { return (flags & 2) != 0; }
};
static_assert(sizeof(Iterator) == 16 && offsetof(Iterator, index) == 4);
static_assert(offsetof(Iterator, key) == 8 && offsetof(Iterator, flags) == 12);

struct MapPrefix {
    virtual ~MapPrefix() = default;
    virtual void* CreateInterface(unsigned index) = 0;
    virtual bool GetAt(unsigned key, Ptr& out) = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual bool GetAtAlt(unsigned key, Ptr& out) = 0;
    virtual unsigned Bucket(unsigned key) = 0;
    virtual void DeleteKey(unsigned key) = 0;
    virtual unsigned CopyKey(unsigned key) = 0;
    virtual void CopyKeyDirect(unsigned key, unsigned& out) = 0;
    virtual bool AtLeast(unsigned candidate, unsigned key) const = 0;
    virtual bool Equal(unsigned candidate, unsigned key) const = 0;
    virtual void IncrementCount() = 0;
    virtual void DecrementCount() = 0;

    Node** hazards;
    unsigned numBuckets;
    volatile unsigned* buckets;
    unsigned retireLimit;
    FnvThreadInterface::Manager* manager;
    unsigned count, word1C;
};
struct Map : MapPrefix {
    RecursiveSpinLock lock;
    void* AllocateWorker(unsigned index);
    bool Lookup(unsigned key, Ptr& out);
    bool LookupUnlocked(unsigned key, Ptr& out);
    bool RemoveKey(unsigned key);
    bool Take(Iterator& it, unsigned& key, Ptr& task, bool switchBuckets);
    bool RemoveValue(unsigned index, const Ptr& task);
    bool Insert(unsigned key, const Ptr& task, bool replace);
    bool InsertAtBucket(unsigned index, unsigned key, const Ptr& task, bool replace);
    void DeleteNode(Node* node);
    void RemoveAll(bool destroying);
};
struct Worker : FnvMapWorkerStorage<Map, Node> {
    using FnvMapWorkerStorage<Map, Node>::FnvMapWorkerStorage;
    static Node* Decode(unsigned link) { return reinterpret_cast<Node*>(link & ~1u); }
    bool Get(unsigned key, Ptr& out);
    bool GetAtBucket(unsigned index, unsigned key, Ptr& out);
    bool Insert(unsigned key, const Ptr& task, bool replace);
    bool InsertAtBucket(unsigned index, unsigned key, const Ptr& task, bool replace);
    bool Find(unsigned index, unsigned key);
    bool First(unsigned index, unsigned& key, Ptr& task);
    bool Next(unsigned index, unsigned& key, Ptr& task);
    bool Mark();
    bool Unlink();
    bool RemoveKey(unsigned key);
    bool RemoveKeyAtBucket(unsigned index, unsigned key);
    bool FindValue(unsigned index, const Ptr& task);
    bool RemoveValue(unsigned index, const Ptr& task);
    void Clear();
    void Retire(Node* node);
    void Scan();
    void Drain();
    void* Dispose(unsigned flags);
};
static_assert(sizeof(Node) == 12 && offsetof(Node, value) == 4 && offsetof(Node, next) == 8);
static_assert(sizeof(Map) == 0x40 && offsetof(Map, lock) == 0x20);
static_assert(offsetof(Map, hazards) == 4 && offsetof(Map, buckets) == 0xc);
static_assert(offsetof(Map, retireLimit) == 0x10 && offsetof(Map, manager) == 0x14);
static_assert(sizeof(Worker) == 0x24 && offsetof(Worker, previous) == 0x10);
static_assert(offsetof(Worker, current) == 0x14 && offsetof(Worker, next) == 0x18);
static_assert(offsetof(Worker, retired) == 0x1c && offsetof(Worker, retiredCount) == 0x20);
}
