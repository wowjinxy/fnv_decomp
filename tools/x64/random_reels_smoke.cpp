// PC 007C56E0, 007C5760, 007C58F0. No menu construction or rendering.
#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include "bsrandom.h"
#include "bsrandom_decls.h"
#include "BSRandomRange.h"
#include "SlotMachineMenu.h"
#include "random_reels.inl"

using Slots = SlotMachineMenu;
static_assert(sizeof(Slots) == 0x158 && offsetof(Slots, symbols) == 0x2c);
static_assert(sizeof(Slots::symbols) == 28 * sizeof(int));
static_assert(offsetof(Slots, iTolerance) == 0xc8 && offsetof(Slots, valueCount) == 0xd0);
static_assert(offsetof(Slots, bChanged) == 0xd8 && offsetof(Slots, savedResults) == 0xdc);
static_assert(offsetof(Slots, currentResults) == 0xe8 && offsetof(Slots, reels) == 0xe8);

struct Spin { int left, middle, right; };

struct Image
{
    alignas(Slots) unsigned char bytes[sizeof(Slots)]{};
    Slots& menu() { return *reinterpret_cast<Slots*>(bytes); }

    void set(Spin spin)
    {
        menu().reels[0] = spin.left;
        menu().reels[1] = spin.middle;
        menu().reels[2] = spin.right;
    }
    void save()
    {
        std::memcpy(menu().savedResults, menu().reels, sizeof(menu().reels));
    }
    void check(const Image& expected, unsigned used)
    {
        assert(!std::memcmp(bytes, expected.bytes, sizeof(bytes)));
        assert(MersenneTwister::GetRandomGenerator()->mti == used);
    }
};

// Set untempered words in the real shared state; every bound is applied by BSCore.
static void words(std::initializer_list<unsigned> values)
{
    auto* rng = MersenneTwister::GetRandomGenerator();
    rng->mti = 0;
    std::memcpy(rng->mt, values.begin(), values.size() * sizeof(unsigned));
}

static void testSelection(Image& image)
{
    auto& menu = image.menu();
    auto spin = [&](Spin expected, int score, unsigned used) {
        auto after = image;
        after.save();
        after.set(expected);
        assert(menu.SelectSpinResults() == score);
        image.check(after, used);
    };
    image.set({7, 9, 11});
    // Bound = 2 * 7 - 1, exclusive. Distinguish the table from the draw indices.
    menu.symbols[0] = 6;
    menu.symbols[11] = 5;
    words({12, 13, 24, 0, 13, 26});
    spin({12, 6, 5}, 4, 3);
    spin({6, 6, 6}, 6, 6);
    menu.symbols[0] = 0;
    menu.symbols[11] = 11;

    // The first six words after seeding and twisting, reduced modulo 13.
    MersenneTwister::GetRandomGenerator()->BSRandom_Seed(5);
    spin({12, 7, 12}, 5, 3);
    spin({10, 12, 10}, 4, 6);

    // Zero count gives the PC's -1 bound. Use only in-table raw words here.
    menu.valueCount = 0;
    words({3, 2, 2});
    spin({3, 2, 2}, 1, 3);
    menu.valueCount = 7;
}

static void testScores(Image& image)
{
    const auto used = MersenneTwister::GetRandomGenerator()->mti;
    auto classify = [&](Spin spin, int score) {
        image.set(spin);
        const auto before = image;
        assert(image.menu().InterpretSpin() == score);
        image.check(before, used);
    };
    classify({1, 1, 1}, 0);
    classify({4, 4, 4}, 6);
    classify({12, 12, 12}, 6);
    classify({12, 12, 7}, 5);
    classify({6, 12, 6}, 4);
    classify({6, 6, 1}, 1);
    classify({2, 1, 2}, 1);
    classify({1, 8, 8}, 1);
}

static void testAdjustments(Image& image)
{
    auto& menu = image.menu();
    auto adjust = [&](int tolerance, int score, Spin initial, std::initializer_list<unsigned> draws,
                      Spin final, bool returned, bool changed = false) {
        words(draws);
        menu.iTolerance = tolerance;
        menu.bChanged = false;
        image.set(initial);
        auto after = image;
        after.menu().bChanged = changed;
        if (score == 0 && draws.size() > 1)
            after.save();
        after.set(final);
        assert(menu.AdjustReels(score) == returned);
        image.check(after, draws.size());
    };

    // With tolerance 8, the threshold is strictly above 70, not >= 70.
    adjust(8, 2, {12, 1, 3}, {170}, {12, 1, 3}, false);
    // Explicit case 2: preserve the wild, drawing the other two in reel order.
    // The prior spin score table classifies a single wild as 4, not 2.
    adjust(8, 2, {12, 1, 3}, {171, 8, 5}, {12, 2, 10}, true);
    adjust(8, 2, {1, 12, 3}, {71, 8, 5}, {2, 12, 10}, true);
    adjust(8, 2, {1, 3, 12}, {71, 8, 5}, {2, 10, 12}, true);
    adjust(8, 2, {1, 3, 7}, {71, 8, 5}, {2, 10, 7}, false);

    // Zero score spins again, saves the old reels, then tests a second threshold.
    adjust(8, 0, {1, 3, 5}, {71, 4, 4, 6, 70}, {4, 4, 6}, false);
    adjust(8, 0, {1, 3, 5}, {71, 4, 4, 6, 71}, {4, 4, 4}, true);
    adjust(8, 4, {12, 3, 6}, {71}, {12, 6, 6}, true);
    adjust(8, 5, {12, 9, 12}, {71}, {12, 9, 12}, false);
    // Below five, the PC sets the byte at +D8 but returns false.
    adjust(2, 5, {12, 8, 12}, {70}, {12, 8, 12}, false);
    adjust(2, 5, {12, 8, 12}, {71}, {13, 8, 13}, false, true);
    adjust(2, 6, {6, 6, 6}, {71}, {0, 0, 0}, false, true);
}

int main()
{
    Image image;
    auto& menu = image.menu();
    menu.valueCount = 7;
    menu.result = 0x1234;
    menu.funds = 0x7890;
    menu.m_lastTime = 0x5678;
    for (int i = 0; i < 28; ++i)
        menu.symbols[i] = i;
    testSelection(image);
    testScores(image);
    testAdjustments(image);
}
