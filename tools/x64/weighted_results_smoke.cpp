// PC 00822650. Only selection and the BSCore draw are under test here.
#include <cassert>
#include <climits>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include "bsrandom.h"
#include "bsrandom_decls.h"
#include "BSRandomRange.h"
#include "BSSimpleArray.h"
#include "weighted_results.inl"

using Picker = WeightedResultList<const char*>;
using Paths = BSSimpleArray<const char*>;
static_assert(sizeof(Picker) == 0x24 && offsetof(Picker, results) == 0);
static_assert(offsetof(Picker, weights) == 0x10 && offsetof(Picker, totalWeight) == 0x20);
static_assert(sizeof(Paths) == 0x10 && offsetof(Paths, pBuffer) == 4 && offsetof(Paths, iSize) == 8);

// Test-only lifetimes: neither array owns its backing storage. Never let a
// change to the picker silently start using untested allocation paths.
template<class T> WeightedResultList<T>::WeightedResultList() : totalWeight(0) {}
template<class T> WeightedResultList<T>::~WeightedResultList() = default;
template<class T, unsigned N> BSSimpleArray<T, N>::BSSimpleArray()
    : pBuffer(nullptr), iSize(0), SimpleArrayStorage(0) {}
template<class T, unsigned N> BSSimpleArray<T, N>::~BSSimpleArray() = default;
template<class T, unsigned N> T* BSSimpleArray<T, N>::_Allocate(unsigned) { std::abort(); }
template<class T, unsigned N> void BSSimpleArray<T, N>::_Deallocate(T*) { std::abort(); }
template<class T, unsigned N> T* BSSimpleArray<T, N>::_Reallocate(T*, unsigned) { std::abort(); }

int main()
{
    Picker list;
    auto& rng = *MersenneTwister::GetRandomGenerator();
    rng.BSRandom_Seed(73);
    const auto before = rng;
    assert(list.FindFirstItemExceedingRemaining() == nullptr);
    assert(!std::memcmp(&before, &rng, sizeof(rng)));

    const char* paths[] = {"a", "skip", "b", "c"};
    unsigned weights[4]{};
    list.results.pBuffer = paths;
    list.weights.pBuffer = weights;
    list.results.SimpleArrayStorage = list.weights.SimpleArrayStorage = 4;
    list.results.iSize = list.weights.iSize = 4;
    assert(list.FindFirstItemExceedingRemaining() == nullptr);
    assert(!std::memcmp(&before, &rng, sizeof(rng)));

    // Supply raw words, not precomputed draw results. Check that only the
    // shared generator changes and exactly one word is consumed per nonzero bound.
    auto check = [&](unsigned word, const char* expected) {
        rng.mti = 0;
        rng.mt[0] = word;
        unsigned char image[sizeof(list)];
        std::memcpy(image, &list, sizeof(list));
        assert(list.FindFirstItemExceedingRemaining() == expected);
        assert(rng.mti == 1);
        assert(!std::memcmp(image, &list, sizeof(list)));
    };

    weights[0] = 2;
    weights[2] = 3;
    weights[3] = 1;
    list.totalWeight = 6;
    check(0, paths[0]);
    check(1, paths[0]);
    check(2, paths[2]); // Equality falls through, skipping zero weight.
    check(4, paths[2]);
    check(5, paths[3]);
    check(8, paths[2]); // Reduced modulo six by BSCore.
    paths[2] = nullptr;
    check(2, nullptr);
    list.results.iSize = 3;
    check(5, nullptr); // Results count, not weights size or capacity, bounds the walk.
    list.results.iSize = 0;
    check(0, nullptr); // Roll precedes even the first size check.

    list.results.iSize = list.weights.iSize = 2;
    weights[0] = 1;
    weights[1] = 0x80000000u;
    list.totalWeight = 0x80000001u;
    check(0x80000000u, paths[1]); // Signed comparison would select the first result.
    check(0x80000001u, paths[0]);
    weights[0] = 0x80000000u;
    weights[1] = 1;
    check(0, paths[0]);
    check(0x80000000u, paths[1]);

    list.results.iSize = list.weights.iSize = 1;
    list.totalWeight = weights[0] = 0x7fff;
    check(0xffff, nullptr); // Masked draw equals total; there is no fallback result.
    list.totalWeight = weights[0] = UINT_MAX;
    check(UINT_MAX - 1, paths[0]);
    check(UINT_MAX, nullptr);
}
