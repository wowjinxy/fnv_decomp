#include <cstring>
#include <new>
#include "fnv_win32_hk_stats.h"

namespace FnvHkStats {
// @fnv 0x00ddf740
void Collector::makeTree(Nodes& roots, Names* strings) {
    Node* top;
    if (roots.getSize() > 0) {
        top = roots.m_data[0];
        while (roots.getSize() > 1) {
            if (Node* excess = roots.m_data[roots.getSize() - 1])
                excess->destroy(1);
            --roots.m_iElementCount;
        }
    } else {
        void* storage = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node));
        top = storage ? ::new (storage) Node(nullptr, "/", 1) : nullptr;
        append(roots, top);
    }

    Nodes stack;
    append(stack, top);
    for (int off = 0; off < m14.m_iElementCount;) {
        Command rec;
        const char* start = m14.m_data + off;
        std::memcpy(&rec, start, sizeof(rec));
        const char* name = rec.len ? start + sizeof(rec) : nullptr;
        switch (rec.type) {
        case 'p':
            --stack.m_iElementCount;
            break;
        case 'P':
        case 'C': {
            Node* parent = stack.m_data[stack.getSize() - 1];
            Node* child = add(parent, name, rec.a, rec.b, strings);
            if (rec.type == 'P')
                append(stack, child);
            break;
        }
        default:
            releaseBuffer(stack);
            return;
        }
        off += rec.len + sizeof(rec);
    }
    sum(top, strings);
    releaseBuffer(stack);
}
}
