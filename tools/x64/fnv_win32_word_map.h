#pragma once

// Borrowed Win32 view at B57EA0. These callers store a pointer in a
// one-word slot, with the table's own virtual hash and allocation policy.
struct FnvWordMap
{
    struct Node { Node* next; unsigned key; void* value; };

    virtual void Reserved0() = 0;
    virtual unsigned BucketIndex(unsigned key) = 0;
    virtual bool EqualKey(unsigned key, unsigned stored) = 0;
    virtual void Initialize(Node*, unsigned key, void* value) = 0;
    virtual void Reserved4() = 0;
    virtual Node* AllocateNode() = 0;
    unsigned size;
    Node** buckets;
    unsigned elementCount;

    // 00B57EA0: on replacement only the payload changes.
    void InsertOrUpdate(unsigned key, void* value)
    {
        unsigned bucket = BucketIndex(key);
        for (Node* entry = buckets[bucket]; entry; entry = entry->next) {
            if (EqualKey(key, entry->key)) {
                entry->value = value;
                return;
            }
        }
        Node* entry = AllocateNode();
        Initialize(entry, key, value);
        entry->next = buckets[bucket];
        buckets[bucket] = entry;
        ++elementCount;
    }
};
static_assert(sizeof(FnvWordMap) == 16);
static_assert(sizeof(FnvWordMap::Node) == 12);
