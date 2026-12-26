#include <cstring>
#include <new>
#include "fnv_win32_hk_stats.h"

namespace FnvHkStats {
// @fnv 0x00ddeff0
Node* Node::destroy(unsigned deleteFlags) {
    clearChildren();
    if (deleteFlags & 1)
        hkMemoryRouter::getInstance().heap().blockFree(this, sizeof(Node));
    return this;
}

// @fnv 0x00ddf680
void sum(Node* node, Names* strings) {
    if (!node || !node->children.getSize())
        return;
    auto& children = node->children;
    for (int i = 0; i < children.getSize(); ++i)
        sum(children.m_data[i], strings);
    if (node->values[0] != 0.0f) {
        Node* child = add(node, "self", static_cast<int>(node->values[0]),
                          static_cast<int>(node->values[1]), strings);
        // D10710 inserts at index zero immediately after popping the tail.
        // No growth is possible in this splice.
        if (children.m_data[children.getSize() - 1] == child) {
            std::memmove(children.m_data + 1, children.m_data, (children.getSize() - 1) * sizeof(Node*));
            children.m_data[0] = child;
        }
    }
    node->values[0] = node->values[1] = 0;
    for (int i = 0; i < children.getSize(); ++i) {
        node->values[0] += children.m_data[i]->values[0];
        node->values[1] += children.m_data[i]->values[1];
    }
}

// @fnv 0x00ddf970
void Collector::writeStatistics(int, int) {
    Nodes roots;
    makeTree(roots, nullptr);
    while (roots.getSize()) {
        if (Node* root = roots.m_data[roots.getSize() - 1])
            root->destroy(1);
        --roots.m_iElementCount;
    }
    releaseBuffer(roots);
}
}
