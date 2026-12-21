#pragma once

#include "BSSimpleList.h"
#include <malloc.h>

// 007653F0. The hacking comparator draws a new sign on every comparison;
// the order and number of comparisons are observable, even for equal words.
template<class T> void BSSimpleList<T>::ShellSort(T* items, int (__cdecl* compare)(T, T), int count)
{
    int gap = 1;
    while (gap <= (count - 1) / 9)
        gap = 3 * gap + 1;
    for (; gap > 0; gap /= 3)
    {
        for (int i = gap; i < count; ++i)
        {
            int j = i;
            T item = items[i];
            while (j >= gap && compare(item, items[j - gap]) < 0)
            {
                items[j] = items[j - gap];
                j -= gap;
            }
            items[j] = item;
        }
    }
}

// 00726C60 ignores empty items.
template<class T> void BSSimpleList<T>::SetItem(const T& item)
{
    if (item)
        m_item = item;
}

// 007A8790. The PC fallback keeps the cursor at the end after the first pass.
template<class T> void BSSimpleList<T>::BubbleSort(int (__cdecl* compare)(T, T))
{
    BSSimpleList* current = this;
    BSSimpleList* previous = nullptr;
    unsigned int iterations = ItemsInList();
    bool swapped = true;
    while (iterations && swapped)
    {
        swapped = false;
        while (current)
        {
            if (previous)
            {
                T right = current->GetItem();
                T left = previous->GetItem();
                if (compare(left, right) > 0)
                {
                    current->SetItem(left);
                    previous->SetItem(right);
                    swapped = true;
                }
            }
            previous = current;
            current = current->GetNext();
        }
        --iterations;
    }
}

// 0083FD60. Sort borrowed pointers; replace only the links beyond the head.
template<class T> void BSSimpleList<T>::Sort(int (__cdecl* compare)(T, T))
{
    int count = static_cast<int>(ItemsInList());
    T* items = static_cast<T*>(_alloca(sizeof(T) * (count + 1u)));
    if (!items)
    {
        BubbleSort(compare);
        return;
    }

    BSSimpleList* current = this;
    for (int i = 0; i < count; ++i, current = current->m_pkNext)
        items[i] = current->m_item;
    ShellSort(items, compare, count);
    RemoveAll();

    current = this;
    BSSimpleList* previous = nullptr;
    for (int i = 0; i < count; ++i)
    {
        if (i > 0)
            current = new BSSimpleList(items[i]);
        else
        {
            current->m_item = items[i];
            current->m_pkNext = nullptr;
        }
        if (previous)
            previous->m_pkNext = current;
        previous = current;
    }
}
