#pragma once

// @fnv 0x00e10760
// Shared by D0B64C and E0FD30. Keep the inclusive bounds, middle pivot,
// equal-key swaps and left-recursive / right-iterative partition order.
template<class T, class Less>
void __cdecl fnvHkSortPointers(T** items, int low, int high, Less less) {
    for (;;) {
        int i = low, j = high;
        T* pivot = items[(low + high) >> 1];
        do {
            while (less(items[i], pivot)) ++i;
            while (less(pivot, items[j])) --j;
            if (i <= j) {
                if (i != j) {
                    T* old = items[j];
                    items[j] = items[i];
                    items[i] = old;
                }
                ++i;
                --j;
            }
        } while (i <= j);
        if (low < j)
            fnvHkSortPointers(items, low, j, less);
        if (i >= high)
            return;
        low = i;
    }
}
