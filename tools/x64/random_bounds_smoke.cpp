// Win32 BSCore and the menu/script consumers share one native generator.
#include <cassert>
#include <climits>
#include <cstdarg>
#include <cstring>
#include <initializer_list>
#include <thread>
#include "Script.h"
#include "ScriptConsole.h"
#include "bsrandom.h"
#include "bsrandom_decls.h"
#include "BSRandomRange.h"
#include "BSSimpleListReads.inl"
#include "BSSimpleListSort.inl"
#include "fnv_native_allocator.h"

// The PC discards the old tail before building its replacement. Check the
// events themselves: a recycled address need not mean the link was retained.
using Link = BSSimpleList<char*>;
namespace Links
{
static Link* old[12];
static unsigned count, freed, allocated;
static bool watching;

void begin(Link& head)
{
    count = freed = allocated = 0;
    for (auto* p = head.GetNext(); p; p = p->GetNext())
    {
        assert(count < 12);
        old[count++] = p;
    }
    watching = true;
}
void end(bool rebuilt)
{
    watching = false;
    assert(freed == count && allocated == (rebuilt ? count : 0));
}
void Free(void* p) noexcept
{
    if (watching && p)
    {
        assert(freed < count && p == old[freed]);
        ++freed;
    }
    FnvMemory::Free(p);
}
void* Allocate(size_t size) noexcept
{
    if (watching)
    {
        assert(freed == count && size == sizeof(Link));
        ++allocated;
    }
    return FnvMemory::Allocate(size);
}
}

#define FnvMemory Links
#include "fnv_native_global_new.cpp"
#undef FnvMemory

// Record the vararg at the console boundary; the script flag and getter are real.
static unsigned logged;
static double loggedPercent;
static void __cdecl Interface_PrintLine(const char* format, ...)
{
    assert(!std::strcmp(format, "GetRandomPercent >> %0.2f"));
    va_list args;
    va_start(args, format);
    loggedPercent = va_arg(args, double);
    va_end(args);
    ++logged;
}

#include "random_bounds.inl"

static bool accepts(unsigned similarity, int ahead)
{
    bool accepted;
#include "hacking_gate.inl"
    return accepted;
}

// Supply untempered words; the production methods apply all masks and bounds.
static void words(std::initializer_list<unsigned> values)
{
    auto* rng = MersenneTwister::GetRandomGenerator();
    rng->mti = 0;
    std::memcpy(rng->mt, values.begin(), values.size() * sizeof(unsigned));
}

static void testBounds(MersenneTwister& rng)
{
    rng.BSRandom_Seed(5);
    const auto before = rng;
    assert(RandomUnsignedInt(0) == 0);
    assert(!std::memcmp(&before, &rng, sizeof(rng)));

    words({UINT_MAX, 42, 39, 100, 199, 0xffff, UINT_MAX, UINT_MAX});
    assert(RandomUnsignedInt(1) == 0);
    assert(RandomUnsignedInt(2) == 0);
    assert(RandomUnsignedInt(10) == 9);
    assert(RandomUnsignedInt(100) == 0);
    assert(RandomUnsignedInt(100) == 99);
    assert(RandomUnsignedInt(0x7fff) == 0x7fff);
    assert(RandomUnsignedInt(UINT_MAX) == UINT_MAX);
    assert(RandomUnsignedInt(0x80000001u) == 0x7ffffffeu);
    assert(rng.mti == 8);
}

static void testCallers(MersenneTwister& rng)
{
    char first[] = "left", second[] = "right";
    int (__cdecl *compare)(char*, char*) = &Random_GetSign;
    words({2, 3, 24, 25, 29, 100, 299});
    assert(compare(first, second) == -1);
    assert(compare(first, second) == 1);
    assert(!std::strcmp(first, "left") && !std::strcmp(second, "right"));
    assert(accepts(1, 0) && rng.mti == 2); // Short-circuit on a shared letter.
    assert(accepts(0, 5));
    assert(!accepts(0, 5)); // Equality is rejected.
    assert(accepts(0, -1)); // Unsigned comparison at PC 007683FA.

    double percent = -1;
    assert(!IsScriptDebuggingEnabled());
    assert(Script::EvaluateRandomPercentage(nullptr, nullptr, nullptr, percent));
    assert(percent == 0 && logged == 0);
    g_scriptConsoleOutput = true;
    std::thread([] {
        assert(!IsScriptDebuggingEnabled());
        g_scriptConsoleOutput = true;
        assert(IsScriptDebuggingEnabled());
        g_scriptConsoleOutput = false;
    }).join();
    assert(IsScriptDebuggingEnabled());
    unsigned offset = 0x12345678;
    assert(Script::GetRandomPercent(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, percent, offset));
    assert(offset == 0x12345678);
    assert(percent == 99 && logged == 1 && loggedPercent == percent);
    g_scriptConsoleOutput = false;
    assert(rng.mti == 7);
}

