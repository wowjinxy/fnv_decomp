#pragma once
#include "fnv_win32_hk_stats.h"
#include "fnv_win32_hk_text.h"

namespace FnvHkStats {
struct SummaryOptions {
    int width, column, indent, depthStep;
    bool partial;
    Node* selected;
    char closed, expanded;
    bool tabs;
};
static_assert(sizeof(SummaryOptions)==28 && offsetof(SummaryOptions, partial)==16 &&
              offsetof(SummaryOptions, selected)==20 && offsetof(SummaryOptions, tabs)==26);
static_assert(offsetof(Node, values)==0 && offsetof(Node, counts)==32 &&
              offsetof(Node, children)==48 && offsetof(Node, name)==76);
void __cdecl showFrame(Node*, int, int, hkOstream*, SummaryOptions*);
void __cdecl mergeTrees(Node*, const Node*, int, int, float);
void __cdecl sumChildren(Node* sum, const Node* tree);
void __cdecl writeTree(hkOstream* stream, const Node* node, int depth, float factor);
}
