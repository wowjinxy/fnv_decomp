#pragma once
#include <cstddef>

// 010CD664: scalar deletion, then the D1DBB0 leaf visitor. The +0x20
// payload belongs to the tree client; traversal never owns it.
struct AabbQ {
    hkVector4 m_kMinimumCorner;
    hkVector4 m_kMaximumCorner;
    __forceinline void operator=(const AabbQ& o) {
        m_kMinimumCorner.m_vComponents = o.m_kMinimumCorner.m_vComponents;
        m_kMaximumCorner.m_vComponents = o.m_kMaximumCorner.m_vComponents;
    }
};
struct TreeNode {
    AabbQ m_kBounds;
    int m_children[2];
    unsigned int m_flags;
    __forceinline unsigned int isLeaf() const { return m_flags & 0x80000000; }
};
static_assert(sizeof(TreeNode) == 48 && offsetof(TreeNode, m_children) == 0x20);
static_assert(offsetof(TreeNode, m_flags) == 0x28);
struct AabbTree;
struct ClosestCollector {
    virtual ~ClosestCollector() = default;
    virtual float processLeaf(const TreeNode* leaf) = 0;
};
void __cdecl hkVector4_ProcessEntries_00d1dbb0(AabbTree*, const hkVector4&, ClosestCollector*);
