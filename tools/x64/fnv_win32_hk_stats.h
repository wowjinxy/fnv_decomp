#pragma once
#include <cstddef>
#include "hkArray.h"
#include "hkMemoryRouter.h"
#include "hkMemoryAllocator.h"
#include "fnv_win32_hk_string_calls.h"
#include "fnv_win32_hk_tagged.h"
#include "hkStatisticsCollector.h"
#include "fnv_win32_hk_seen.h"

namespace FnvHkStats {
struct Name {
    unsigned tagged;
    const char* text() const { return FnvHkTagged::read(&tagged); }
    void init(const char* s) { FnvHkTagged::construct(&tagged, s); }
    void copy(const Name& s) { init(s.text()); }
    void release() { FnvHkTagged::release(&tagged); }
};
using Names = hkArrayBase<Name>;
struct Node;
using Nodes = hkArrayBase<Node*>;

struct Node {
    float values[8];
    unsigned short counts[8];
    Nodes children;
    unsigned reserved;
    double time;
    Node* parent;
    const char* name;
    unsigned flags;
    int type;

    Node(Node* owner, const char* label, int kind);
    void clearChildren();
    Node* destroy(unsigned deleteFlags);
};
static_assert(sizeof(Node) == 0x58 && offsetof(Node, counts) == 0x20 &&
              offsetof(Node, children) == 0x30 && offsetof(Node, time) == 0x40 &&
              offsetof(Node, parent) == 0x48 && offsetof(Node, name) == 0x4c &&
              offsetof(Node, flags) == 0x50 && offsetof(Node, type) == 0x54);
static_assert(sizeof(Name) == 4 && sizeof(Names) == 12 && sizeof(Nodes) == 12);

inline void append(Nodes& a, Node* node) {
    auto& heap = hkMemoryRouter::getInstance().heap();
    if (a.getSize() == a.getCapacity())
        hkArrayUtil::_reserveMore(heap, &a, sizeof(node));
    a.m_data[a.m_iElementCount++] = node;
}
inline void releaseBuffer(Nodes& a) {
    auto& heap = hkMemoryRouter::getInstance().heap();
    a.m_iElementCount = 0;
    if (!(a.m_iCapacityState & 0x80000000u))
        heap.bufFree(a.m_data, a.getCapacity() * sizeof(Node*));
    a.m_data = nullptr;
    a.m_iCapacityState = 0x80000000u;
}
Node* add(Node* parent, const char* name, int value, int allocated, Names* strings);
void sum(Node* node, Names* strings);

struct Command {
    unsigned char type, len;
    unsigned short a, b;
};
static_assert(sizeof(Command) == 6);
struct Commands {
    char* m_data;
    int m_iElementCount;
    int m_iCapacityState;
    int getCapacity() const { return m_iCapacityState & 0x3fffffff; }
    void setData(const void*, int size) {
        auto& heap = hkMemoryRouter::getInstance().heap();
        if (getCapacity() < size) {
            int doubled = 2 * getCapacity();
            hkArrayUtil::_reserve(heap, this, size < doubled ? doubled : size, 1);
        }
        m_iElementCount = size;
    }
};
// 010D8040: the stream is followed by a separate visited-object map.
struct Collector : hkStatisticsCollector {
    Commands m14;
    Seen seen;
    Collector(const hkVtableClassRegistry*, int capacity);
    ~Collector() override;
    void addReferencedObject(const char*, const void*, int) override;
    void addObject(const hkClass*, const char*, const void*, int) override;
    void AddMemoryChunk(int, const char*, const void*, int, int) override;
    void beginObject(const char*) override;
    void endObject() override;
    void startObject(const char*, const void*, int);
    void finishObject();
    void clearStream();
    void beginWalk(int);
    void endWalk();
    bool room() const { return m14.getCapacity() > m14.m_iElementCount + 0x46; }
    void hkStreamStatisticsCollector_setDataByCopying(const void* buffer, int length, hkBool endianSwap);
    void makeTree(Nodes& roots, Names* strings);
    void writeStatistics(int outstream, int reportLevel);
};
static_assert(offsetof(Collector, m14) == 0x14 && sizeof(Commands) == 12 &&
              offsetof(Collector, seen) == 0x20 && sizeof(Collector) == 0x2c);
}