static void testFloatDraws(MersenneTwister& rng)
{
    words({0, 0x80000000u, UINT_MAX, 0x80000000u, 0x80000100u, 0});
    assert(RandomFloat0To1() == 0.0f);
    assert(RandomFloat0To1() == 0.5f);
    assert(RandomFloat0To1() == 1.0f); // Rounded to float after scaling by 2^-32.
    assert(RandomBoolean(0.5f));
    assert(!RandomBoolean(0.5f));
    assert(RandomBoolean(0.0f));
    assert(rng.mti == 6);

    // Cross a full refill, comparing each mixed call with one raw BSCore word.
    rng.BSRandom_Seed(73);
    auto reference = rng;
    for (unsigned i = 0; i != 210; ++i)
    {
        assert(RandomUnsignedInt(100) == reference.GetRandomUInt() % 100);
        assert(RandomUnsignedInt(0) == 0);
        assert(RandomFloat0To1() == float(reference.GetRandomUInt() / 4294967296.0));
        assert(RandomUnsignedInt(10) == reference.GetRandomUInt() % 10);
    }
    assert(!std::memcmp(&reference, &rng, sizeof(rng)));
}

static const char* expectedPairs;
static int __cdecl observe(char* item, char* other)
{
    assert(expectedPairs[0] == *item && expectedPairs[1] == *other);
    expectedPairs += 2;
    return Random_GetSign(item, other);
}

static void testShuffle(const char* order, const char* pairs)
{
    char entries[][8] = {"Apple", "Bread", "Crate", "Dance", "Early",
                         "Flame", "Green", "House", "Intro", "Jewel"};
    char original[sizeof(entries)];
    std::memcpy(original, entries, sizeof(entries));
    const unsigned count = std::strlen(order);
    auto* rng = MersenneTwister::GetRandomGenerator();
    for (bool trace : {false, true})
    {
        struct Guarded
        {
            unsigned before = 0xabcdef01;
            FUN_007687b0_shell list;
            unsigned after = 0x98765432;
        };
        static_assert(sizeof(Guarded) == 16);
        {
            Guarded data;
            auto& list = data.list;
            for (unsigned i = count; i > 0; --i)
            {
                char* entry = entries[i - 1];
                list.AddHead(entry);
            }
            rng->mti = 0;
            for (unsigned i = 0; i < 32; ++i)
                rng->mt[i] = 0x9e3779b9u >> i;
            Links::begin(list);
            if (trace)
            {
                expectedPairs = pairs;
                list.Sort(observe);
                assert(!*expectedPairs);
            }
            else
                list.HackingMenu_WordList_Shuffle();
            Links::end(true);
            assert(rng->mti * 2 == std::strlen(pairs));
            assert(data.before == 0xabcdef01 && data.after == 0x98765432);
            assert(list.ItemsInList() == count && list.IsEmpty() == !count);
            Link* p = &list;
            for (unsigned i = 0; i < count; ++i)
            {
                assert(p && p->GetItem() == entries[order[i] - 'A']);
                p = p->GetNext();
            }
            assert(count ? !p : !list.GetNext());
            Links::begin(list);
        } // The production destructor releases every rebuilt link, not its word.
        Links::end(false);
        assert(!std::memcmp(original, entries, sizeof(entries)));
    }
}

static void testBubbleSort()
{
    // PC 007A8790 does not reset its cursor for another pass.
    char a[] = "A", b[] = "B", c[] = "C";
    Link list;
    char* entry = c;
    list.AddHead(entry);
    entry = b;
    list.AddHead(entry);
    entry = a;
    list.AddHead(entry);
    list.SetItem(nullptr);
    assert(list.GetItem() == a);
    Link* middle = list.GetNext();
    Link* last = middle->GetNext();
    words({1, 1, 1});
    expectedPairs = "ABAC";
    list.BubbleSort(observe);
    assert(!*expectedPairs && MersenneTwister::GetRandomGenerator()->mti == 2);
    assert(list.GetNext() == middle && middle->GetNext() == last && !last->GetNext());
    assert(list.GetItem() == b && middle->GetItem() == c && last->GetItem() == a);
}

int main()
{
    auto& rng = *MersenneTwister::GetRandomGenerator();
    testBounds(rng);
    testCallers(rng);
    testFloatDraws(rng);
    // 007653F0, LSB-first signs of 0x9e3779b9. Each pair records the
    // insertion candidate then the earlier element, not the reverse.
    testShuffle("", "");
    testShuffle("A", "");
    testShuffle("CABDEGIFH", "BACBCADBEDFEGFGEHFIHIFIG"); // Gap 1.
    testShuffle("FAEGDBCIHJ", "EAFBGCHDIEJB" "FAGADGEDEGEABDCBHCIHICJH"); // Gaps 4, 1.
    testBubbleSort();
}
