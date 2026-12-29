#pragma once
class NiNode;

namespace FnvPassTree {
// 005B5DA0 requests next frame. 00872B00 arms a separate one-shot capture.
extern bool requested;
extern bool armed;

// PC 011FA008. Keep the 0066B0D0 ordering local: other node assignment
// specializations in the port store the replacement before releasing.
struct Owner {
    NiNode* node;
    void Assign(NiNode* next);
    ~Owner();
};
static_assert(sizeof(Owner) == 4);
extern Owner tree;
}
