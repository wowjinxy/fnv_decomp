#include "fnv_win32_hk_tracer.h"
#include "hkArray.h"

// @fnv 0x00da2bd0
int FnvHkTrace::Tree::insert(const unsigned* trace, int depth) {
    if (!count) {
        if (!(capacity & 0x3fffffff))
            hkArrayUtil::_reserve(*allocator, this, 1, sizeof(Node));
        nodes[0] = {0, -1, -1, -1};
        count = 1;
    }
    int parent = 0;
    for (int i = depth - 1; i >= 0; --i) {
        const unsigned address = trace[i];
        int child = nodes[parent].child;
        while (child > 0 && nodes[child].address != address)
            child = nodes[child].sibling;
        if (child <= 0) {
            if (count == (capacity & 0x3fffffff))
                hkArrayUtil::_reserveMore(*allocator, this, sizeof(Node));
            child = count++;
            nodes[child] = {address, parent, -1, nodes[parent].child};
            nodes[parent].child = child;
        }
        parent = child;
    }
    return parent;
}
