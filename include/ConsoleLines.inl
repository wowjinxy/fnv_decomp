#pragma once
#include "ConsoleManager.h"

// Definitions for the console's two BSString lists, owned by one unit.
static_assert(sizeof(void*) != 4 || sizeof(ConsoleStringNode) == 0x10);
static_assert(offsetof(ConsoleStringNode, m_pkNext) == 0);
static_assert(offsetof(ConsoleStringNode, m_pkPrev) == sizeof(void*));
static_assert(offsetof(ConsoleStringNode, m_element) == 2 * sizeof(void*));

// DFALL uses a concrete allocation node. Its NiTListItem base owns the
// string lifetime (0071E230 / 0071E270); the derived type adds no storage.
class ConsoleAllocNode : public ConsoleStringNode
{
  public:
    ConsoleAllocNode();
    ~ConsoleAllocNode();
};
static_assert(sizeof(ConsoleAllocNode) == sizeof(ConsoleStringNode));

// @fnv 0x0071e1e0
ConsoleAllocNode::ConsoleAllocNode() = default;

// @fnv 0x0071e250
ConsoleAllocNode::~ConsoleAllocNode() = default;

// @fnv 0x0071e120
ConsoleStringNode* DFALL_NiTListItem_BSStringT_char_____::Allocate()
{
    // The PC allocator uses ordinary new (00401000). The node owns its
    // BSString at +8, initialized by the generated constructor.
    return new ConsoleAllocNode;
}

// @fnv 0x0071e1a0
void DFALL_NiTListItem_BSStringT_char_____::Deallocate(ConsoleStringNode* node)
{
    // 0071E200: destroy the owning node then release its allocation.
    delete static_cast<ConsoleAllocNode*>(node);
}

// @fnv 0x0071e0d0
template <> ConsoleStringNode* ConsoleStringList::NewItem()
{
    return m_kItemCount.Allocate();
}

// @fnv 0x0071e0f0
template <> void ConsoleStringList::DeleteItem(ConsoleStringNode* node)
{
    node->m_element = static_cast<const char*>(nullptr);
    m_kItemCount.Deallocate(node);
}

// @fnv 0x0049fa20
template <> void ConsoleStringList::AddNodeHead(ConsoleStringNode* node)
{
    node->m_pkPrev = nullptr;
    node->m_pkNext = m_pkHead;
    if (m_pkHead)
        m_pkHead->m_pkPrev = node;
    else
        m_pkTail = node;
    m_pkHead = node;
    ++m_kItemCount.m_uiCount;
}

// @fnv 0x00559a70
template <> void ConsoleStringList::AddNodeTail(ConsoleStringNode* node)
{
    node->m_pkNext = nullptr;
    node->m_pkPrev = m_pkTail;
    if (m_pkTail)
        m_pkTail->m_pkNext = node;
    else
        m_pkHead = node;
    m_pkTail = node;
    ++m_kItemCount.m_uiCount;
}

// History stores the newest command first. Output appends at the other end.
// @fnv 0x0071df20
template <> void ConsoleStringList::AssignString(const BSStringT<char>& command)
{
    ConsoleStringNode* node = NewItem();
    node->m_element = command;
    AddNodeHead(node);
}

// @fnv 0x0071df60
void NiTList_BSStringT_char___::AppendOutput(const BSStringT<char>& line)
{
    ConsoleStringNode* node = NewItem();
    node->m_element = line;
    AddNodeTail(node);
}

// @fnv 0x0071dfa0
template <> BSStringT<char> ConsoleStringList::PopFront()
{
    // Both callers require a nonempty list. Copy before clearing the node.
    ConsoleStringNode* node = m_pkHead;
    m_pkHead = node->m_pkNext;
    if (m_pkHead)
        m_pkHead->m_pkPrev = nullptr;
    else
        m_pkTail = nullptr;
    BSStringT<char> value(node->m_element);
    DeleteItem(node);
    --m_kItemCount.m_uiCount;
    return value;
}

// @fnv 0x0071dec0
NiTPointerListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___::
    ~NiTPointerListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___()
{
    RemoveAll();
}

// @fnv 0x007b52d0
template <> void* ConsoleStringList::DereferenceIfNotNull(void* position)
{
    return position ? static_cast<ConsoleStringNode*>(position)->m_pkNext : nullptr;
}

// @fnv 0x006317a0
template <> BSStringT<char>& ConsoleStringList::AddEight(void* position)
{
    return static_cast<ConsoleStringNode*>(position)->m_element;
}

// @fnv 0x0044ddc0
int NiTList_BSStringT_char___::LineCount() const
{
    // 0071D2A2 compares this value to the history limit as signed.
    return static_cast<int>(m_kItemCount.m_uiCount);
}
