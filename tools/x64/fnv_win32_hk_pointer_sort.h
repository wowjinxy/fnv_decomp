#pragma once

// Both callbacks return the address of their one-byte result. DD6EA0
// compares unsigned values at two addresses; DD70F0 compares the addresses.
unsigned char* __cdecl LessThan(unsigned char*, const unsigned*, const unsigned*);
unsigned char* __cdecl CompareLessThan(unsigned char*, unsigned, unsigned);

namespace FnvHkSort {
struct Address {
    template<class T> static unsigned key(T* p) { return reinterpret_cast<unsigned>(p); }
    static constexpr auto compare = &CompareLessThan;
};
struct Snapshot {
    static const unsigned* key(const unsigned* p) { return p; }
    static constexpr auto compare = &LessThan;
};

// PC DD7D00: partition around the middle pointer, recurse on the
// left range and continue on the right. Keep each array's element type.
template<class Order, class T, class Compare>
void partition(T** items, int low, int high, Compare less) {
    while (low < high) {
        int i = low, j = high;
        T* pivot = items[(low + high) >> 1];
        unsigned char left, right;
        do {
            while (*less(&left, Order::key(items[i]), Order::key(pivot))) ++i;
            while (*less(&right, Order::key(pivot), Order::key(items[j]))) --j;
            if (j >= i) {
                if (i != j) {
                    auto* swap = items[j];
                    items[j] = items[i];
                    items[i] = swap;
                }
                ++i;
                --j;
            }
        } while (i <= j);
        if (low < j) partition<Order>(items, low, j, less);
        low = i;
    }
}

template<class Order, class T>
void sort(T** items, int count) {
    if (count > 1) partition<Order>(items, 0, count - 1, Order::compare);
}
}
