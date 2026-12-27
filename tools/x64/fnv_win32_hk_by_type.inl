#include "fnv_win32_hk_by_type.h"
#include "fnv_win32_hk_sort.h"
#include "fnv_win32_hk_string_map.h"
#include "fnv_win32_hk_monitor_indent.h"
#include "fnv_win32_hk_text.h"
#include <new>

namespace FnvHkStats {
static_assert(offsetof(hkMemoryRouter, m_temp)==0x0c && offsetof(hkMemoryRouter, m_heap)==0x10);
static_assert(offsetof(Node, parent)==0x48 && offsetof(Node, name)==0x4c);
static void addSamples(Node& total, const Node& sample) {
    for (int i = 0; i < 8; ++i) {
        total.values[i] += sample.values[i];
        total.counts[i] += sample.counts[i];
    }
}

static Node& rowForName(hkArrayBase<Node>& rows, const char* name) {
    for (int i = rows.getSize()-1; i >= 0; --i)
        if (!hkString_strCmp(name, rows.m_data[i].name))
            return rows.m_data[i];
    auto& alloc = hkMemoryRouter::getInstance().debug();
    const int cap = rows.getCapacity();
    const int next = rows.getSize() + 1;
    if (next > cap)
        hkArrayUtil::_reserve(alloc, &rows, next >= cap*2 ? next : cap*2, sizeof(Node));
    return *::new (&rows.m_data[rows.m_iElementCount++]) Node(nullptr, name, 0);
}

// @fnv 0x00e0f880
static void buildByName(const Node* node, FnvHkStringMap& map) {
    const char* name = node->name;
    auto* item = reinterpret_cast<ByType*>(map.getOrDefault(name, 0));
    if (!item) {
        void* mem = hkMemoryRouter::getInstance().debug().blockAlloc(sizeof(ByType));
        item = ::new (mem) ByType;
        item->total.name = name;
        map.insert(name, reinterpret_cast<int>(item));
    }
    addSamples(item->total, *node);
    for (int i = 0; i < node->children.getSize(); ++i) {
        const Node* child = node->children.m_data[i];
        buildByName(child, map);
        addSamples(rowForName(item->children, child->name), *child);
    }
    if (node->parent)
        addSamples(rowForName(item->parents, node->parent->name), *node->parent);
}

static void releaseRows(hkArrayBase<Node>& rows) {
    auto& alloc = hkMemoryRouter::getInstance().debug();
    for (int i = 0; i < rows.getSize(); ++i)
        rows.m_data[i].clearChildren();
    rows.m_iElementCount = 0;
    if (!(rows.m_iCapacityState & 0x80000000u))
        alloc.bufFree(rows.m_data, rows.getCapacity() * sizeof(Node));
    rows.m_data = nullptr;
    rows.m_iCapacityState = 0x80000000u;
}

// @fnv 0x00e10930
static void releaseByType(ByType* item) {
    releaseRows(item->children);
    releaseRows(item->parents);
    item->total.clearChildren();
}

// @fnv 0x00e0bfe0
static void printRow(hkOstream* os, float maximum, const Node& row) {
    int count = 0;
    for (unsigned short n : row.counts)
        if (n > count)
            count = n;
    char line[200];
    if (maximum > 0.0f)
        hkString_snprintf(line, 200, "%s (%i) %4.1f%%", row.name, count, row.values[1] * 100.0 / maximum);
    else
        hkString_snprintf(line, 200, "%s (%i)", row.name, count);
    ::hkOstream_printf(os, "%-34s%s", line, "\t\t\t");
    for (int i = 0; i < 8; ++i)
        if (row.counts[i])
            ::hkOstream_printf(os, "% 12.3f: ", double(row.values[i]));
    ::hkOstream_printf(os, "\n");
}

// @fnv 0x00e0fc50
void __cdecl printByType(hkOstream* os, const Node* root, float threshold) {
    hkArrayBase<ByType*> list;
    FnvHkStringMap map;
    map.init(0);
    buildByName(root, map);
    auto& temp = hkMemoryRouter::getInstance().temp();
    if (map.count > list.getCapacity())
        hkArrayUtil::_reserve(temp, &list, map.count, sizeof(ByType*));
    char valid;
    for (int i = map.first(); *map.valid(&valid, i); i = map.next(i))
        list.m_data[list.m_iElementCount++] = reinterpret_cast<ByType*>(map.valueAt(i));
    if (list.getSize() > 1)
        fnvHkSortPointers(list.m_data, 0, list.getSize()-1, lessBySize);
    map.release();
    // The root itself is included, even with no children.
    const float maximum = list.m_data[list.getSize()-1]->total.values[1];
    ::hkOstream_printf(os, "\n\n");
    ::hkOstream_printf(os, "************************************\n");
    ::hkOstream_printf(os, "********** Per Type Times    *******\n");
    ::hkOstream_printf(os, "************************************\n");
    const double cutoff = double(maximum) * threshold;
    for (int i = list.getSize()-1; i >= 0; --i) {
        auto* item = list.m_data[i];
        if (item->total.values[1] > cutoff) {
            ::hkOstream_printf(os, "\n");
            ::hkOstream_printf(os, "************************************\n\n");
            for (int j = 0; j < item->parents.getSize(); ++j) {
                ::hkOstream_printf(os, "\t\t");
                printRow(os, 0.0f, item->parents.m_data[j]);
            }
            printRow(os, maximum, item->total);
            for (int j = 0; j < item->children.getSize(); ++j) {
                ::hkOstream_printf(os, "\t\t");
                printRow(os, 0.0f, item->children.m_data[j]);
            }
        }
        releaseByType(item);
        hkMemoryRouter::getInstance().debug().blockFree(item, sizeof(ByType));
    }
    auto& alloc = hkMemoryRouter::getInstance().temp();
    list.m_iElementCount = 0;
    if (!(list.m_iCapacityState & 0x80000000u))
        alloc.bufFree(list.m_data, list.getCapacity()*sizeof(ByType*));
}
}
