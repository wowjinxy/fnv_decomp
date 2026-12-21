// PC 00591A40: use the shared BSCore generator, not a scripted picker.
#include <cassert>
#include <climits>
#include <cstddef>
#include <cstring>
#include <vector>
#include "bsrandom.h"
#include "bsrandom_decls.h"
#include "BGSMusicType.h"
#include "BSSimpleListReads.inl"
#include "FormComponentString.h"
#include "music_tracks.inl"

using Track = BGSMusicType::MusicTrack;
using Node = BSSimpleList<Track*>;
static_assert(sizeof(BGSMusicType) == 0x34 && offsetof(BGSMusicType, cSoundFile) == 0x1c);
static_assert(offsetof(BGSMusicType, pMusicFileList) == 0x28 && offsetof(BGSMusicType, iLastSelection) == 0x30);
static_assert(sizeof(Node) == 8 && offsetof(Node, m_item) == 0 && offsetof(Node, m_pkNext) == 4);
static_assert(sizeof(Track) == 260 && offsetof(Track, m_acTrackName) == 0);
static_assert(sizeof(MersenneTwister) == 0x9cc);

static void checkRanges(MersenneTwister& rng)
{
    rng.BSRandom_Seed(123);
    const auto seeded = rng;
    assert(GetRandomNumberInRange(-4, -4) == unsigned(-4));
    assert(!std::memcmp(&seeded, &rng, sizeof(rng)));

    // Use known untempered words to distinguish mask, modulo and unsigned wrap.
    rng.mti = 0;
    rng.mt[0] = 11;
    rng.mt[1] = 12;
    rng.mt[2] = 0xffff;
    rng.mt[3] = UINT_MAX;
    rng.mt[4] = UINT_MAX;
    rng.mt[5] = UINT_MAX;
    assert(GetRandomNumberInRange(3, 9) == 8);
    assert(GetRandomNumberInRange(-3, 3) == unsigned(-3));
    assert(GetRandomNumberInRange(4, 4 + 0x7fff) == 4 + 0x7fff);
    assert(GetRandomNumberInRange(INT_MIN, INT_MAX) == INT_MAX);
    assert(GetRandomNumberInRange(10, 6) == 13);
    assert(GetRandomNumberInRange(1, 0) == 0);
    assert(rng.mti == 6);
}

// Borrow field images; neither the record nor its links own fixture storage.
template<class T> struct Storage
{
    alignas(T) unsigned char bytes[sizeof(T)]{};
    T* get() { return reinterpret_cast<T*>(bytes); }
};

struct Fixture
{
    Storage<BGSMusicType> form;
    Storage<Node> tail[3];
    Storage<Track> tracks[4];
    char path[32] = "default.mp3";

    void check(const char* expected, unsigned nextSelection, unsigned nextDraw)
    {
        auto snapshot = *this;
        snapshot.form.get()->iLastSelection = nextSelection;
        assert(form.get()->GetRandomEntry() == expected);
        assert(form.get()->iLastSelection == nextSelection);
        assert(!std::memcmp(this, &snapshot, sizeof(snapshot)));
        assert(MersenneTwister::GetRandomGenerator()->mti == nextDraw);
    }
};

int main()
{
    auto& rng = *MersenneTwister::GetRandomGenerator();
    checkRanges(rng);
    Fixture f;
    auto& music = *f.form.get();
    auto& head = music.pMusicFileList;
    auto* a = f.tracks[0].get();
    auto* b = f.tracks[1].get();
    auto* c = f.tracks[2].get();
    auto* d = f.tracks[3].get();
    for (int i = 0; i != 4; ++i)
        f.tracks[i].get()->m_acTrackName[0] = char('A' + i);

    music.fAttenuation = -4.5f;
    music.iLastSelection = 17;
    const char* empty = FormComponentString(nullptr);
    assert(empty && !*empty);
    f.check(empty, 17, 6);
    music.cSoundFile.pString = f.path;
    f.check(f.path, 17, 6);
    f.path[0] = '\0';
    f.check(f.path, 17, 6);
    f.path[0] = 'd';
    head.m_item = a;
    f.check(a->m_acTrackName, 17, 6);
    head.m_pkNext = f.tail[0].get();
    head.m_item = nullptr;
    head.m_pkNext->m_item = b;
    f.check(nullptr, 17, 6); // One live track still returns the raw head.

    // Linked but entirely empty: bound zero doesn't advance the generator.
    head.m_pkNext->m_item = nullptr;
    f.check(f.path, 0, 6);
    f.check(f.path, 1, 6);

    head.m_item = a;
    head.m_pkNext->m_item = b;
    head.m_pkNext->m_pkNext = f.tail[1].get();
    f.tail[1].get()->m_item = c;
    f.tail[1].get()->m_pkNext = f.tail[2].get();
    f.tail[2].get()->m_item = d;
    rng.mti = 0;
    rng.mt[0] = 4;
    rng.mt[1] = 0;
    rng.mt[2] = 3;
    rng.mt[3] = 3;
    f.check(a->m_acTrackName, 0, 1); // Exclusive upper bound wraps.
    f.check(b->m_acTrackName, 1, 2); // Repeating zero selects one.
    f.check(d->m_acTrackName, 3, 3);
    f.check(a->m_acTrackName, 0, 4); // Repeating any nonzero selects zero.

    // Count ignores null items, traversal does not. Commit even a failed pick.
    head.m_pkNext->m_item = nullptr;
    rng.mt[4] = 4;
    rng.mt[5] = 2;
    rng.mt[6] = 1;
    f.check(f.path, 1, 5);
    f.check(c->m_acTrackName, 2, 6);
    music.cSoundFile.pString = nullptr;
    f.check(empty, 1, 7);

    // Cross a full state refill using the actual seed and bounded draw paths.
    head.m_pkNext->m_item = b;
    rng.BSRandom_Seed(47);
    auto reference = rng;
    for (unsigned i = 0; i != 625; ++i)
    {
        unsigned index = reference.GetRandomUInt(4);
        if (index == music.iLastSelection)
            index = index ? 0 : 1;
        f.check(f.tracks[index].get()->m_acTrackName, index, reference.mti);
    }
    assert(!std::memcmp(&reference, &rng, sizeof(rng)));

    // The 0x7fff mask can return count itself, walking past the last link.
    std::vector<Storage<Node>> links(0x7fff - 1);
    Node* node = &head;
    for (auto& link : links)
    {
        node->m_pkNext = link.get();
        node = node->m_pkNext;
        node->m_item = a;
    }
    const auto before = links;
    music.cSoundFile.pString = f.path;
    rng.mti = 0;
    rng.mt[0] = 0xffff;
    rng.mt[1] = 0xffff;
    f.check(f.path, 0x7fff, 1);
    f.check(a->m_acTrackName, 0, 2);
    assert(!std::memcmp(links.data(), before.data(), links.size() * sizeof(links[0])));
}
