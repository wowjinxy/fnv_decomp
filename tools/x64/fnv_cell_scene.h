#pragma once

#include "NiNode.h"
#include "NiPointer.h"
#include "NiFixedString.h"
#include <mutex>
#include <unordered_map>
#include <vector>

// CELL 00545cf0. Keep the tree independent of loading records and of the
// renderer. RootSlots reserves capacity for all attach calls. Repeated
// attaches reparent on Win32, so the number of occupied slots is smaller.
namespace FnvCellScene {
enum : unsigned { Terrain = 2, MultiBounds = 7, RootSlots = 11, Blocks = 4 };

// PC 00544ce0, 00545960. Resolve parent references only after releasing
// the cell's reference lock. An absent parent can be an adjacent-cell marker.
template<class Ref, class Node>
class Markers
{
    std::unordered_map<Ref*, NiPointer<Node>> nodes;
    std::vector<Ref*> order;
    std::vector<Ref*> children;
public:
    template<class Create>
    Node* Resolve(Ref* ref, Create create)
    {
        if (!ref)
            return nullptr;
        auto found = nodes.find(ref);
        if (found != nodes.end())
            return found->second.m_pObject;
        NiPointer<Node> owner(create(*ref));
        if (!owner.m_pObject)
            return nullptr;
        nodes.emplace(ref, owner);
        order.push_back(ref);
        return owner.m_pObject;
    }

    void DeferParent(Ref* ref) { children.push_back(ref); }

    template<class Parent, class Create>
    void Connect(Parent getParent, Create create)
    {
        // Retail uses AddHead and drains the list from the front.
        while (!children.empty())
        {
            auto* ref = children.back();
            children.pop_back();
            auto* child = Resolve(ref, create);
            auto* parent = Resolve(getParent(*ref), create);
            if (!child || !parent || child->m_pkParent)
                continue;
            NiNode* ancestor = parent;
            while (ancestor && ancestor != child)
                ancestor = ancestor->m_pkParent;
            if (!ancestor)
                parent->AttachChildInAvailableSlot(static_cast<NiAVObject*>(child), true);
        }
    }

    void AttachRoots(NiNode& parent)
    {
        for (auto* ref : order)
        {
            auto* node = nodes.at(ref).m_pObject;
            if (!node->m_pkParent)
                parent.AttachChildInAvailableSlot(static_cast<NiAVObject*>(node), true);
        }
    }
};

inline NiPointer<NiNode> NewBranch(unsigned capacity, bool hidden)
{
    NiPointer<NiNode> node(new NiNode(static_cast<unsigned short>(capacity)));
    node->NiAVObject_SetAlwaysDraw(true);
    node->m_uFlags |= 0x2000; // 005467c0: fixed bound, not inherited from children
    if (hidden)
        node->m_uFlags |= NiAVObject::APP_CULLED;
    return node;
}

struct Tree
{
    NiPointer<NiNode> root;
    NiPointer<NiNode> secondary[2];

    template<class MakeBlock>
    bool Create(unsigned hidden, MakeBlock makeBlock)
    {
        if (root.m_pObject)
            return true;
        auto parent = NewBranch(RootSlots, false);
        NiPointer<NiNode> split[2];
        for (unsigned slot = 0; slot <= 8; ++slot)
        {
            const auto count = slot == Terrain ? Blocks : slot == 1 ? 2u : 0u;
            auto child = NewBranch(count, slot != 4 && (hidden & (1u << slot)));
            if (slot == 1)
            {
                child->m_uFlags |= 0x200000; // 005468b0
                for (unsigned i = 0; i < 2; ++i)
                {
                    split[i] = NewBranch(0, (hidden & (1u << (9 + i))) != 0);
                    child->AttachChildInAvailableSlot(static_cast<NiAVObject*>(split[i].m_pObject), true);
                }
            }
            else if (slot == Terrain)
            {
                for (unsigned q = 0; q < Blocks; ++q)
                {
                    NiPointer<NiNode> block(makeBlock(q));
                    if (!block.m_pObject)
                        return false;
                    child->AttachChildInAvailableSlot(static_cast<NiAVObject*>(block.m_pObject), true);
                }
            }
            auto* object = static_cast<NiAVObject*>(child.m_pObject);
            parent->AttachChildInAvailableSlot(object, true);
            // The two pairs at 005464f5/650b and 005465a3/65b9 deliberately
            // reuse the previous child. They are not separate allocations.
            if (slot >= 7)
                parent->AttachChildInAvailableSlot(object, true);
        }
        secondary[0] = split[0];
        secondary[1] = split[1];
        root = parent;
        return true;
    }
};

inline std::recursive_mutex& PortalLock()
{
    static std::recursive_mutex lock;
    return lock;
}

// The world owns one reference in its ObjectPointer. Each loaded exterior
// holds another. An interior passes no shared slot and owns the only copy.
template<class Graph>
Graph* AcquireGraph(Graph*& cell, void** shared)
{
    const std::lock_guard<std::recursive_mutex> guard(PortalLock());
    if (cell)
        return cell;
    auto* graph = shared ? static_cast<Graph*>(*shared) : nullptr;
    if (!graph)
    {
        graph = new Graph();
        if (shared)
        {
            graph->IncRefCount();
            *shared = graph;
        }
    }
    graph->IncRefCount();
    cell = graph;
    return graph;
}

inline NiNode* EnsurePortalRoot(NiPointer<NiNode>& slot)
{
    const std::lock_guard<std::recursive_mutex> guard(PortalLock());
    if (!slot.m_pObject)
    {
        NiPointer<NiNode> node(new NiNode(0));
        node->SetName(NiFixedString("Shared Portal Geometry"));
        slot = node;
    }
    return slot.m_pObject;
}

template<class T>
void ReleaseGraph(T*& slot)
{
    const std::lock_guard<std::recursive_mutex> guard(PortalLock());
    auto* graph = static_cast<NiRefObject*>(slot);
    slot = nullptr;
    if (graph)
        graph->DecRefCount();
}
} // namespace FnvCellScene
