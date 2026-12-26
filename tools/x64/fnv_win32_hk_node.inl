#include "fnv_win32_hk_stats.h"

namespace FnvHkStats {
// @fnv 0x00e0d000
Node::Node(Node* owner, const char* label, int kind)
    : parent(owner), name(label), flags(0), type(kind) {
    if (owner)
        append(owner->children, this);
    for (int i = 0; i < 8; ++i) {
        values[i] = 0;
        counts[i] = 0;
    }
    time = 0;
}

// @fnv 0x00e0d0a0
void Node::clearChildren() {
    for (int i = 0; i < children.getSize(); ++i) {
        if (Node* child = children.m_data[i])
            child->destroy(1);
    }
    releaseBuffer(children);
}
}
