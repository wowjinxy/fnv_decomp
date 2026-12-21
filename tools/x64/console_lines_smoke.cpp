// Isolated console lists: no ConsoleManager, font wrapping or renderer.
#if !defined(_M_IX86) || defined(NDEBUG)
#error Requires Win32 and enabled assertions
#endif
#include <cassert>
#include <climits>
#include <cstring>
#include "fnv_native_allocator.h"
#include "ConsoleManager.h"
#include "console_strings.inl"
#include "ConsoleLines.inl"

namespace {
using List = NiTList_BSStringT_char___;
using String = BSStringT<char>;

void CheckEmpty(List& list)
{
    assert(!list.m_pkHead && !list.m_pkTail && list.LineCount() == 0);
    assert(!list.DereferenceIfNotNull(nullptr));
}

void CheckLists()
{
    List output{}, history{};
    CheckEmpty(output);
    CheckEmpty(history);
    String source("first");
    output.AppendOutput(source);
    history.AssignString(source);
    auto* first = output.m_pkHead;
    assert(first == output.m_pkTail && !first->m_pkNext && !first->m_pkPrev);
    assert(FnvMemory::Size(first) >= 0x10);
    assert(first->m_element.String() != source.String());
    assert(history.m_pkHead->m_element.String() != first->m_element.String());
    source = "next";
    output.AppendOutput(source);
    history.AssignString(source);
    assert(output.LineCount() == 2 && history.LineCount() == 2);
    assert(output.m_pkHead == first && first->m_pkNext == output.m_pkTail);
    assert(output.m_pkTail->m_pkPrev == first && !output.m_pkTail->m_pkNext);
    assert(history.m_pkTail->m_pkPrev == history.m_pkHead && !history.m_pkHead->m_pkPrev);
    assert(!strcmp(history.AddEight(history.m_pkHead).String(), "next"));
    assert(!strcmp(history.AddEight(history.m_pkTail).String(), "first"));
    assert(&output.AddEight(first) == &first->m_element);
    assert(output.DereferenceIfNotNull(first) == output.m_pkTail);
    assert(!output.DereferenceIfNotNull(output.m_pkTail));
    auto* buffer = first->m_element.pString;
    {
        // A non-elided return copy can reuse the just-freed node allocation.
        String removed = output.PopFront();
        assert(!strcmp(removed.String(), "first"));
    }
    assert(!FnvMemory::Size(first) && !FnvMemory::Size(buffer));
    assert(output.LineCount() == 1 && output.m_pkHead == output.m_pkTail && !output.m_pkHead->m_pkPrev);
    assert(!strcmp(output.PopFront().String(), "next"));
    CheckEmpty(output);
    assert(!strcmp(history.PopFront().String(), "next"));
    assert(!strcmp(history.PopFront().String(), "first"));
    CheckEmpty(history);
    output.AppendOutput(String());
    assert(output.LineCount() == 1 && !output.PopFront().String());
    CheckEmpty(output);
    output.AppendOutput(String("first"));
    output.AppendOutput(source);
    auto* head = output.m_pkHead;
    auto* tail = output.m_pkTail;
    auto* left = head->m_element.pString;
    auto* right = tail->m_element.pString;
    output.RemoveAll();
    CheckEmpty(output);
    assert(!FnvMemory::Size(head) && !FnvMemory::Size(tail));
    assert(!FnvMemory::Size(left) && !FnvMemory::Size(right));
    output.RemoveAll();
    CheckEmpty(output);
}
}

int main()
{
    assert(FnvMemory::Initialize());
    CheckLists();
    ConsoleStringNode* node;
    char* text;
    {
        List history{};
        history.AssignString(String("cleanup"));
        node = history.m_pkHead;
        text = node->m_element.pString;
        assert(FnvMemory::Size(node) && FnvMemory::Size(text));
    }
    assert(!FnvMemory::Size(node) && !FnvMemory::Size(text));
}
