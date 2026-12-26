#include <new>
#include "fnv_win32_hk_stats.h"

namespace FnvHkStats {
// @fnv 0x00ddf070
Node* add(Node* parent, const char* name, int value, int allocated, Names* strings) {
    if (!allocated)
        allocated = value;
    if (!name)
        name = "?";
    Node* node = nullptr;
    for (int i = 0; parent && i < parent->children.getSize(); ++i) {
        auto* child = parent->children.m_data[i];
        if (!hkString_strCmp(child->name, name)) {
            node = child;
            break;
        }
    }
    if (!node) {
        if (strings) {
            Name temporary;
            temporary.init(name);
            auto& heap = hkMemoryRouter::getInstance().heap();
            if (strings->getSize() == strings->getCapacity())
                hkArrayUtil::_reserveMore(heap, strings, sizeof(Name));
            Name* dest = strings->m_data + strings->getSize();
            if (dest)
                (::new (dest) Name)->copy(temporary);
            ++strings->m_iElementCount;
            temporary.release();
            name = dest->text();
        }
        void* storage = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node));
        node = storage ? ::new (storage) Node(parent, name, 1) : nullptr;
    }
    ++node->counts[0];
    ++node->counts[1];
    node->values[0] = static_cast<float>(static_cast<double>(value) + node->values[0]);
    node->values[1] = static_cast<float>(static_cast<double>(allocated) + node->values[1]);
    return node;
}
}
