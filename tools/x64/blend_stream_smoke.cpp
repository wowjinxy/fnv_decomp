// Isolated payload test, not a game-link substitute. NiStream, link IDs,
// ownership and byte transfers come from the native Gamebryo providers.
#ifdef NDEBUG
#error This test requires assertions
#endif
#include <cassert>
#include <algorithm>
#include <cfloat>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <vector>
#define FNV64_NIPOINTER_INLINE_BODIES
#define FNV64_NITARRAY_INLINE_BODIES
#include "NiStream.h"
#include "fnv_native_tes_array.inl"
#include "niblendinterpolator_types_NiBlendInterpolator.h"
#include "niblendinterpolator_types_NiBlendInterpolator__InterpArrayItem.h"
#include "fnv_native_binary_stream.inl"
#include "fnv_native_stream_bytes.h"
#include "NiAccumItem.h"
#include "NiBlendAccumTransformInterpolator.h"
#include "blend_stream_bodies.inl"

using Item = NiBlendInterpolator__InterpArrayItem;
static_assert(sizeof(Item) == 24 && sizeof(NiBlendInterpolator) == 48);
static_assert(sizeof(NiBlendAccumTransformInterpolator) == 88);

#include "fnv_win32_interpolator.inl"

#include "NiBlendFloatInterpolator.h"
#include "NiBlendBoolInterpolator.h"
#include "NiBlendPoint3Interpolator.h"
#include "NiBlendQuaternionInterpolator.h"
#include "BSRotAccumTransfInterpolator.h"
#include "NiBlendColorInterpolator.h"
#include "NiBlendTransformInterpolator.h"
#include "fnv_native_allocator.h"
#include "niblendinterpolator_types_NiCloningProcess.h"
#include "archive_clone_map_test.h"
#include "fnv_win32_tread_storage.h"
#include "fnv_win32_tread_track.h"
#include "fnv_native_animation_tracks.inl"
#include "fnv_win32_float_key.h"
#include "blend_key_bodies.inl"
#include "NiBSplineData.h"
#include "NiBSplineCompFloatInterpolator.h"
#include "NiBSplineCompPoint3Interpolator.h"
#include "NiBSplineCompColorInterpolator.h"
#include "NiBSplineCompTransformInterpolator.h"
NiObject* __cdecl NiBSplineTransformInterpolator_CreateObject();
NiObject* __cdecl NiBSplineCompTransformInterpolator_CreateObject();
NiObject* __cdecl NiBSplineColorInterpolator_CreateObject();
NiObject* __cdecl NiBSplineCompColorInterpolator_CreateObject();
NiObject* __cdecl NiBSplinePoint3Interpolator_CreateObject();
NiObject* __cdecl NiBSplineCompPoint3Interpolator_CreateObject();
NiObject* __cdecl NiBSplineFloatInterpolator_CreateObject();
NiObject* __cdecl NiBSplineCompFloatInterpolator_CreateObject();
#include "spline_basis_bodies.inl"
#include "color_data_bodies.inl"
#include "fnv_win32_key_ranges.h"

NiObject* __cdecl NiBSplineData_CreateObject();

NiObject* __cdecl CreateTreadTrack();

// Only the sample provider is synthetic. Keep phase and delta distinct.
struct TreadSample final : BSTreadTransfInterpolator
{
    TreadSample() { fCurrLerp = 7.f; }
    float time = -1.f;
    bool success = true, writeRotation = false;
    bool IsTransformValueSupported() const override { return true; }
    bool UpdateTransform(float t, NiObjectNET*, NiQuatTransform& out) override
    {
        time = t;
        if (writeRotation)
        {
            out.m_kRotate = out.qy = 0.f;
            out.qz = 3.f;
            out.qw = 4.f;
        }
        return success;
    }
};
NiObject* __cdecl BSBlendTreadTransfInterpolator_CreateObject();

NiObject* __cdecl CreateNiBlendFloatInterpolator();
NiObject* __cdecl NiBlendBoolInterpolator_CreateObject();
NiObject* __cdecl NiBlendPoint3Interpolator_CreateObject();
NiObject* __cdecl NiBlendQuaternionInterpolator_CreateObject();
NiObject* __cdecl CreateBlendColorInterpolator();
NiObject* __cdecl NiBlendTransformInterpolator_CreateObject();

NiFile* NiFile::GetFile(const char*, OpenMode, unsigned) { std::abort(); }
// The full link still lacks CloningProcess(0x101). Supply two isolated
// map pools here, but dispatch the actual MakeClone and ProcessClone slots.
#include "archive_processed_map_test.h"

NiObject* NiObject::Clone()
{
    CloneTestTable destinations;
    TrackProcessed processed;
    CloningProcess context{&destinations};
    auto* table = static_cast<TrackProcessMap*>(&processed);
    std::memcpy(&context.m_pProcessMap, &table, sizeof(table));
    auto* copy = MakeClone(context);
    ProcessClone(context);
    assert(destinations.assigned == 1 && destinations.entries[0].m_val == copy);
    assert(processed.bucket == &processed.processed && processed.processed.m_key == this && processed.processed.m_val);
    return copy;
}
NiObject* __cdecl NiBlendAccumTransformInterpolator_CreateObject();

struct PayloadBlend final : NiBlendInterpolator
{
    using NiBlendInterpolator::NiBlendInterpolator;
    bool InterpolatorIsCorrectType(NiInterpolator*) override { std::abort(); }
};

struct TestTimeLink : NiObject {
    unsigned short m_uiObjectFlags = 0;
    float m_fFrequency = 0, m_fPhase = 0, m_fLoKeyTime = 0, m_fHiKeyTime = 0;
    float m_fStartTime = 0, m_fLastTime = 0;
    NiObject* m_pkTarget = nullptr;
    NiPointer<TestTimeLink> m_spNext;
    bool save = true;
    virtual void Start(float);
    virtual bool CanSaveController() const { return save; }
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void LoadBinary(NiStream&) override;
};
struct TestInterpLink : TestTimeLink { void LoadBinary(NiStream&) override; };
struct TestSingleLink : TestInterpLink {
    NiPointer<NiInterpolator> m_spInterpolator;
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void LoadBinary(NiStream&) override;
};
struct TestTransformLink : TestSingleLink {
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
};
#include "controller_read_bodies.inl"

// Exercise the production transform operations with a controlled time source
// and a local-only scene target. Real quaternion math, interpolators and tracks.
struct TestNode {
    struct Local { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; } m_kLocal;
};
struct PlaybackTime { float fTime; };
struct TestPlayback {
    unsigned m_uiObjectFlags = 0;
    float m_fScaledTime = 0;
    NiObjectNET* m_pkTarget = nullptr;
    NiPointer<NiInterpolator> m_spInterpolator;
    bool skip = false;
    int advances = 0;
    bool DontDoUpdate(float time) { ++advances; m_fScaledTime = time * 2; return skip; }
    void Update(PlaybackTime&);
    NiInterpolator* GetInterpolatorAtIndex(unsigned short);
    void SetInterpolatorForTarget(NiInterpolator*, unsigned short);
    bool ControlsTransform(NiInterpolator*, unsigned short) const;
    NiBlendInterpolator* GetBlendInterpolator(unsigned short, bool, bool, float, unsigned char);
};
constexpr float NiInterpController_INVALID_TIME = -FLT_MAX;
#include "transform_playback.inl"

struct ReplacementSample final : NiInterpolator {
    TestPlayback& owner;
    NiObjectNET* observed = nullptr;
    NiObjectNET* next = nullptr;
    NiInterpolator* replacement = nullptr;
    float time = 0;
    bool active = true;
    explicit ReplacementSample(TestPlayback& c) : owner(c) {}
    bool AlwaysUpdate() const override {
        if (replacement) owner.m_spInterpolator = replacement;
        return true;
    }
    bool UpdateTransform(float t, NiObjectNET* target, NiQuatTransform& out) override {
        assert(out.m_kTranslate == -FLT_MAX && out.qy == -FLT_MAX && out.m_fScale == -FLT_MAX);
        time = t;
        observed = target;
        if (next) owner.m_pkTarget = next;
        out.m_fScale = -4;
        out.m_kRotate = 0; // Missing X: do not write rotation.
        return active;
    }
};
void checkPlayback()
{
    TestNode a, b;
    auto* first = reinterpret_cast<NiObjectNET*>(&a);
    auto* second = reinterpret_cast<NiObjectNET*>(&b);
    auto& local = a.m_kLocal;
    local.m_Translate.x = 3; local.m_Translate.y = 6; local.m_Translate.z = 9;
    local.m_fScale = -2;
    NiQuaternion(0, 1, 0, 0).ToRotationMatrix(local.m_Rotate);
    b.m_kLocal = local;
    TestPlayback c;
    c.m_pkTarget = first;
    NiPointer<NiInterpolator> pose(c.GetInterpolatorAtIndex(7));
    assert(c.ControlsTransform(pose.m_pObject, 7));
    auto& value = static_cast<NiTransformInterpolator*>(pose.m_pObject)->m_kTransformValue;
    assert(value.m_kTranslate == 3 && value.y == 6 && value.z == 9 && value.m_fScale == -2);
    assert(value.m_kRotate == 0 && std::fabs(value.qy) == 1 && value.qz == 0 && value.qw == 0);
    local.m_fScale = -3;
    local.m_Translate.x = 12;
    c.SetInterpolatorForTarget(pose.m_pObject, 99);
    assert(value.m_kTranslate == 12 && value.m_fScale == -3);
    for (bool accum : {false, true}) {
        NiPointer<NiBlendInterpolator> blend(c.GetBlendInterpolator(9, true, accum, .25f, 3));
        assert(blend->GetRTTI() == (accum ? &NiBlendAccumTransformInterpolator::ms_RTTI
                                         : &NiBlendTransformInterpolator::ms_RTTI));
        assert(blend->m_ucArraySize == 3 && (blend->m_uFlags & 1) && blend->m_fWeightThreshold == .25f);
    }

    PlaybackTime now{5};
    c.m_spInterpolator = pose;
    c.m_pkTarget = second;
    c.skip = true;
    c.Update(now);
    assert(b.m_kLocal.m_fScale == -2 && b.m_kLocal.m_Translate.x == 3);
    c.skip = false;
    NiQuaternion(1, 0, 0, 0).ToRotationMatrix(b.m_kLocal.m_Rotate);
    c.Update(now);
    assert(b.m_kLocal.m_fScale == 3 && b.m_kLocal.m_Translate.x == 12);
    assert(b.m_kLocal.m_Rotate.m_pEntry[1][1] == -1 && pose->m_fLastTime == 10);

    NiPointer<ReplacementSample> old(new ReplacementSample(c)), sample(new ReplacementSample(c));
    old->replacement = sample.m_pObject;
    c.m_spInterpolator = old.m_pObject;
    c.skip = true;
    sample->next = first;
    c.Update(now);
    assert(!old->observed && sample->observed == second && sample->time == 10);
    assert(local.m_fScale == 4 && b.m_kLocal.m_fScale == 3 && local.m_Rotate.m_pEntry[1][1] == -1);
    assert(local.m_Translate.y == 6 && c.advances == 3);
    c.m_uiObjectFlags = 0x20;
    local.m_fScale = 7;
    sample->active = false;
    c.Update(now);
    assert(sample->time == -FLT_MAX && c.advances == 3 && local.m_fScale == 7);
    c.m_spInterpolator = nullptr;
    c.Update(now);
    assert(c.advances == 3 && local.m_fScale == 7);
    std::puts("Win32 transform playback: pose, blend, timing, replacement and retarget passed");
}

namespace {
using Accumulated = NiBlendAccumTransformInterpolator;

using Bytes = std::vector<unsigned char>;
template<class T> void put(Bytes& bytes, T value)
{
    const auto* src = reinterpret_cast<const unsigned char*>(&value);
    bytes.insert(bytes.end(), src, src + sizeof(value));
}

struct Payload final : NiBinaryStream
{
    Bytes bytes;
    unsigned limit;
    unsigned pairedFloats = 0;
    Payload(const Bytes& record, bool write, unsigned length)
        : bytes(record), limit(length)
    {
        if (write)
            std::memset(bytes.data(), 0xcd, bytes.size());
        bytes.push_back(0xa5);
        m_pfnRead = [](NiBinaryStream* io, void* dst, unsigned n, unsigned* width, unsigned count) {
            auto& p = *static_cast<Payload*>(io);
            unsigned size = p.available(n, width, count);
            std::memcpy(dst, p.bytes.data() + p.GetPosition(), size);
            return size;
        };
        m_pfnWrite = [](NiBinaryStream* io, const void* src, unsigned n, unsigned* width, unsigned count) {
            auto& p = *static_cast<Payload*>(io);
            unsigned size = p.available(n, width, count);
            std::memcpy(p.bytes.data() + p.GetPosition(), src, size);
            return size;
        };
    }
    unsigned available(unsigned n, unsigned* width, unsigned count)
    {
        assert(count == 1 && width && (*width == 1 || *width == 2 || *width == 4));
        if (n == 8 && *width == 4) ++pairedFloats;
        assert(GetPosition() <= limit && n % *width == 0);
        return (std::min)(n, limit - GetPosition());
    }
};

unsigned transfer(NiStream& stream, NiObject& object, const Bytes& record, bool write, unsigned length,
              bool shortScalar = false)
{
    Payload payload(record, write, length);
    auto& port = write ? stream.m_pkOstr : stream.m_pkIstr;
    port = &payload;
    bool failed = false;
    try
    {
        if (write)
            object.SaveBinary(stream);
        else
            object.LoadBinary(stream);
    }
    catch (const std::runtime_error&) { failed = true; }
    port = nullptr;
    assert(failed == (length < record.size() && !shortScalar));
    assert(payload.GetPosition() == length && payload.bytes.back() == 0xa5);
    if (write)
        assert(std::memcmp(payload.bytes.data(), record.data(), length) == 0);
    return payload.pairedFloats;
}

template<class Read, class Write>
void checkTrackIO(unsigned slot, unsigned stride, unsigned stored, Read read, Write save, bool rotation)
{
    using namespace FnvKeys;
    NiStream stream;
    for (unsigned count : {1u, 2u})
    {
        assert(registry.registered[slot] && registry.sizes[slot] == stride);
        auto alloc = reinterpret_cast<decltype(&FnvPositionIO::Allocate<A27760Data>)>(registry.functions[FnvKeys::Allocate][slot]);
        auto copy = reinterpret_cast<decltype(&FnvPositionIO::Copy<A27760Data>)>(registry.functions[FnvKeys::Copy][slot]);
        auto release = reinterpret_cast<decltype(&NiStepPosKey_DeleteArray)>(registry.functions[Delete][slot]);
        Bytes bytes;
        for (unsigned i = 0; i < stored * count / 4; ++i)
            put(bytes, i * .25f - 1.f);
        Payload input(bytes, false, count * stored), output(bytes, true, count * stored);
        stream.m_pkIstr = &input;
        auto* track = read(stream, count);
        auto* data = reinterpret_cast<unsigned char*>(track);
        assert(input.GetPosition() == count * stored && reinterpret_cast<unsigned*>(data)[-1] == count);
        auto* clone = static_cast<unsigned char*>(alloc(count));
        assert(reinterpret_cast<unsigned*>(clone)[-1] == count);
        for (unsigned i = 0; i < count; ++i)
        {
            if (rotation)
                for (unsigned j = 4; j < 20; ++j)
                    assert(clone[i * stride + j] == 0);
            auto* key = data + i * stride;
            assert(!std::memcmp(key, bytes.data() + i * stored, stored));
            std::memset(key + stored, 0x34 + i, stride - stored);
            copy(clone + i * stride, key);
        }
        assert(!std::memcmp(data, clone, stride * count));
        release(data);
        stream.m_pkOstr = &output;
        save(stream, reinterpret_cast<decltype(track)>(clone), count);
        assert(output.GetPosition() == stored * count && output.bytes == input.bytes);
        release(clone);
        Payload shortRead(bytes, false, count * stored - 1);
        stream.m_pkIstr = &shortRead;
        try { read(stream, count); assert(false); }
        catch (const std::runtime_error&) { assert(shortRead.GetPosition() == shortRead.limit); }
        stream.m_pkIstr = stream.m_pkOstr = nullptr;
    }
}

void checkPositionIO()
{
    using namespace FnvKeys;
    RegisterTestPositions();
    for (unsigned slot : {7u, 8u, 9u, 11u})
        checkTrackIO(slot, slot == 8 ? 64 : slot == 9 ? 76 : 16, slot == 8 ? 40 : slot == 9 ? 28 : 16,
            reinterpret_cast<decltype(&FnvPositionIO::Create<A27760Data>)>(registry.functions[FnvKeys::Create][slot]),
            reinterpret_cast<decltype(&FnvPositionIO::Save<A27760Data>)>(registry.functions[FnvKeys::Save][slot]), false);
    RegisterTestRotations();
    for (unsigned slot : {13u, 14u, 15u, 17u})
        checkTrackIO(slot, slot == 14 ? 36 : slot == 15 ? 64 : 20, slot == 15 ? 32 : 20,
            reinterpret_cast<decltype(&FnvRotationIO::Create<FnvRotationIO::Linear>)>(registry.functions[FnvKeys::Create][slot]),
            reinterpret_cast<decltype(&FnvRotationIO::Save<FnvRotationIO::Linear>)>(registry.functions[FnvKeys::Save][slot]), true);
    std::puts("Win32 position and rotation IO: eight modes, cookie, strides, full copy and truncated read passed");
}

void checkRotationControls()
{
    using namespace FnvKeys;
    auto fill = [](unsigned slot) {
        return reinterpret_cast<decltype(&FnvRotation::Fill)>(registry.functions[FnvKeys::Fill][slot]);
    };
    for (unsigned slot : {12u, 13u, 17u})
    {
        FnvRotationIO::Linear keys[] = {{1, {2, 1, 0, 0}}, {2, {1, -1.5f, 0, 0}},
                         {3, {-1, 1.5f, 0, 0}}, {4, {0, -1, 0, 0}}};
        fill(slot)(keys, 4, sizeof(*keys));
        // If W is clamped before correcting signs, key 1 flips incorrectly.
        assert(keys[0].rotation[0] == 1 && keys[1].rotation[0] == 1);
        assert(keys[2].rotation[0] == 1 && keys[2].rotation[1] == -1.5f);
        assert(keys[3].time == 4 && keys[3].rotation[1] == -1);
        keys[0].rotation[0] = -3;
        fill(slot)(keys, 1, sizeof(*keys));
        assert(keys[0].rotation[0] == -1);
    }
    FnvRotationIO::Bezier bez[3]{};
    FnvRotationIO::TCB tcb[3]{};
    bez[0].base.rotation[0] = tcb[0].base.rotation[0] = 2;
    bez[0].intermediate[1] = tcb[0].controls[1][2] = 9;
    fill(14)(bez, 1, sizeof(*bez));
    fill(15)(tcb, 1, sizeof(*tcb));
    assert(bez[0].base.rotation[0] == 2 && tcb[0].base.rotation[0] == 2);
    assert(bez[0].intermediate[1] == 9 && tcb[0].controls[1][2] == 9);
    // For rotations about a single axis, quaternion multiplication
    // adds half-angles. Use that independent scalar result for the controls.
    float angle[] = {0.f, .4f, .7f}, time[] = {0.f, 1.f, 4.f};
    for (unsigned i = 0; i < 3; ++i)
    {
        FnvRotationIO::Linear k{time[i], {std::cos(angle[i]), 0, 0, std::sin(angle[i])}};
        bez[i].base = tcb[i].base = k;
    }
    tcb[1].tension = .25f;
    tcb[1].continuity = .2f;
    tcb[1].bias = -.1f;
    fill(14)(bez, 3, sizeof(*bez));
    fill(15)(tcb, 3, sizeof(*tcb));
    auto expect = [](const float* q, float halfAngle) {
        assert(std::fabs(q[0] - std::cos(halfAngle)) < 2e-6f);
        assert(q[1] == 0.f && q[2] == 0.f && std::fabs(q[3] - std::sin(halfAngle)) < 2e-6f);
    };
    expect(bez[0].intermediate, -.1f);
    expect(bez[1].intermediate, .425f);
    expect(bez[2].intermediate, .775f);
    expect(tcb[0].controls[0], -.2f);
    expect(tcb[1].controls[0], .31525f);
    expect(tcb[1].controls[1], .407625f);
    expect(tcb[2].controls[1], .85f);
    std::puts("Win32 rotation controls: sign, clamp, singletons, Bezier and nonuniform TCB passed");
}

void checkRotationSampling()
{
    using namespace FnvRotationIO;
    using Mode = NiAnimationKey;
    using Sample = decltype(&FnvRotation::SampleLinear);
    using Insert = decltype(&FnvRotation::InsertLinear);
    FnvKeys::View<Sample> sample{FnvKeys::Interpolate, 12};
    FnvKeys::View<Insert> insert{FnvKeys::Insert, 12};
    auto close = [](float a, float b) { return std::fabs(a - b) < .002f; };
    auto read = [](void* keys, unsigned n, unsigned mode, unsigned& index, float time) {
        return TimedRotationKey::InterpolatePosition(time, static_cast<TimedRotationKey*>(keys),
            static_cast<Mode::KeyType>(mode), n, index, FnvKeys::registry.sizes[12 + mode]);
    };

    NiQuaternion out(9, 8, 7, 6);
    sample[0](.5f, nullptr, nullptr, &out);
    assert(out.m_fW == 1 && !out.m_fX && !out.m_fY && !out.m_fZ);
    Linear keys[] = {{0, {1,0,0,0}}, {1, {0,1,0,0}}, {3, {0,0,1,0}}, {4, {0,0,0,1}}, {5, {1,0,0,0}}};
    unsigned index = 0;
    auto middle = read(keys, 5, 1, index, 2);
    assert(index == 1 && close(middle.m_fX, .707107f) && close(middle.m_fY, .707107f));
    auto back = read(keys, 5, 1, index, .5f);
    assert(index == 0 && close(back.m_fW, .707107f) && close(back.m_fX, .707107f));
    auto earlier = read(keys, 5, 1, index, .25f);
    auto later = read(keys, 5, 1, index, .75f);
    assert(earlier.m_fW > earlier.m_fX && close(earlier.m_fW, later.m_fX) && close(earlier.m_fX, later.m_fW));
    assert(read(keys, 5, 5, index, 4.5f).m_fZ == 1 && index == 3);
    assert(read(keys, 5, 5, index, -FLT_MAX).m_fW == 1 && index == 3);
    assert(read(keys + 2, 1, 1, index, 0).m_fY == 1 && index == 3);
    assert(read(keys, 5, 5, index, 1).m_fX == 1 && index == 0);
    FnvKeys::Linear channel[] = {{0, 0}, {2, 3.14159265f}};
    FnvKeys::EulerKey euler{};
    euler.SetChannelValues(channel, 2, 1, nullptr, 0, 0, nullptr, 0, 0);
    auto x = read(&euler, 1, 4, index, 1);
    assert(close(x.m_fW, .707107f) && close(x.m_fX, .707107f));
    // Both curves must use X for their middle control. The unused
    // incoming/outgoing sides deliberately point along other axes.
    Bezier bez[] = {{keys[0], {0,1,0,0}}, {{2,{1,0,0,0}}, {0,1,0,0}}};
    TCB tcb[2]{};
    tcb[0].base = bez[0].base;
    tcb[1].base = bez[1].base;
    tcb[0].controls[0][1] = tcb[1].controls[1][1] = 1;
    tcb[0].controls[1][2] = tcb[1].controls[0][3] = 1;
    for (auto q : {read(bez, 2, 2, index, 1), read(tcb, 2, 3, index, 1)})
        assert(close(q.m_fW, .707107f) && close(q.m_fX, .707107f) && !q.m_fY && !q.m_fZ);
    for (unsigned mode : {1u, 2u, 3u, 5u})
    {
        void* storage = nullptr;
        unsigned n = 0;
        auto key = [&](unsigned i) -> Linear& {
            return *reinterpret_cast<Linear*>(static_cast<char*>(storage) + i * FnvKeys::registry.sizes[12 + mode]);
        };
        assert(insert[mode](2, &storage, &n) && n == 1 && key(0).rotation[0] == 1);
        assert(insert[mode](0, &storage, &n) && n == 2 && key(0).time == 0);
        auto* old = storage;
        assert(!insert[mode](2, &storage, &n) && n == 2 && storage == old);
        assert(insert[mode](1, &storage, &n) && n == 3 && key(1).time == 1 && key(2).time == 2);
        assert(key(1).rotation[0] > .998f && !key(1).rotation[1]);
        assert(insert[mode](3, &storage, &n) && n == 4 && key(3).time == 3);
        assert(static_cast<unsigned*>(storage)[-1] == 4);
        if (mode == 3)
        {
            auto& item = static_cast<TCB*>(storage)[1];
            assert(item.tension == 0 && item.continuity == 0 && item.bias == 0);
        }
        NiStepPosKey_DeleteArray(storage);
    }
    NiMatrix3 local;
    IdentityFrame(local);
    local.m_pEntry[1][1] = local.m_pEntry[2][2] = -1;
    auto composed = FnvRotation::Accumulate(local, NiQuaternion(0,0,1,0), NiQuaternion(1,0,0,0));
    assert(close(composed.m_fZ, 1) && !composed.m_fW && !composed.m_fX && !composed.m_fY);
    IdentityFrame(local);
    auto delta = FnvRotation::Accumulate(local, NiQuaternion(0,0,1,0), NiQuaternion(0,1,0,0));
    assert(close(delta.m_fZ, 1));
    std::puts("Win32 rotation sampling: callbacks, cache, insertion and WXYZ accumulation passed");
}

void checkQuaternionInterpolator()
{
    assert(NiStream::RegisterObjectLoader("NiQuaternionInterpolator", CreateNiQuaternionInterpolator) == 0);
    NiStream stream;
    stream.m_uiNifFileVersion = 0x14020007;
    for (unsigned mode : {1u, 2u, 3u, 4u, 5u})
    {
        NiPointer<NiObject> owner(CreateNiQuaternionInterpolator());
        auto* p = static_cast<NiQuaternionInterpolator*>(owner.m_pObject);
        NiKeyBasedInterpolator* channel = p;
        assert(p->GetRTTI() == &NiQuaternionInterpolator::ms_RTTI && channel->IsQuaternionValueSupported());
        assert(!channel->ChannelPosed(0) && channel->GetKeyChannelCount() == 1 && channel->ChannelContent(0) == 2);
        float first = 7, last = 8;
        channel->GetInterpolatorTimeRange(first, last);
        assert(!first && !last && !channel->GetColorKeyCount(0) && !channel->GetChannelKeys(0));
        NiQuaternion q(1, 2, 3, 4);
        assert(!channel->UpdateQuaternion(1, nullptr, q) && q.m_fW == 1 && p->m_fLastTime == -FLT_MAX);
        assert(!channel->UpdateQuaternion(-FLT_MAX, nullptr, q) && q.m_fW == -FLT_MAX && q.m_fZ == -FLT_MAX);
        p->m_kQuaternionValue.m_fZ = 9;
        assert(channel->ChannelPosed(0) && channel->UpdateQuaternion(0, nullptr, q) && q.m_fZ == 9);
        p->m_spQuaternionData = new NiRotData;
        channel->Collapse();
        assert(!p->m_spQuaternionData.m_pObject && !channel->ChannelPosed(0));
        NiPointer<NiRotData> data(new NiRotData);
        Bytes record;
        put(record, mode == 4 ? 1u : 3u);
        put(record, mode);
        if (mode == 4)
        {
            for (float t : {0.f, -1.f, 1.f})
            {
                put(record, 2u);
                put(record, 1u);
                for (float v : {t, 0.f, t + 3.f, 0.f})
                    put(record, v);
            }
        }
        else
            for (float t : {0.f, 1.f, 3.f})
            {
                for (float v : {t, 1.f, 0.f, 0.f, 0.f})
                    put(record, v);
                if (mode == 3)
                    for (float v : {0.f, 0.f, 0.f})
                        put(record, v);
            }
        transfer(stream, *data, record, false, unsigned(record.size()));
        p->m_spQuaternionData = data;
        channel->GetInterpolatorTimeRange(first, last);
        assert(first == (mode == 4 ? -1.f : 0.f) && last == (mode == 4 ? 4.f : 3.f));
        assert(channel->GetColorKeyCount(0) == data->m_uiNumKeys && channel->ChannelType(0) == mode);
        assert(channel->GetChannelKeys(0) == reinterpret_cast<NiAnimationKey*>(data->m_pkKeys));
        assert(channel->GetColorKeySize(0) == data->m_ucKeySize && !channel->ChannelPosed(0));
        assert(channel->UpdateQuaternion(1.5f, nullptr, q) && q.m_fW > .998f && p->m_fLastTime == 1.5f);
        assert(p->m_uiLastIdx == (mode == 4 ? 0 : 1));
        NiPointer<NiObject> deep;
        p->ResolveObjectPointer(deep);
        auto* loaded = static_cast<NiQuaternionInterpolator*>(deep.m_pObject);
        assert(loaded && loaded->m_spQuaternionData.m_pObject != data.m_pObject && p->IsEqual(loaded));
        CloneTestTable map;
        CloningProcess ctx{&map};
        NiPointer<NiObject> copy(p->MakeClone(ctx));
        auto* shared = static_cast<NiQuaternionInterpolator*>(copy.m_pObject);
        assert(map.allocated == 1 && shared->IsEqual(p) && shared->m_fLastTime == -FLT_MAX);
        assert(shared->m_spQuaternionData.m_pObject == data.m_pObject && shared->m_uiLastIdx == p->m_uiLastIdx);
        if (mode != 4)
        {
            NiPointer<NiInterpolator> range(p->CloneForTimeRange(1.f, 2.f));
            auto* slice = static_cast<NiQuaternionInterpolator*>(range.m_pObject);
            assert(slice->m_spQuaternionData.m_pObject != data.m_pObject && slice->m_uiLastIdx == 0);
            assert(slice->GetColorKeyCount(0) == 1);
            slice->Collapse();
            assert(slice->ChannelPosed(0) && slice->m_kQuaternionValue.m_fW == 1.f);
            auto* raw = reinterpret_cast<char*>(data->m_pkKeys);
            auto& w = *reinterpret_cast<float*>(raw + data->m_ucKeySize + 4);
            w = -1.f;
            channel->Collapse();
            assert(p->m_spQuaternionData.m_pObject == data.m_pObject);
            w = 1.f;
        }
        channel->Collapse();
        assert(channel->ChannelPosed(0) == (mode == 1 || mode == 5));
        assert(p->m_fLastTime == 1.5f && p->m_uiLastIdx == (mode == 4 ? 0 : 1));
    }
    NiStream::UnregisterObjectLoader("NiQuaternionInterpolator");
    NiStream::UnregisterObjectLoader("NiRotData");
    std::puts("Win32 rotation interpolator: factory, cache, five ranges, clones and collapse passed");
}

void checkTransformData()
{
    assert(!NiStream::RegisterObjectLoader("NiKeyframeData", CreateTransformData));
    assert(!NiStream::RegisterObjectLoader("NiTransformData", CreateTransformData));
    NiStream stream;
    stream.m_uiNifFileVersion = 0x14020007;
    NiPointer<NiTransformData> data(static_cast<NiTransformData*>(CreateTransformData()));
    assert(data->GetRTTI() == &NiTransformData::ms_RTTI);
    Bytes empty(12, 0);
    transfer(stream, *data, empty, true, 12);
    for (unsigned mode : {1u, 2u, 3u, 4u, 5u})
    {
        Bytes record;
        put(record, mode == 4 ? 1u : 2u);
        put(record, mode);
        if (mode == 4)
        {
            for (unsigned axis = 0; axis < 3; ++axis)
            {
                put(record, 2u);
                put(record, 1u);
                for (float v : {0.f, 0.f, 2.f, 1.f})
                    put(record, v);
            }
        }
        else for (float t : {0.f, 2.f})
        {
            for (float v : {t, 1.f, 0.f, 0.f, 0.f})
                put(record, v);
            if (mode == 3)
                for (float v : {.1f, .2f, .3f})
                    put(record, v);
        }
        put(record, 2u);
        put(record, mode == 4 ? 1u : mode);
        for (float t : {0.f, 2.f})
        {
            for (float v : {t, 3.f, t, 5.f})
                put(record, v);
            if (mode == 2 || mode == 3)
                for (unsigned i = 0; i < (mode == 2 ? 6u : 3u); ++i)
                    put(record, .25f);
        }
        put(record, 2u);
        put(record, 1u);
        for (float v : {0.f, 1.f, 2.f, 3.f})
            put(record, v);
        const unsigned length = unsigned(record.size());
        transfer(stream, *data, record, false, length);
        assert(data->m_usNumRotKeys == (mode == 4 ? 1 : 2) &&
               data->m_usNumPosKeys == 2 && data->m_usNumScaleKeys == 2);
        transfer(stream, *data, empty, false, 12);
        transfer(stream, *data, record, true, length);
        NiPointer<NiObject> owner;
        data->ResolveObjectPointer(owner);
        auto* twin = static_cast<NiTransformData*>(owner.m_pObject);
        assert(twin && twin != data);
        // TCB fill only computes outgoing coefficients for actual segments.
        // PC equality still compares both final, non-serialized coefficients.
        if (mode == 3)
        {
            for (auto* p : {data->m_pkPositionKeys, twin->m_pkPositionKeys})
            {
                auto& last = reinterpret_cast<TCBPositionKey*>(p)[1];
                last.vectors[2] = last.vectors[3] = {};
            }
            auto& last = reinterpret_cast<TCBPositionKey*>(twin->m_pkPositionKeys)[1];
            for (unsigned i : {2u, 3u})
            {
                last.vectors[i].x = 1;
                assert(!data->IsEqual(twin));
                last.vectors[i].x = 0;
            }
        }
        assert(data->IsEqual(twin));
        assert(twin->m_pkRotationKeys != data->m_pkRotationKeys && twin->m_pkPositionKeys != data->m_pkPositionKeys &&
               twin->m_pkScaleKeyArray != data->m_pkScaleKeyArray);
        ++twin->m_ucScaleSize;
        assert(!data->IsEqual(twin));
        --twin->m_ucScaleSize;
        reinterpret_cast<FnvKeys::Linear*>(twin->m_pkScaleKeyArray)[1].value = 99;
        assert(!data->IsEqual(twin));
        NiPointer<NiTransformData> clip;
        data->GetSequenceData(1, 2, clip);
        assert(clip->m_usNumRotKeys == 1 && clip->m_usNumPosKeys == 1 && clip->m_usNumScaleKeys == 1);
        assert(reinterpret_cast<FnvKeys::Linear*>(clip->m_pkScaleKeyArray)->time == 1);
        assert(reinterpret_cast<A27760Data*>(clip->m_pkPositionKeys)->time == 1);
        if (mode == 4)
        {
            auto* channels = reinterpret_cast<FnvKeys::EulerKey*>(clip->m_pkRotationKeys);
            for (unsigned i = 0; i < 3; ++i)
                assert(channels->counts[i] == 1 && static_cast<FnvKeys::Linear*>(channels->keys[i])->time == 1);
        }
        transfer(stream, *data, record, true, length);
        if (mode == 1)
        {
            data->GuaranteeTimeRange(.25f, 1.75f);
            assert(data->m_usNumRotKeys == 4 && data->m_usNumPosKeys == 4 && data->m_usNumScaleKeys == 4);
            data->GuaranteeTimeRange(.25f, 1.75f);
            assert(data->m_usNumRotKeys == 4 && data->m_usNumPosKeys == 4 && data->m_usNumScaleKeys == 4);
        }
        auto* scale = data->m_pkScaleKeyArray;
        transfer(stream, *data, record, false, length - 1);
        assert(data->m_pkScaleKeyArray == scale);
    }
    Bytes many(8, 0);
    put(many, 65536u);
    put(many, 1u);
    for (unsigned i = 0; i < 65536; ++i)
    {
        put(many, float(i));
        put(many, float(i + 1));
    }
    transfer(stream, *data, many, false, unsigned(many.size()));
    assert(data->m_usNumScaleKeys == 65535 &&
           reinterpret_cast<FnvKeys::Linear*>(data->m_pkScaleKeyArray)[65535].value == 65536.f);
    auto* moved = data->m_pkScaleKeyArray;
    data->SetScaleKeyStorage(nullptr, 0, NiAnimationKey::NOINTERP);
    assert(!data->m_usNumScaleKeys && !data->m_pkScaleKeyArray && !data->m_ucScaleSize);
    data->ReplaceScaleAnim(moved, 65535, NiAnimationKey::LINKEY);
    NiStream::UnregisterObjectLoader("NiTransformData");
    NiStream::UnregisterObjectLoader("NiKeyframeData");
    std::puts("Win32 transform data: five modes, three channels, ownership, clipping, range and count passed");
}

void checkControllerLinkReads()
{
    {
        NiStream stream;
        NiPointer<NiObject> target(new NiObject);
        NiPointer<TestTransformLink> root(new TestTransformLink);
        auto& item = *root.m_pObject;
        item.m_spNext = new TestTimeLink;
        item.m_spNext->save = false;
        item.m_spNext->m_spNext = new TestTimeLink;
        item.m_spInterpolator = static_cast<NiInterpolator*>(NiTransformInterpolator_CreateObject());
        item.m_pkTarget = target.m_pObject;
        item.Start(3.f);
        assert(item.m_uiObjectFlags == 8 && !item.m_fStartTime && item.m_fLastTime == -FLT_MAX);
        item.m_uiObjectFlags = 1;
        item.Start(4.f);
        assert(item.m_uiObjectFlags == 9 && item.m_fStartTime == 4.f);
        item.m_fFrequency = 2; item.m_fPhase = 3; item.m_fLoKeyTime = 4; item.m_fHiKeyTime = 5;
        assert(stream.RegisterSaveObject(target.m_pObject));
        assert(item.RegisterStreamables(stream) && !item.RegisterStreamables(stream));
        assert(stream.GetLinkIDFromObject(item.m_spNext.m_pObject) == 2);
        assert(stream.GetLinkIDFromObject(item.m_spNext->m_spNext.m_pObject) == 3);
        assert(stream.GetLinkIDFromObject(item.m_spInterpolator.m_pObject) == 4);
        Bytes record;
        put(record, 3u);
        put(record, static_cast<unsigned short>(9));
        for (float v : {2.f, 3.f, 4.f, 5.f}) put(record, v);
        put(record, 0u);
        put(record, 4u);
        transfer(stream, item, record, true, unsigned(record.size()));
        TestTransformLink other;
        other.m_uiObjectFlags = 9;
        other.m_fFrequency = 2; other.m_fPhase = 3; other.m_fLoKeyTime = 4; other.m_fHiKeyTime = 5;
        other.m_spInterpolator = item.m_spInterpolator;
        assert(!item.IsEqual(&other));
        other.m_pkTarget = &item;
        assert(item.IsEqual(&other));
        other.m_fPhase = 4;
        assert(!item.IsEqual(&other));
        other.m_fPhase = 3;
        other.m_spInterpolator = nullptr;
        assert(!item.IsEqual(&other));
        std::puts("Win32 controller links: start, registration, save filter, equality passed");
    }
    static_assert(offsetof(NiStream, m_uiNifFileVersion) == 0xd8);
    for (unsigned version : {0x0a010067u, 0x0a010068u, 0x0a01006cu, 0x0a01006du, 0x14020007u})
    {
        NiStream stream;
        stream.m_uiNifFileVersion = version;
        TestTransformLink controller;
        NiPointer<NiObject> first(new NiObject), second(new NiObject);
        const bool legacy = version < 0x0a010068;
        NiPointer<NiObject> data(legacy ? CreateTransformData() : NiTransformInterpolator_CreateObject());
        assert(stream.RegisterSaveObject(first.m_pObject) && stream.RegisterSaveObject(second.m_pObject));
        assert(stream.RegisterSaveObject(data.m_pObject));
        Bytes record;
        if (version < 0x0a010072) put(record, 0xffffffffu); // NiObject group.
        put(record, 1u); // Next controller.
        put(record, static_cast<unsigned short>(0xac));
        for (float v : {2.f, 3.f, 4.f, 5.f}) put(record, v);
        put(record, 0u); // Target.
        if (version >= 0x0a010068 && version < 0x0a01006d) put(record, static_cast<unsigned char>(1));
        put(record, 2u); // Deferred in old files, immediate otherwise.
        transfer(stream, controller, record, false, unsigned(record.size()));
        assert(controller.m_uiObjectFlags == (legacy ? 0x4c : 0x6c));
        assert(controller.m_fFrequency == 2 && controller.m_fPhase == 3);
        assert(controller.m_fLoKeyTime == 4 && controller.m_fHiKeyTime == 5);
        assert(stream.m_kLinkIDs.m_uiUsed == (legacy ? 3u : 2u) && !stream.m_uiLinkIndex);
        assert(stream.GetLoadedObject() == second.m_pObject && stream.GetLoadedObject() == first.m_pObject);
        // The two base links were consumed above. TestSingleLink inherits
        // NiObject's empty link hook; only the old transform consumes a third.
        if (legacy)
            assert(!controller.m_spInterpolator.m_pObject);
        controller.LinkObject(stream);
        if (legacy) {
            auto* track = static_cast<NiTransformInterpolator*>(controller.m_spInterpolator.m_pObject);
            assert(track && track->GetRTTI() == &NiTransformInterpolator::ms_RTTI);
            assert(!track->m_spData.m_pObject); // Collapse drops the empty key data.
        } else
            assert(controller.m_spInterpolator.m_pObject == data.m_pObject);
        assert(stream.GetLinkIDFromObject(data.m_pObject) == 2 && stream.m_uiLinkIndex == stream.m_kLinkIDs.m_uiUsed);
    }
    std::puts("Win32 controller links: ordered references, five versions, deferred and immediate reads passed");
}

void checkKeyedTransforms()
{
    assert(!NiStream::RegisterObjectLoader("NiTransformData", CreateTransformData));
    assert(!NiStream::RegisterObjectLoader("NiTransformInterpolator", NiTransformInterpolator_CreateObject));
    assert(!NiStream::RegisterObjectLoader("BSRotAccumTransfInterpolator", CreateRotAccumTransfInterpolator));
    NiStream stream;
    stream.m_uiNifFileVersion = 0x14020007;
    NiPointer<NiObject> owner(NiTransformInterpolator_CreateObject());
    auto* p = static_cast<NiTransformInterpolator*>(owner.m_pObject);
    NiKeyBasedInterpolator* channel = p;
    assert(channel->GetRTTI() == &NiTransformInterpolator::ms_RTTI && channel->IsTransformValueSupported());
    assert(channel->GetKeyChannelCount() == 3 && !channel->GetChannelKeys(0));
    NiQuatTransform out;
    out.m_fScale = out.qy = 1.f;
    assert(!channel->UpdateTransform(1, nullptr, out) && p->m_fLastTime == -FLT_MAX);
    assert(!out.IsTranslateValid() && !out.IsRotateValid() && !out.IsScaleValid());
    out.m_kRotate = 1.f;
    assert(!out.IsRotateValid());
    out.qy = 0.f;
    assert(out.IsRotateValid());
    assert(!channel->UpdateTransform(-FLT_MAX, nullptr, out) && !out.IsRotateValid());
    Bytes pose;
    for (float v : {2.f, 3.f, 4.f, 1.f, 0.f, 0.f, 0.f, 1.f}) put(pose, v);
    put(pose, 0xffffffffu);
    transfer(stream, *p, pose, false, 36);
    assert(p->bPose && p->m_origTranslate.z == 4 && channel->UpdateTransform(9, nullptr, out));
    assert(out.m_kTranslate == 2 && out.y == 3 && out.z == 4 && p->m_fLastTime == 9);
    {
        CloneTestTable map;
        CloningProcess ctx{&map};
        NiPointer<NiObject> copy(p->MakeClone(ctx));
        auto* shared = static_cast<NiTransformInterpolator*>(copy.m_pObject);
        assert(!shared->bPose && shared->IsEqual(p) && shared->m_fLastTime == -FLT_MAX);
    }
    NiPointer<NiTransformData> data(new NiTransformData);
    Bytes record;
    put(record, 3u);
    put(record, 5u); // Step rotations X, Y, Z (each a half turn).
    for (float t : {0.f, 1.f, 3.f})
        for (float v : {t, 0.f, float(t == 0), float(t == 1), float(t == 3)}) put(record, v);
    put(record, 3u);
    put(record, 1u);
    for (float t : {0.f, 1.f, 3.f})
        for (float v : {t, 2*t, 3*t, -t}) put(record, v);
    put(record, 3u);
    put(record, 1u);
    for (float t : {0.f, 1.f, 3.f})
        for (float v : {t, t+1}) put(record, v);
    transfer(stream, *data, record, false, unsigned(record.size()));
    p->SetTransformData(data.m_pObject);
    assert(p->bPose && p->m_fLastTime == 9);
    p->bPose = false;
    assert(channel->GetColorKeyCount(0) == 3 && channel->ChannelType(1) == 5);
    assert(channel->GetColorKeySize(0) == 16 && channel->GetColorKeySize(1) == 20);
    assert(channel->GetColorKeySize(2) == 8 && !channel->GetChannelKeys(3));
    assert(channel->GetChannelKeys(2) == reinterpret_cast<NiAnimationKey*>(data->m_pkScaleKeyArray));
    float first, last;
    channel->GetInterpolatorTimeRange(first, last);
    assert(first == 0 && last == 3);
    assert(channel->UpdateTransform(2, nullptr, out));
    assert(out.m_kTranslate == 4 && out.y == 6 && out.z == -2 && out.qz == 1 && out.m_fScale == 3);
    assert(p->m_usLastTransIdx == 1 && p->m_usLastRotIdx == 1 && p->m_usLastScaleIdx == 1);
    {
        NiPointer<NiTransformData> keys(new NiTransformData);
        transfer(stream, *keys, record, false, unsigned(record.size()));
        NiTransformInterpolator poseTrack(keys.m_pObject);
        NiQuatTransform value;
        value.m_kRotate = 1.f; // W alone does not make a valid rotation.
        value.m_fScale = -7.f;
        poseTrack.SetPoseValue(value);
        assert(!keys->m_pkScaleKeyArray && !keys->m_usNumScaleKeys);
        assert(keys->m_usNumRotKeys == 3 && keys->m_usNumPosKeys == 3);
        assert(poseTrack.m_kTransformValue.m_fScale == -7.f && poseTrack.m_kTransformValue.qy == -FLT_MAX);
        value.m_fScale = -FLT_MAX;
        value.qy = value.qz = value.qw = 0.f;
        value.m_kTranslate = 5.f; value.y = 6.f; value.z = 7.f;
        poseTrack.SetPoseValue(value);
        assert(!keys->m_pkRotationKeys && !keys->m_pkPositionKeys);
        assert(!keys->m_usNumRotKeys && !keys->m_usNumPosKeys);
        assert(poseTrack.m_kTransformValue.m_fScale == -7 && poseTrack.m_kTransformValue.z == 7);
        assert(poseTrack.m_kTransformValue.m_kRotate == 1.f && poseTrack.m_kTransformValue.qy == 0.f);
    }
    {
        CloneTestTable map;
        CloningProcess ctx{&map};
        NiPointer<NiObject> copy(p->MakeClone(ctx));
        auto* shared = static_cast<NiTransformInterpolator*>(copy.m_pObject);
        assert(shared->m_spData.m_pObject == data.m_pObject && shared->m_origTranslate.x == 2);
        assert(shared->m_usLastRotIdx == 1 && shared->m_fLastTime == -FLT_MAX && p->IsEqual(shared));
        NiPointer<NiObject> deep;
        p->ResolveObjectPointer(deep);
        auto* loaded = static_cast<NiTransformInterpolator*>(deep.m_pObject);
        assert(loaded && loaded->m_spData.m_pObject != data.m_pObject && p->IsEqual(loaded));
        assert(!loaded->bPose && loaded->m_origTranslate.x == 4);
        NiPointer<NiInterpolator> range(p->CloneForTimeRange(.5f, 2.f));
        auto* slice = static_cast<NiTransformInterpolator*>(range.m_pObject);
        assert(slice->m_spData.m_pObject != data.m_pObject && slice->m_usLastTransIdx == 0);
        assert(slice->GetColorKeyCount(0) == 1 && slice->GetColorKeyCount(1) == 1);
        slice->Collapse();
        assert(!slice->m_spData.m_pObject && slice->m_kTransformValue.m_kTranslate == 2);
        assert(data->m_usNumPosKeys == 3 && data->m_usNumRotKeys == 3);
    }
    p->SetTransformData(data.m_pObject);
    assert(!p->m_usLastTransIdx && !p->m_usLastRotIdx && !p->m_usLastScaleIdx);
    assert(channel->UpdateTransform(2, nullptr, out) && !p->m_usLastRotIdx && out.qz == 1);
    NiPointer<NiTransformData> partial(new NiTransformData);
    Bytes euler;
    for (unsigned v : {1u, 4u, 0u, 2u, 1u}) put(euler, v);
    for (float v : {-2.f, 0.f, 4.f, 1.f}) put(euler, v);
    for (unsigned i = 0; i != 3; ++i) put(euler, 0u);
    transfer(stream, *partial, euler, false, unsigned(euler.size()));
    p->SetTransformData(partial.m_pObject);
    channel->GetInterpolatorTimeRange(first, last);
    assert(first == -2 && last == 4);
    channel->Collapse();
    assert(p->m_spData.m_pObject == partial.m_pObject && partial->m_usNumRotKeys == 1);

    NiPointer<NiObject> accum(CreateRotAccumTransfInterpolator());
    auto* r = static_cast<BSRotAccumTransfInterpolator*>(accum.m_pObject);
    channel = r;
    assert(r->GetRTTI() == &BSRotAccumTransfInterpolator::ms_RTTI && r->PrevKeyRot.m_fW == 1);
    r->LinkObject(stream);
    assert(r->PrevKeyRot.m_fW == 1);
    r->SetTransformData(data.m_pObject);
    r->LinkObject(stream);
    assert(r->PrevKeyRot.m_fX == 1 && !r->PrevKeyRot.m_fW);
    assert(channel->UpdateTransform(2, nullptr, out) && out.qz == 1 && r->PrevKeyRot.m_fY == 1);
    r->PrevKeyRot.m_fY = 7;
    assert(channel->UpdateTransform(2, nullptr, out) && out.qz == 1 && r->PrevKeyRot.m_fY == 7);
    {
        CloneTestTable map;
        CloningProcess ctx{&map};
        NiPointer<NiObject> copy(r->MakeClone(ctx));
        auto* shared = static_cast<BSRotAccumTransfInterpolator*>(copy.m_pObject);
        assert(shared->m_spData.m_pObject == data.m_pObject && shared->PrevKeyRot.m_fY == 7);
        NiPointer<NiObject> deep;
        r->ResolveObjectPointer(deep);
        auto* loaded = static_cast<BSRotAccumTransfInterpolator*>(deep.m_pObject);
        assert(loaded && loaded->GetRTTI() == r->GetRTTI() && r->IsEqual(loaded));
        assert(loaded->PrevKeyRot.m_fX == 1 && !loaded->PrevKeyRot.m_fY);
    }
    NiStream::UnregisterObjectLoader("BSRotAccumTransfInterpolator");
    NiStream::UnregisterObjectLoader("NiTransformInterpolator");
    NiStream::UnregisterObjectLoader("NiTransformData");
    std::puts("Win32 keyed transforms: factories, channels, cache, pose, ranges, clones and stream links passed");
}

void checkRotationData()
{
    assert(NiStream::RegisterObjectLoader("NiRotData", NiRotData_CreateObject) == 0);
    NiStream stream;
    stream.m_uiNifFileVersion = 0x14020007;
    NiPointer<NiObject> object(NiRotData_CreateObject());
    auto* data = static_cast<NiRotData*>(object.m_pObject);
    assert(data->GetRTTI() == &NiRotData::ms_RTTI && !data->m_pkKeys && !data->m_ucKeySize);
    Bytes empty;
    put(empty, 0u);
    transfer(stream, *data, empty, true, 4);
    for (unsigned type : {1u, 2u, 3u, 5u, 4u})
    {
        Bytes bytes;
        put(bytes, type == 4 ? 1u : 2u);
        put(bytes, type);
        if (type == 4)
        {
            for (unsigned size : {2u, 1u}) put(bytes, size);
            for (float f : {0.f, 1.f, 2.f, 3.f}) put(bytes, f);
            put(bytes, 0u);
            put(bytes, 0u);
        }
        else for (float t : {0.f, 2.f})
        {
            for (float f : {t, 1.f, 0.f, 0.f, 0.f}) put(bytes, f);
            if (type == 3)
                for (float f : {.2f, .3f, .4f}) put(bytes, f);
        }
        const unsigned length = unsigned(bytes.size());
        auto* previous = data->m_pkKeys;
        auto stride = data->m_ucKeySize;
        transfer(stream, *data, bytes, false, length - 1);
        assert(previous == data->m_pkKeys && stride == data->m_ucKeySize);
        transfer(stream, *data, bytes, false, length);
        auto* keys = data->m_pkKeys;
        assert(data->m_uiNumKeys == (type == 4 ? 1 : 2) && data->m_eType == type);
        assert(data->m_ucKeySize == (type == 2 ? 36 : type == 3 ? 64 : type == 4 ? 72 : 20));
        transfer(stream, *data, empty, false, 4);
        assert(data->m_pkKeys == keys);
        transfer(stream, *data, bytes, true, length);
        NiPointer<NiObject> copy;
        data->ResolveObjectPointer(copy);
        auto* other = static_cast<NiRotData*>(copy.m_pObject);
        assert(other && other != data && other->m_pkKeys != keys && data->IsEqual(other));
        if (type == 2)
            reinterpret_cast<FnvRotationIO::Bezier*>(other->m_pkKeys)->intermediate[1] += 1.f;
        else if (type == 3)
            reinterpret_cast<FnvRotationIO::TCB*>(other->m_pkKeys)->controls[1][1] += 1.f;
        else if (type == 4)
            static_cast<FnvKeys::Linear*>(reinterpret_cast<FnvKeys::EulerKey*>(other->m_pkKeys)->keys[0])->value += 1.f;
        else
            reinterpret_cast<FnvRotationIO::Linear*>(other->m_pkKeys)->time = 1.f;
        assert(!data->IsEqual(other));
        NiPointer<NiRotData> clip;
        data->GetSequenceData(1.f, 2.f, clip);
        assert(clip->m_uiNumKeys == 1 && clip->m_pkKeys != keys);
        if (type == 4)
        {
            auto* euler = reinterpret_cast<FnvKeys::EulerKey*>(clip->m_pkKeys);
            assert(euler->counts[0] == 1 && static_cast<FnvKeys::Linear*>(euler->keys[0])->time == 1.f);
        }
        else
            assert(reinterpret_cast<const FnvRotationIO::Linear*>(clip->m_pkKeys)->time == 1.f);
    }
    data->SetKeys(nullptr, 0, NiAnimationKey::NOINTERP);
    assert(!data->m_pkKeys && !data->m_uiNumKeys && !data->m_ucKeySize);
    std::puts("Win32 rotation data: five key modes, stream, equality, clip and ownership passed");
}

void checkPositionData()
{
    assert(NiStream::RegisterObjectLoader("NiPosData", NiPosData_CreateObject) == 0);
    assert(NiStream::RegisterObjectLoader("NiPoint3Interpolator", NiPoint3Interpolator_CreateObject) == 0);
    NiStream stream;
    Bytes empty;
    put(empty, 0u);
    Payload count(empty, false, 4);
    stream.m_pkIstr = &count;
    assert(stream.ReadUnsignedInteger() == 0 && count.GetPosition() == 4);
    stream.m_pkIstr = nullptr;
    NiPointer<NiObject> object(NiPosData_CreateObject());
    auto* data = static_cast<NiPosData*>(object.m_pObject);
    assert(data->GetRTTI() == &NiPosData::ms_RTTI && !data->m_pkKeys && !data->m_ucKeySize);
    transfer(stream, *data, empty, true, 4);
    for (unsigned type : {1u, 2u, 3u, 5u})
    {
        Bytes bytes;
        put(bytes, 2u);
        put(bytes, type);
        for (float t : {0.f, 2.f})
        {
            for (float f : {t, t, t * 2, -t})
                put(bytes, f);
            unsigned extra = type == 2 ? 6 : type == 3 ? 3 : 0;
            for (unsigned i = 0; i < extra; ++i)
                put(bytes, 0.f);
        }
        const auto length = unsigned(bytes.size());
        transfer(stream, *data, bytes, false, length - 1);
        transfer(stream, *data, bytes, false, length);
        auto* keys = data->m_pkKeys;
        assert(data->m_uiNumKeys == 2 && data->m_eType == type);
        assert(data->m_ucKeySize == (type == 2 ? 64 : type == 3 ? 76 : 16));
        if (type == 2)
        {
            auto* curve = reinterpret_cast<BezierPositionKey*>(keys);
            assert(curve->derived[0].y == 12.f && curve->derived[1].z == 4.f);
        }
        if (type == 3)
        {
            auto* curve = reinterpret_cast<TCBPositionKey*>(keys);
            assert(curve->vectors[1].y == 4.f && curve[1].vectors[0].z == -2.f);
        }
        transfer(stream, *data, empty, false, 4);
        assert(data->m_pkKeys == keys && data->m_uiNumKeys == 2);
        transfer(stream, *data, bytes, true, length);
        NiPointer<NiObject> copy;
        data->ResolveObjectPointer(copy);
        auto* other = static_cast<NiPosData*>(copy.m_pObject);
        assert(other && other != data && other->m_pkKeys != keys);
        // The last TCB key has no outgoing segment. Equality still reads
        // its two unused coefficients on PC, so initialize both explicitly.
        if (type == 3)
        {
            for (auto* p : {keys, other->m_pkKeys})
            {
                auto& last = reinterpret_cast<TCBPositionKey*>(p)[1];
                last.vectors[2] = last.vectors[3] = {};
            }
        }
        assert(data->IsEqual(other));
        auto* first = reinterpret_cast<A27760Data*>(other->m_pkKeys);
        first->time = 1.f;
        assert(!data->IsEqual(other));
        NiPointer<NiPosData> clip;
        data->GetSequenceData(1.f, 2.f, clip);
        assert(clip->m_uiNumKeys == 1 && clip->m_pkKeys != keys);
        assert(reinterpret_cast<A27760Data*>(clip->m_pkKeys)->time == 1.f);
        data->SetAnim(nullptr, 0, NiAnimationKey::NOINTERP);
        assert(!data->m_pkKeys && !data->m_uiNumKeys && !data->m_ucKeySize);
        data->SetAnim(keys, 2, static_cast<NiAnimationKey::KeyType>(type));
        transfer(stream, *data, bytes, true, length);
        NiPointer<NiObject> interp(NiPoint3Interpolator_CreateObject());
        auto* p = static_cast<NiPoint3Interpolator*>(interp.m_pObject);
        assert(p->GetRTTI() == &NiPoint3Interpolator::ms_RTTI && p->IsPoint3ValueSupported());
        NiPoint3 out(4, 5, 6);
        assert(!p->UpdatePoint3(0.f, nullptr, out) && out.x == 4.f && p->m_fLastTime == -FLT_MAX);
        assert(!p->UpdatePoint3(-FLT_MAX, nullptr, out) && out.x == -FLT_MAX);
        assert(!p->ChannelPosed(0) && !p->GetColorKeyCount(0));
        p->SetPoseValue(NiPoint3(-FLT_MAX, 2.f, -FLT_MAX));
        assert(p->ChannelPosed(0) && p->UpdatePoint3(-1.f, nullptr, out) && out.y == 2.f);
        p->m_spPosData = data;
        assert(p->GetKeyChannelCount() == 1 && p->GetColorKeyCount(1) == 2);
        assert(p->ChannelType(1) == type && p->ChannelContent(1) == 1);
        assert(p->GetChannelKeys(0) && p->GetColorKeySize(0) == data->m_ucKeySize);
        assert(p->UpdatePoint3(1.f, nullptr, out));
        assert(out.y == (type == 5 ? 0.f : 2.f));
        p->Collapse();
        assert(p->m_spPosData.m_pObject == data);
        NiPointer<NiObject> deep;
        p->ResolveObjectPointer(deep);
        auto* loaded = static_cast<NiPoint3Interpolator*>(deep.m_pObject);
        assert(loaded && loaded->m_spPosData.m_pObject != data && loaded->m_kValue.y == out.y);
        if (type != 3)
            assert(p->IsEqual(loaded));
        p->m_uiLastKeyIndex = 1;
        CloneTestTable map;
        CloningProcess process{&map};
        NiPointer<NiObject> normal(p->MakeClone(process));
        auto* shared = static_cast<NiPoint3Interpolator*>(normal.m_pObject);
        assert(shared->m_spPosData.m_pObject == data && shared->m_uiLastKeyIndex == 1);
        NiPointer<NiInterpolator> ranged(p->CloneForTimeRange(1.f, 2.f));
        auto* slice = static_cast<NiPoint3Interpolator*>(ranged.m_pObject);
        assert(slice->m_spPosData.m_pObject != data && slice->m_uiLastKeyIndex == 0);
        assert(slice->GetColorKeyCount(0) == 1);
        slice->Collapse();
        assert(slice->ChannelPosed(0) && slice->m_kValue.y == 4.f);
        auto* raw = reinterpret_cast<unsigned char*>(keys);
        std::memcpy(raw + data->m_ucKeySize + 4, raw + 4, 12);
        p->Collapse();
        assert(p->ChannelPosed(0) == (type == 1 || type == 5));
        assert(p->m_uiLastKeyIndex == 1 && p->m_fLastTime == 1.f);
    }
    NiStream::UnregisterObjectLoader("NiPoint3Interpolator");
    NiStream::UnregisterObjectLoader("NiPosData");
    std::puts("Win32 position tracks: sentinel, channels, four samplers, collapse, range and clone passed");
    std::puts("Win32 position data: loader, curves, zero record, deep copy, range and handoff passed");
}

void checkColorData()
{
    RegisterTestColors();
    assert(NiStream::RegisterObjectLoader("NiColorInterpolator", NiColorInterpolator_CreateObject) == 0);
    assert(NiStream::RegisterObjectLoader("NiColorData", CreateNiColorData) == 0);
    NiStream stream;
    for (unsigned type : {1u, 5u})
    {
        auto alloc = reinterpret_cast<decltype(&AllocateLinearColors)>(
            FnvKeys::registry.functions[FnvKeys::Allocate][18 + type]);
        auto* keys = static_cast<ColorKeyA299*>(alloc(2));
        assert(keys && reinterpret_cast<unsigned*>(keys)[-1] == 2);
        for (auto i : {0, 1})
            for (float value : keys[i].rgba)
                assert(value == 0.f);
        NiStepPosKey_DeleteArray(keys);
        NiPointer<NiObject> a(CreateNiColorData()), b(CreateNiColorData());
        auto* data = static_cast<NiColorData*>(a.m_pObject);
        assert(data->GetRTTI() == &NiColorData::ms_RTTI && !data->m_pkKeys);
        Bytes empty, record;
        put(empty, 0u);
        transfer(stream, *data, empty, true, 4);
        put(record, 2u);
        put(record, type);
        for (float f : {0.f, 1.f, 0.f, .25f, 1.f, 2.f, .5f, 1.f, .125f, .75f})
            put(record, f);
        transfer(stream, *data, record, false, 48);
        assert(data->m_uiNumKeys == 2 && data->m_eType == type && data->m_ucKeySize == 20);
        auto* loaded = reinterpret_cast<ColorKeyA299*>(data->m_pkKeys);
        assert(loaded[1].time == 2.f && loaded[1].rgba[3] == .75f);
        NiPointer<NiObject> copy;
        data->ResolveObjectPointer(copy);
        assert(copy.m_pObject && copy.m_pObject != data && data->IsEqual(copy.m_pObject));
        assert(static_cast<NiColorData*>(copy.m_pObject)->m_pkKeys != data->m_pkKeys);
        NiPointer<NiColorData> clip;
        data->GetSequenceData(1.f, 2.f, clip);
        assert(clip.m_pObject != data && clip->m_uiNumKeys == 1 && clip->m_eType == type);
        auto* key = reinterpret_cast<ColorKeyA299*>(clip->m_pkKeys);
        assert(key->time == 1.f && key->rgba[3] == .75f && loaded[1].time == 2.f);
        data->GetSequenceData(3.f, 4.f, clip);
        assert(!clip->m_uiNumKeys && !clip->m_pkKeys && !clip->m_ucKeySize);
        transfer(stream, *b.m_pObject, record, false, 48);
        assert(data->IsEqual(b.m_pObject));
        loaded[1].rgba[3] = 0.f;
        assert(!data->IsEqual(b.m_pObject));
        loaded[1].rgba[3] = .75f;
        transfer(stream, *data, empty, false, 4);
        assert(data->m_pkKeys == reinterpret_cast<ColorAnimationKey*>(loaded));
        for (unsigned length : {0u, 4u, 8u, 27u, 47u})
            transfer(stream, *data, record, false, length);
        transfer(stream, *data, record, true, 48);
        transfer(stream, *data, record, false, 48);
        assert(data->IsEqual(b.m_pObject));
        {
            NiPointer<NiObject> owner(NiColorInterpolator_CreateObject());
            auto* channel = static_cast<NiColorInterpolator*>(owner.m_pObject);
            NiColorA color(1.f, 2.f, 3.f, 4.f);
            assert(channel->GetRTTI() == &NiColorInterpolator::ms_RTTI);
            assert(channel->IsColorAValueSupported() && !channel->ChannelPosed(0));
            assert(!channel->UpdateColorA(1.f, nullptr, color) && color.r == 1.f);
            assert(!channel->UpdateColorA(-FLT_MAX, nullptr, color) && color.r == -FLT_MAX);
            channel->SetColorData(data);
            assert(channel->GetKeyChannelCount() == 1 && channel->GetColorKeyCount(0) == 2);
            assert(channel->ChannelType(0) == type && channel->ChannelContent(0) == 3);
            assert(channel->GetColorKeySize(0) == 20 && channel->GetChannelKeys(0));
            assert(channel->UpdateColorA(1.f, nullptr, color));
            assert(color.r == (type == 1 ? .75f : 1.f) && color.a == (type == 1 ? .875f : 1.f));
            channel->Collapse();
            assert(channel->m_spColorData.m_pObject == data);
            channel->SetActiveTimeRange(1.f, 3.f);
            assert(data->m_uiNumKeys == 4);
            auto* updated = reinterpret_cast<ColorKeyA299*>(data->m_pkKeys);
            assert(updated[1].time == 1.f && updated[1].rgba[3] == color.a);
            assert(updated[3].time == 3.f && updated[3].rgba[3] == .75f);
            channel->SetActiveTimeRange(1.f, 3.f);
            assert(data->m_uiNumKeys == 4 && channel->UpdateColorA(2.f, nullptr, color));
            assert(color.a == .75f && channel->m_uiLastIdx == 1);
            updated[2].rgba[3] = .375f;
            assert(channel->UpdateColorA(2.f, nullptr, color) && color.a == .75f);
            assert(channel->UpdateColorA(0.f, nullptr, color) && color.r == 1.f);
            assert(channel->UpdateColorA(2.f, nullptr, color) && color.a == .375f);
            CloneTestTable map;
            CloningProcess ctx{&map};
            NiPointer<NiObject> result(channel->MakeClone(ctx));
            auto* shared = static_cast<NiColorInterpolator*>(result.m_pObject);
            assert(map.allocated == 1 && shared->IsEqual(channel));
            assert(shared->m_spColorData.m_pObject == data && shared->m_uiLastIdx == 1);
            assert(shared->m_fLastTime == -FLT_MAX);
            NiPointer<NiObject> deep;
            channel->ResolveObjectPointer(deep);
            assert(deep.m_pObject && channel->IsEqual(deep.m_pObject));
            assert(static_cast<NiColorInterpolator*>(deep.m_pObject)->m_spColorData.m_pObject != data);
            for (unsigned i = 1; i < 4; ++i)
                std::memcpy(updated[i].rgba, updated[0].rgba, 16);
            channel->Collapse();
            assert(channel->ChannelPosed(0) && !channel->m_spColorData.m_pObject);
            assert(channel->m_uiLastIdx == 1 && channel->m_fLastTime == 2.f);
        }
        data->ReplaceAnim(nullptr, 0, NiAnimationKey::NOINTERP);
        assert(!data->m_pkKeys && !data->m_uiNumKeys && !data->m_ucKeySize);
    }
    NiStream::UnregisterObjectLoader("NiColorData");
    NiStream::UnregisterObjectLoader("NiColorInterpolator");
    std::puts("Win32 color track: sampling, insertion, cache, clone, collapse and stream passed");
    std::puts("Win32 color data: linear/step payloads, deep copies, ownership and equality passed");
}

void checkEulerRange()
{
    using namespace FnvKeys;
    assert(registry.registered[1]); // Tread track uses linear floats.
    assert(RegisterTrack(5) && RegisterTrack(16));
    EulerKey input{};
    Linear x[] = {{0, 11}, {1, 12}, {2, 13}}, z[] = {{1.5f, 20}};
    input.SetChannelValues(x, 3, 1, nullptr, 0, 0, z, 1, 5);
    input.last[0] = 1;
    void* ptr = nullptr;
    unsigned count = 0;
    NiAnimationKey_CopySequence(2, 4, &input, 1, 1.f, 2.f, &ptr, &count);
    auto* out = static_cast<EulerKey*>(ptr);
    assert(count == 1 && ptr && reinterpret_cast<unsigned*>(ptr)[-1] == 1);
    for (float f : out->rotation) assert(f == 0.f);
    assert(out->counts[0] == 2 && !out->counts[1] && out->counts[2] == 1);
    assert(out->types[0] == 1 && !out->types[1] && out->types[2] == 5);
    assert(out->strides[0] == 8 && !out->strides[1] && out->strides[2] == 8);
    assert(out->keys[0] != x && !out->keys[1] && out->keys[2] != z);
    auto* a = static_cast<Linear*>(out->keys[0]);
    auto* c = static_cast<Linear*>(out->keys[2]);
    assert(a[0].time == 0 && a[0].value == 12 && a[1].time == 1 && a[1].value == 13);
    assert(c->time == .5f && c->value == 20 && x[1].time == 1 && z[0].time == 1.5f);
    for (unsigned last : out->last) assert(!last);
    out->SetChannelValues(nullptr, 0, 0, nullptr, 0, 0, nullptr, 0, 0);
    for (auto* p : out->keys) assert(!p);
    View<void(__cdecl*)(void*)>{Delete, 0}[16](ptr);
    std::puts("Win32 Euler and color ranges: inclusive clipping, time rebasing and ownership passed");
}

// PC 0xA37EC0: one active entry, one hole. Slot count and active count
// must not be interchanged. Slot 1 and the trailing link point to ID 0.
Bytes blendPayload(bool managed)
{
    Bytes bytes;
    put<unsigned char>(bytes, managed ? 3 : 2);
    put<unsigned char>(bytes, 2);
    put(bytes, 0.125f);
    if (managed)
        return bytes;
    put<unsigned char>(bytes, 1);
    put<unsigned char>(bytes, 1);
    put<char>(bytes, 7);
    put<char>(bytes, -8);
    for (float f : {2.5f, 3.75f, 4.5f, 0.875f})
        put(bytes, f);
    put(bytes, 0xffffffffu);
    put(bytes, 0.25f);
    put(bytes, 0.f);
    put<char>(bytes, -128);
    put(bytes, 0.5f);
    put(bytes, 0u);
    put(bytes, 0.75f);
    put(bytes, 1.f);
    put<char>(bytes, 7);
    put(bytes, 0.625f);
    put(bytes, 0u);
    return bytes;
}

void checkBlend(bool managed)
{
    NiStream stream;
    auto* linked = new NiInterpolator;
    assert(stream.RegisterSaveObject(linked) && linked->GetRefCount() == 1);
    auto record = blendPayload(managed);
    const unsigned length = record.size();
    assert(length == (managed ? 6u : 64u));
    PayloadBlend blend(false, 0.f, 1);
    auto* previous = blend.m_pkInterpArray;
    for (unsigned cut = 0; cut < length; ++cut)
    {
        transfer(stream, blend, record, false, cut);
        assert(blend.m_pkInterpArray == previous && blend.m_ucArraySize == 1);
        assert(linked->GetRefCount() == 1);
    }
    transfer(stream, blend, record, false, length);
    assert(blend.m_ucArraySize == 2 && blend.m_fWeightThreshold == 0.125f);
    assert(blend.m_uFlags == (managed ? 3 : 2));
    auto* slots = blend.m_pkInterpArray;
    assert(slots && !slots[0].m_spControllerInterpolator.m_pObject);
    if (managed)
    {
        assert(!slots[1].m_spControllerInterpolator.m_pObject && !blend.m_pkSingleInterpolator);
        assert(!blend.m_ucInterpCount && blend.m_ucSingleIdx == 0xff);
    }
    else
    {
        assert(blend.m_ucInterpCount == 1 && blend.m_ucSingleIdx == 1);
        assert(blend.m_cHighPriority == 7 && blend.m_cNextHighPriority == -8);
        assert(blend.m_fSingleTime == 2.5f && blend.m_fHighSumOfWeights == 3.75f);
        assert(blend.m_fNextHighSumOfWeights == 4.5f && blend.m_fHighEaseSpinner == 0.875f);
        assert(slots[0].m_cPriority == -128 && slots[0].m_fWeight == 0.25f);
        assert(slots[1].m_spControllerInterpolator.m_pObject == linked);
        assert(slots[1].m_fWeight == 0.75f && slots[1].m_fNormalizedWeight == 1.f);
        assert(slots[1].m_fEaseSpinner == 0.625f && slots[1].m_cPriority == 7);
        assert(blend.m_pkSingleInterpolator == linked && linked->GetRefCount() == 2);
        slots[1].m_fLastEvaluationTime = 123.f;
    }
    for (unsigned cut = 0; cut <= length; ++cut)
        transfer(stream, blend, record, true, cut);

    if (!managed)
    {
        // One object is registered (ID 0). Try corrupting either the live
        // item link or the borrowed link, after the slot has taken a reference.
        for (unsigned offset : {43u, 60u})
        {
            Bytes invalid = record;
            invalid[offset] = 1;
            Payload payload(invalid, false, length);
            stream.m_pkIstr = &payload;
            try
            {
                blend.LoadBinary(stream);
                std::abort();
            }
            catch (const std::runtime_error&) {}
            stream.m_pkIstr = nullptr;
            assert(payload.GetPosition() == offset + 4);
            assert(blend.m_pkInterpArray == slots && linked->GetRefCount() == 2);
        }
    }

    // Replacing an existing array must drop its owned link, not the borrowed one.
    record = blendPayload(true);
    record[0] |= 4;
    transfer(stream, blend, record, false, record.size());
    assert(blend.m_uFlags == 3 && !blend.m_pkSingleInterpolator && linked->GetRefCount() == 1);
}

void checkScalarStreams()
{
    NiStream stream;
    NiPointer<NiObject> floating(CreateNiBlendFloatInterpolator());
    NiPointer<NiObject> boolean(NiBlendBoolInterpolator_CreateObject());
    auto* f = static_cast<NiBlendFloatInterpolator*>(floating.m_pObject);
    auto* b = static_cast<NiBlendBoolInterpolator*>(boolean.m_pObject);
    assert(f->GetRTTI() == &NiBlendFloatInterpolator::ms_RTTI && f->m_fFloatValue == -FLT_MAX);
    assert(b->GetRTTI() == &NiBlendBoolInterpolator::ms_RTTI && b->m_bBoolValue == 2);
    for (auto* channel : {static_cast<NiBlendInterpolator*>(f), static_cast<NiBlendInterpolator*>(b)})
    {
        assert(channel->GetRTTI()->m_pkBaseRTTI == &NiBlendInterpolator::ms_RTTI);
        assert(channel->InterpolatorIsCorrectType(f) == (channel == f));
        assert(channel->InterpolatorIsCorrectType(b) == (channel == b));
        assert(!channel->m_ucArraySize && !channel->m_pkInterpArray);
        auto bytes = blendPayload(true);
        const unsigned prefix = bytes.size();
        if (channel == f)
            put(bytes, 3.25f);
        else
            put<unsigned char>(bytes, 1);
        // The final scalar, unlike the base payload, advances by the
        // transferred byte count even for a partial read or write.
        for (unsigned n = prefix; n <= bytes.size(); ++n)
        {
            transfer(stream, *channel, bytes, false, n, true);
            transfer(stream, *channel, bytes, true, n, true);
        }
        assert(channel->m_ucArraySize == 2 && !channel->m_ucInterpCount);
        CloneTestTable map;
        CloningProcess context{&map};
        NiPointer<NiObject> clone(channel->MakeClone(context));
        auto* copy = static_cast<NiBlendInterpolator*>(clone.m_pObject);
        assert(map.allocated == 1 && map.entries[0].m_val == copy);
        assert(copy->m_pkInterpArray != channel->m_pkInterpArray && copy->m_ucArraySize == 2);
        transfer(stream, *copy, bytes, true, bytes.size());
    }
    assert(f->m_fFloatValue == 3.25f && b->m_bBoolValue == 1 && !f->IsEqual(b));
}

struct Sample final : NiInterpolator
{
    float result, time = -1.f;
    bool valid = true;
    unsigned registered = 0, collapsed = 0;
    explicit Sample(float value) : result(value) {}
    bool UpdateColorA(float t, NiObjectNET*, NiColorA& value) override
    {
        time = t;
        if (!valid) return false;
        value = NiColorA(result, 2.f * result, -result, 1.f - result);
        return true;
    }
    bool UpdatePoint3(float t, NiObjectNET*, NiPoint3& value) override
    {
        time = t;
        if (!valid) return false;
        value.x = result;
        value.y = -result;
        value.z = 2.f * result;
        return true;
    }
    bool UpdateFloat(float t, NiObjectNET*, float& value) override
    {
        time = t;
        if (valid) value = result;
        return valid;
    }
    bool UpdateBool(float t, NiObjectNET*, bool& value) override
    {
        time = t;
        if (valid) value = result != 0.f;
        return valid;
    }
    void Collapse() override { ++collapsed; }
    bool RegisterStreamables(NiStream& stream) override
    {
        ++registered;
        return NiObject::RegisterStreamables(stream);
    }
};

void checkUpdates()
{
    NiPointer<Sample> a(new Sample(0)), b(new Sample(8));
    {
        NiBlendFloatInterpolator f;
        float out = 11.f;
        assert(!f.UpdateFloat(0.f, nullptr, out) && out == 11.f);
        assert(f.AddInterpolatorItem(a, 1.f, 0, 1.f) == 0);
        assert(f.m_ucArraySize == 4 && f.m_pkSingleInterpolator == a.m_pObject);
        assert(f.UpdateFloat(1.f, nullptr, out) && out == 0.f && a->time == 1.f);
        f.Collapse();
        assert(a->collapsed == 1);
        assert(f.AddInterpolatorItem(b, 3.f, 0, 1.f) == 1);
        assert(f.UpdateFloat(2.f, nullptr, out) && out == 6.f && b->time == 2.f);
        a->valid = false;
        assert(f.UpdateFloat(3.f, nullptr, out) && out == 8.f);
        f.Collapse();
        assert(a->collapsed == 2 && b->collapsed == 1);
        for (unsigned i = 2; i < 5; ++i)
            assert(f.AddInterpolatorItem(b, 1.f, 0, 1.f) == i);
        assert(f.m_ucArraySize == 6 && a->GetRefCount() == 2 && b->GetRefCount() == 5);
        for (unsigned i = 4; i; --i) f.RemoveInterpolatorAt(i);
        assert(f.m_pkSingleInterpolator == a.m_pObject && b->GetRefCount() == 1);
        assert(!f.UpdateFloat(4.f, nullptr, out) && out == -FLT_MAX && f.m_fFloatValue == -FLT_MAX);
    }
    assert(a->GetRefCount() == 1);
    a->valid = true;
    {
        NiPointer<NiBlendBoolInterpolator> flag(new NiBlendBoolInterpolator(true, 0.f, 2));
        bool value = true;
        assert(flag->AddInterpolatorItem(a, 1.f, 0, 1.f) == 0);
        assert(!flag->UpdateBool(5.f, nullptr, value) && value && a->time == 4.f);
        flag->m_fSingleTime = 6.f;
        assert(flag->UpdateBool(7.f, nullptr, value) && !value && a->time == 6.f);
        assert(flag->AddInterpolatorItem(b, 1.f, 0, 1.f) == 1);
        flag->m_pkInterpArray[0].m_fLastEvaluationTime = 9.f;
        flag->m_pkInterpArray[1].m_fLastEvaluationTime = 10.f;
        assert(flag->UpdateBool(8.f, nullptr, value) && value);
        assert(a->time == 9.f && b->time == 10.f);
        b->valid = false;
        assert(flag->UpdateBool(11.f, nullptr, value) && !value);
        a->valid = false;
        assert(!flag->UpdateBool(12.f, nullptr, value) && !value && flag->m_bBoolValue == 2);
        NiStream stream;
        assert(flag->RegisterStreamables(stream) && !a->registered && !b->registered);
    }
    assert(a->GetRefCount() == 1 && b->GetRefCount() == 1);
}

void checkColorBlend()
{
    NiStream stream;
    NiPointer<NiObject> obj(CreateBlendColorInterpolator());
    auto* f = static_cast<NiBlendColorInterpolator*>(obj.m_pObject);
    assert(f->GetRTTI() == &NiBlendColorInterpolator::ms_RTTI && f->InterpolatorIsCorrectType(f));
    const NiColorA invalid(-FLT_MAX, -FLT_MAX, -FLT_MAX, -FLT_MAX);
    assert(!f->m_bValidValue && f->m_kColorValue == invalid);
    auto roundTrip = [&](const NiColorA& value, bool valid) {
        auto bytes = blendPayload(true);
        put(bytes, value.r); put(bytes, value.g); put(bytes, value.b); put(bytes, value.a);
        transfer(stream, *f, bytes, false, bytes.size());
        assert(f->m_bValidValue == valid && f->m_kColorValue == value);
        transfer(stream, *f, bytes, true, bytes.size());
    };
    roundTrip(invalid, false);
    roundTrip(NiColorA(-FLT_MAX, -FLT_MAX, -FLT_MAX, 0.f), true);
    roundTrip(NiColorA(1.e-8f, -2.f, 3.f, .75f), true);
    roundTrip(invalid, true);
    roundTrip(NiColorA(.25f, -.5f, .75f, 1.f), true);
    CloneTestTable map;
    CloningProcess process{&map};
    NiPointer<NiObject> result(f->MakeClone(process));
    auto* clone = static_cast<NiBlendColorInterpolator*>(result.m_pObject);
    assert(clone->m_bValidValue && clone->m_kColorValue == f->m_kColorValue);
    // A37510 leaves managed children to the manager. A370A0 initializes
    // only their pointers, so compare the serialized state, not spare weights.
    auto bytes = blendPayload(true);
    for (float component : {.25f, -.5f, .75f, 1.f}) put(bytes, component);
    transfer(stream, *clone, bytes, true, bytes.size());

    NiBlendColorInterpolator active(false, 0.f, 0), other;
    other.m_bValidValue = true;
    assert(active.IsEqual(&other));
    other.m_kColorValue.a = 0.f;
    assert(!active.IsEqual(&other));
    auto* a = new Sample(.25f);
    auto* b = new Sample(.75f);
    NiColorA out(1.f, 0.f, 0.f, 0.f);
    assert(active.AddInterpolatorItem(a, 1.f, 0, 1.f) == 0);
    assert(!active.UpdateColorA(-FLT_MAX, nullptr, out) && out.r == 1.f && a->time == -1.f);
    assert(active.UpdateColorA(1.f, nullptr, out) && out.a == .75f && !active.m_bValidValue);
    a->valid = false;
    assert(!active.UpdateColorA(2.f, nullptr, out) && out == invalid && active.m_kColorValue == invalid);
    a->valid = true;
    assert(active.AddInterpolatorItem(b, 3.f, 0, 1.f) == 1);
    assert(active.UpdateColorA(3.f, nullptr, out) && active.m_bValidValue);
    assert(out == NiColorA(.625f, 1.25f, -.625f, .375f));
    char* text = out.GetViewerString("rgba");
    assert(!strcmp(text, "rgba = (0.625,1.250,-0.625,0.375)"));
    _NiFree_00aa10f0(text);
    b->valid = false;
    assert(active.UpdateColorA(4.f, nullptr, out) && out.a == .75f);
    a->valid = false;
    assert(!active.UpdateColorA(5.f, nullptr, out) && !active.m_bValidValue && out == invalid);
}

void checkPointBlend()
{
    NiStream stream;
    NiPointer<NiObject> obj(NiBlendPoint3Interpolator_CreateObject());
    auto* f = static_cast<NiBlendPoint3Interpolator*>(obj.m_pObject);
    assert(f->GetRTTI() == &NiBlendPoint3Interpolator::ms_RTTI);
    assert(f->InterpolatorIsCorrectType(f) && f->IsPoint3ValueSupported());
    const auto& value = f->m_kPoint3Value;
    assert(!f->m_bValidValue && value.x == -FLT_MAX && value.y == -FLT_MAX && value.z == -FLT_MAX);
    auto positions = [](float x, float y, float z) {
        auto bytes = blendPayload(true);
        put(bytes, x); put(bytes, y); put(bytes, z);
        return bytes;
    };
    for (const auto& record : {positions(-FLT_MAX, -FLT_MAX, 0.f), positions(0.f, 0.f, 0.f),
                               positions(-FLT_MAX, -FLT_MAX, -FLT_MAX)})
    {
        transfer(stream, *f, record, false, record.size());
        assert(f->m_bValidValue);
        transfer(stream, *f, record, true, record.size());
    }
    CloneTestTable map;
    CloningProcess process{&map};
    NiPointer<NiObject> result(f->MakeClone(process));
    auto* clone = static_cast<NiBlendPoint3Interpolator*>(result.m_pObject);
    assert(clone->m_bValidValue && clone->m_kPoint3Value.x == -FLT_MAX);
    assert(clone->m_kPoint3Value.z == -FLT_MAX);
    NiBlendPoint3Interpolator active(false, 0.f, 0);
    NiBlendPoint3Interpolator other;
    other.m_bValidValue = true;
    assert(active.IsEqual(&other));
    active.m_kPoint3Value.z = -0.f;
    other.m_kPoint3Value.z = 0.f;
    assert(active.IsEqual(&other));
    other.m_kPoint3Value.z = NAN;
    assert(!other.IsEqual(&other));

    auto* a = new Sample(2);
    auto* b = new Sample(6);
    NiPoint3 out;
    out.x = 99.f;
    assert(active.AddInterpolatorItem(a, 1.f, 0, 1.f) == 0);
    assert(!active.UpdatePoint3(-FLT_MAX, nullptr, out) && out.x == 99.f && a->time == -1.f);
    assert(active.UpdatePoint3(1.f, nullptr, out) && out.x == 2.f && !active.m_bValidValue);
    a->valid = false;
    assert(!active.UpdatePoint3(2.f, nullptr, out) && out.y == -FLT_MAX);
    a->valid = true;
    assert(active.AddInterpolatorItem(b, 3.f, 0, 1.f) == 1);
    assert(active.UpdatePoint3(3.f, nullptr, out) && active.m_bValidValue);
    assert(out.x == 5.f && out.y == -5.f && out.z == 10.f);
    b->valid = false;
    assert(active.UpdatePoint3(4.f, nullptr, out) && out.x == 2.f);
    a->valid = false;
    assert(!active.UpdatePoint3(5.f, nullptr, out) && !active.m_bValidValue && out.x == -FLT_MAX);
}

struct RotationSample final : NiInterpolator
{
    float w, x;
    bool valid = true;
    RotationSample(float w, float x) : w(w), x(x) {}
    bool UpdateQuaternion(float, NiObjectNET*, NiQuaternion& out) override
    {
        if (!valid) return false;
        out.m_fW = w;
        out.m_fX = x;
        out.m_fY = out.m_fZ = 0.f;
        return true;
    }
};

void checkRotationBlend()
{
    NiStream stream;
    NiPointer<NiObject> obj(NiBlendQuaternionInterpolator_CreateObject());
    auto* f = static_cast<NiBlendQuaternionInterpolator*>(obj.m_pObject);
    auto& q = f->m_kQuaternionValue;
    assert(f->GetRTTI() == &NiBlendQuaternionInterpolator::ms_RTTI && f->InterpolatorIsCorrectType(f));
    assert(q.m_fW == -FLT_MAX && q.m_fX == -FLT_MAX && q.m_fY == -FLT_MAX && q.m_fZ == -FLT_MAX);
    auto bytes = blendPayload(true), snapped = bytes;
    for (float v : {1.e-8f, -1.e-8f, -0.f, 2.e-8f}) put(bytes, v);
    for (float v : {0.f, 0.f, -0.f, 2.e-8f}) put(snapped, v);
    transfer(stream, *f, bytes, false, bytes.size());
    assert(q.m_fW == 1.e-8f && q.m_fX == -1.e-8f);
    transfer(stream, *f, snapped, true, snapped.size());
    assert(q.m_fW == 0.f && q.m_fX == 0.f && std::signbit(q.m_fY) && q.m_fZ == 2.e-8f);
    CloneTestTable map;
    CloningProcess process{&map};
    NiPointer<NiObject> copy(f->MakeClone(process));
    transfer(stream, *copy.m_pObject, snapped, true, snapped.size());

    NiBlendQuaternionInterpolator active, other;
    NiQuaternion out(1.f, 2.f, 3.f, 4.f);
    assert(!active.UpdateQuaternion(1.f, nullptr, out) && out.m_fX == 2.f && active.m_fLastTime == 1.f);
    char label[] = "q";
    auto* text = out.GetViewerString(label);
    assert(text && !std::strcmp(text, "q: (w=1,x=2,y=3,z=4)"));
    _NiFree_00aa10f0(text);
    active.m_kQuaternionValue.m_fW = 1.f;
    other.m_kQuaternionValue.m_fW = -1.f;
    assert(!active.IsEqual(&other));
    auto* a = new RotationSample(1.f, 0.f);
    auto* b = new RotationSample(-1.f, 0.f);
    assert(active.AddInterpolatorItem(a, 1.f, 0, 1.f) == 0);
    assert(!active.UpdateQuaternion(-FLT_MAX, nullptr, out) && out.m_fW == -FLT_MAX);
    assert(active.UpdateQuaternion(2.f, nullptr, out) && out.m_fW == 1.f);
    assert(active.AddInterpolatorItem(b, 1.f, 0, 1.f) == 1);
    assert(active.UpdateQuaternion(3.f, nullptr, out) && out.m_fW == 1.f && out.m_fX == 0.f);
    b->w = 0.f;
    b->x = 1.f;
    assert(active.UpdateQuaternion(4.f, nullptr, out));
    assert(std::fabs(out.m_fW - std::sqrt(0.5f)) < 1.e-6f && out.m_fX == out.m_fW);
    a->valid = false;
    assert(active.UpdateQuaternion(5.f, nullptr, out) && out.m_fW == 0.f && out.m_fX == 1.f);
    b->valid = false;
    assert(!active.UpdateQuaternion(6.f, nullptr, out) && out.m_fW == -FLT_MAX && out.m_fZ == -FLT_MAX);
}

void checkChildClone()
{
    NiPointer<NiBlendFloatInterpolator> parent(new NiBlendFloatInterpolator(false, 0.25f, 1));
    auto* child = new NiBlendFloatInterpolator;
    child->m_fFloatValue = 7.f;
    assert(parent->AddInterpolatorItem(child, 1.f, 3, 0.75f) == 0);
    parent->m_fSingleTime = 2.f;
    parent->m_pkInterpArray[0].m_fLastEvaluationTime = 8.f;
    CloneTestTable map;
    CloningProcess process{&map};
    NiPointer<NiObject> result(parent->MakeClone(process));
    auto* dest = static_cast<NiBlendFloatInterpolator*>(result.m_pObject);
    auto& item = dest->m_pkInterpArray[0];
    auto* copy = static_cast<NiBlendFloatInterpolator*>(item.m_spControllerInterpolator.m_pObject);
    assert(map.allocated == 2 && map.entries[0].m_val == dest && map.entries[1].m_val == copy);
    assert(copy != child && copy->m_fFloatValue == 7.f && copy->GetRefCount() == 1);
    assert(child->GetRefCount() == 1 && !dest->m_pkSingleInterpolator);
    assert(item.m_fLastEvaluationTime == 8.f && item.m_cPriority == 3 && item.m_fEaseSpinner == 0.75f);
    assert(dest->m_ucInterpCount == 1 && dest->m_ucSingleIdx == 0 && dest->m_fSingleTime == 2.f);
    // The single pointer is remapped only in ProcessClone. Even a matching
    // child by value does not make that borrowed pointer identical.
    assert(!parent->IsEqual(dest));
    dest->m_pkSingleInterpolator = copy;
    assert(!parent->IsEqual(dest));
    dest->m_pkSingleInterpolator = child;
    item.m_fLastEvaluationTime = -8.f;
    assert(parent->IsEqual(dest));
    item.m_cPriority = 4;
    assert(!parent->IsEqual(dest));
}

struct TestTargets
{
    NiBlendTransformInterpolator* m_pkBlendInterpolators = nullptr;
    NiAVObject** m_ppTargetObjects = nullptr;
    unsigned short m_usNumInterps = 0;
    void AllocateStorage(unsigned short);
    void ClearInterpolators();
};
#include "blend_storage_bodies.inl"

void checkTransformStorage()
{
    TestTargets targets;
    targets.AllocateStorage(0);
    targets.ClearInterpolators();
    assert(!targets.m_pkBlendInterpolators && !targets.m_ppTargetObjects);
    NiPointer<Sample> child(new Sample(2.f));
    const auto live = NiRefObject::ms_lObjectCount;
    targets.AllocateStorage(3);
    assert(targets.m_usNumInterps == 3 && NiRefObject::ms_lObjectCount == live + 3);
    auto** original = targets.m_ppTargetObjects;
    NiAVObject* guard = reinterpret_cast<NiAVObject*>(&targets);
    NiAVObject* pointers[] = {guard, guard, guard, guard, guard};
    for (unsigned i = 0; i < 3; ++i)
    {
        auto& slot = targets.m_pkBlendInterpolators[i];
        assert(slot.GetRefCount() == 1 && !original[i] && !slot.m_ucInterpCount);
        assert(slot.AddInterpolatorItem(child, 1.f, 0, 1.f) == 0);
    }
    assert(child->GetRefCount() == 4);
    targets.m_ppTargetObjects = pointers + 1;
    targets.ClearInterpolators();
    assert(child->GetRefCount() == 1 && NiRefObject::ms_lObjectCount == live + 3);
    assert(pointers[0] == guard && pointers[4] == guard && targets.m_ppTargetObjects == pointers + 1);
    for (unsigned i = 0; i < 3; ++i)
    {
        auto& slot = targets.m_pkBlendInterpolators[i];
        assert(slot.GetRefCount() == 1 && !pointers[i+1] && !slot.m_pkInterpArray);
        assert(slot.GetRTTI() == &NiBlendTransformInterpolator::ms_RTTI && slot.m_fLastTime == -FLT_MAX);
    }
    delete[] targets.m_pkBlendInterpolators;
    _NiFree_00aa10f0(original);
    assert(NiRefObject::ms_lObjectCount == live);
}

struct TransformSample final : NiInterpolator
{
    float time = -1.f;
    NiQuatTransform value;
    bool valid = true;
    bool IsTransformValueSupported() const override { return true; }
    bool UpdateTransform(float t, NiObjectNET*, NiQuatTransform& out) override
    {
        time = t;
        if (valid) out = value;
        return valid;
    }
};

void checkTransformUpdates()
{
    NiBlendTransformInterpolator active(false, 0.f, 3);
    NiQuatTransform out;
    out.m_kTranslate = 13.f;
    out.y = 14.f;
    out.m_kRotate = 15.f;
    out.qz = 16.f;
    assert(!active.UpdateTransform(0.f, nullptr, out) && active.m_fLastTime == 0.f && out.m_kTranslate == 13.f);
    auto* a = new TransformSample;
    assert(active.AddInterpolatorItem(a, 1.f, 0, 1.f) == 0);
    assert(!active.UpdateTransform(-FLT_MAX, nullptr, out) && a->time == -1.f && out.IsInvalid());
    assert(out.y == 14.f && out.m_kRotate == 15.f && out.qz == 16.f);
    // A single successful sample returns true even with no valid channels.
    assert(active.UpdateTransform(1.f, nullptr, out) && out.IsInvalid());
    auto& v = a->value;
    v.m_kTranslate = 2.f; v.y = 4.f; v.z = 6.f;
    v.m_kRotate = 0.f; v.qy = 0.f; v.qz = 3.f; v.qw = 4.f;
    assert(active.UpdateTransform(2.f, nullptr, out) && out.qz == .6f && out.qw == .8f);
    assert(out.m_fScale == -FLT_MAX && out.y == 4.f && a->time == 2.f);
    a->valid = false;
    assert(!active.UpdateTransform(3.f, nullptr, out) && out.IsInvalid() && out.y == 4.f && out.qw == .8f);
    a->valid = true;
    auto* b = new TransformSample;
    assert(active.AddInterpolatorItem(b, 3.f, 0, 1.f) == 1);
    v.m_kRotate = 1.f; v.qy = v.qz = v.qw = 0.f;
    auto& w = b->value;
    w.m_kRotate = -1.f; w.qy = w.qz = w.qw = 0.f;
    w.m_fScale = 8.f;
    assert(active.UpdateTransform(4.f, nullptr, out));
    assert(out.m_kTranslate == 2.f && out.y == 4.f && out.z == 6.f && out.m_fScale == 8.f);
    assert(out.m_kRotate == 1.f && out.qy == 0.f);
    w.m_kRotate = 0.f; w.qy = 1.f;
    w.m_kTranslate = 6.f; w.y = 8.f; w.z = 10.f;
    v.m_fScale = 4.f;
    assert(active.UpdateTransform(5.f, nullptr, out));
    assert(out.m_kTranslate == 5.f && out.y == 7.f && out.z == 9.f && out.m_fScale == 7.f);
    assert(std::fabs(out.qy - 3.f * out.m_kRotate) < 1.e-6f);
    b->valid = false;
    assert(active.UpdateTransform(6.f, nullptr, out) && out.m_kTranslate == 2.f && out.m_fScale == 4.f);
    a->valid = false;
    assert(!active.UpdateTransform(7.f, nullptr, out) && out.IsInvalid() && active.m_fLastTime == 7.f);
}

// Independent, clamped uniform Cox-de Boor reference for valid PC spans.
double basisWeight(int n, int i, int degree, double t)
{
    auto knot = [n](int k) { return double(std::clamp(k - 3, 0, n - 3)); };
    if (!degree) return t >= knot(i) && t < knot(i + 1) ? 1. : 0.;
    const double a = knot(i + degree) - knot(i);
    const double b = knot(i + degree + 1) - knot(i + 1);
    return (a ? (t - knot(i)) * basisWeight(n, i, degree - 1, t) / a : 0.) +
           (b ? (knot(i + degree + 1) - t) * basisWeight(n, i + 1, degree - 1, t) / b : 0.);
}

void checkSplineBasis()
{
    NiStream stream;
    for (int n : {4, 5, 6, 7, 8, 11, 16})
    {
        NiPointer<NiObject> obj(CreateNiBSplineBasisData());
        auto* basis = static_cast<NiBSplineBasisData*>(obj.m_pObject);
        auto& weights = basis->GetBSplineBasis();
        assert(basis->GetRTTI() == &NiBSplineBasisData::ms_RTTI);
        assert(weights.m_fLastTime == -1.f && !weights.m_iNumControlPoints);
        assert(!weights.m_iMinControlPoint && weights.m_iMaxControlPoint == 3);
        Bytes bytes;
        put(bytes, n);
        transfer(stream, *basis, bytes, false, bytes.size());
        transfer(stream, *basis, bytes, true, bytes.size());
        for (int step = 0; step <= 64; ++step)
        {
            float t = step / 64.f;
            int lo, hi;
            weights.Compute(t, lo, hi);
            assert(lo == std::min(n-4, int(t * (n-3))) && hi == lo + 3);
            for (int j = 0; j < 4; ++j)
            {
                double expected = step == 64 ? double(j == 3) : basisWeight(n, lo+j, 3, t * (n-3));
                assert(std::fabs(weights.m_afWeights[j] - expected) < .000002);
            }
        }
        CloneTestTable map;
        CloningProcess process{&map};
        NiPointer<NiObject> clone(basis->MakeClone(process));
        auto* copy = static_cast<NiBSplineBasisData*>(clone.m_pObject);
        assert(copy != basis && copy->IsEqual(basis));
        assert(!std::memcmp(&copy->GetBSplineBasis(), &weights, sizeof(weights)));
        int lo, hi;
        weights.Compute(0.f, lo, hi);
        weights.m_afWeights[0] = 7.f;
        weights.Compute(0.f, lo, hi);
        assert(weights.m_afWeights[0] == 7.f && !lo && hi == 3);
        weights.Compute(-0.f, lo, hi);
        assert(weights.m_afWeights[0] == 1.f && copy->GetBSplineBasis().m_fLastTime == 1.f);
    }
}

void checkSplineData()
{
    NiStream stream;
    Bytes bytes;
    put(bytes, 5u);
    for (float v : {99.f, 0.f, 1.f, 2.f, 3.f}) put(bytes, v);
    put(bytes, 5u);
    for (short v : {1337, -32767, -32767, 32767, 32767}) put(bytes, v);
    float* floats;
    short* compact;
    {
        NiPointer<NiObject> obj(NiBSplineData_CreateObject());
        auto* spline = static_cast<NiBSplineData*>(obj.m_pObject);
        assert(spline->GetRTTI() == &NiBSplineData::ms_RTTI);
        assert(!spline->m_pafControlPoints && !spline->m_pasCompactControlPoints);
        transfer(stream, *spline, bytes, false, bytes.size());
        transfer(stream, *spline, bytes, true, bytes.size());
        floats = spline->m_pafControlPoints;
        compact = spline->m_pasCompactControlPoints;
        assert(FnvMemory::Size(floats) >= 20 && FnvMemory::Size(compact) >= 10);
        CloneTestTable map;
        CloningProcess process{&map};
        assert(spline->MakeClone(process) == spline && spline->GetRefCount() == 1);
        NiBSplineData peer;
        assert(!peer.IsEqual(spline));
        transfer(stream, peer, bytes, false, bytes.size());
        peer.m_pafControlPoints[2] = 123.f;
        peer.m_pasCompactControlPoints[4] = 0;
        assert(peer.IsEqual(spline));
        NiBSplineBasisData basis;
        basis.GetBSplineBasis().m_iNumControlPoints = 4;
        float result[3] = {9.f, 9.f, 9.f};
        spline->CalculateSplineValue(.5f, result+1, 1, &basis, 1);
        assert(result[1] == 1.5f);
        spline->CalculateSplineValue(.5f, result+1, 1, &basis, 1, 4.f, 2.f);
        assert(result[1] == 4.f && result[0] == 9.f && result[2] == 9.f);
    }
    assert(!FnvMemory::Size(floats) && !FnvMemory::Size(compact));
    // The handle is a float offset, not a point index. A nonzero first
    // control point must add a dimension-scaled stride to that offset.
    for (unsigned width : {1u, 3u, 4u})
    {
        NiBSplineData sample;
        NiBSplineBasisData basis;
        basis.GetBSplineBasis().m_iNumControlPoints = 6;
        Bytes points;
        put(points, 2u + 6u*width);
        put(points, -99.f);
        put(points, -98.f);
        for (unsigned i = 0; i < 6; ++i)
            for (unsigned c = 0; c < width; ++c)
                put(points, float(10*i + c));
        put(points, 0u);
        transfer(stream, sample, points, false, points.size());
        for (float t : {0.f, .5f, 1.f})
        {
            float out[6] = {-1.f, -1.f, -1.f, -1.f, -1.f, -1.f};
            sample.CalculateSplineValue(t, out+1, width, &basis, 2);
            assert(out[0] == -1.f && out[1+width] == -1.f);
            for (unsigned c = 0; c < width; ++c)
                assert(std::fabs(out[1+c] - (50.f*t + c)) < .0001f);
        }
    }
    for (unsigned n : {2u, 14u, 26u, 36u})
    {
        NiBSplineData partial;
        transfer(stream, partial, bytes, false, n);
    }
    NiBSplineData empty;
    Bytes zeros(8, 0);
    transfer(stream, empty, zeros, false, zeros.size());
    transfer(stream, empty, zeros, true, zeros.size());
    std::puts("Win32 spline: clamped cubic weights, cache, clone, float/compact streams and releases passed");
}

void checkScalarSpline(bool compressed)
{
    NiStream input;
    auto* data = new NiBSplineData;
    auto* basis = new NiBSplineBasisData;
    assert(input.RegisterSaveObject(data) && input.RegisterSaveObject(basis));
    basis->GetBSplineBasis().m_iNumControlPoints = 4;
    Bytes controls;
    put(controls, 5u);
    for (float v : {90.f, 0.f, 2.f, 4.f, 6.f}) put(controls, v);
    put(controls, 5u);
    for (short v : {123, -32767, -32767, 32767, 32767}) put(controls, v);
    transfer(input, *data, controls, false, controls.size());

    auto factory = compressed ? NiBSplineCompFloatInterpolator_CreateObject : NiBSplineFloatInterpolator_CreateObject;
    NiPointer<NiObject> obj(factory());
    auto* track = static_cast<NiBSplineFloatInterpolator*>(obj.m_pObject);
    NiBSplineInterpolator* base = track;
    assert(base->IsFloatValueSupported() && !base->IsTransformValueSupported());
    assert(base->IsCompressed() == compressed && base->GetChannelCount() == 1);
    assert(base->GetDimension(0) == 1 && !base->GetDimension(1));
    assert(base->GetDegree(0) == 3 && !base->GetDegree(1));
    assert(base->GetChannelPosed(0) && !base->GetChannelPosed(1));
    assert(base->GetControlPointHandle(0) == 0xffff && !base->GetControlPointCount(0));
    assert(!base->CloneForTimeRange(0.f, 1.f));
    assert(base->m_fStartTime == FLT_MAX && base->m_fEndTime == -FLT_MAX);
    if (compressed)
    {
        auto* comp = static_cast<NiBSplineCompFloatInterpolator*>(track);
        assert(comp->GetRTTI() == &NiBSplineCompFloatInterpolator::ms_RTTI);
        assert(comp->m_afCompScalars[0] == FLT_MAX && comp->m_afCompScalars[1] == FLT_MAX);
    }
    else
        assert(track->GetRTTI() == &NiBSplineFloatInterpolator::ms_RTTI);

    Bytes record;
    put(record, 2.f); put(record, 6.f);
    put(record, 0u); put(record, 1u);
    put(record, 13.f); put(record, 1u);
    if (compressed) { put(record, 10.f); put(record, 2.f); }
    for (bool write : {false, true})
        assert(transfer(input, *track, record, write, record.size()) == unsigned(compressed));
    assert(base->m_spData.m_pObject == data && base->m_spBasisData.m_pObject == basis);
    assert(data->GetRefCount() == 2 && basis->GetRefCount() == 2);
    float first = FLT_MAX, last = -FLT_MAX;
    base->GetInterpolatorTimeRange(first, last);
    assert(first == 0.f && last == 0.f);
    base->GetInterpolatorTimeRange(first, last);
    assert(first == 2.f && last == 6.f);
    assert(base->GetAllocatedSize(0) == (compressed ? 8u : 16u) && !base->GetAllocatedSize(1));
    assert(base->GetControlPointCount(0) == 4 && !base->GetControlPointCount(1));
    assert(!base->GetChannelPosed(0));
    base->SetControlPointHandle(42, 1);
    assert(base->GetControlPointHandle(1) == 0xffff && base->GetControlPointHandle(0) == 1);
    base->SetControlPointHandle(0xffff, 0);
    float out = 0.f;
    assert(base->UpdateFloat(4.f, nullptr, out) && out == 13.f);
    base->SetControlPointHandle(1, 0);
    assert(base->UpdateFloat(4.f, nullptr, out) && out == 13.f); // cache wins
    assert(base->UpdateFloat(2.f, nullptr, out) && out == (compressed ? 8.f : 0.f));
    assert(base->UpdateFloat(4.f, nullptr, out) && out == (compressed ? 10.f : 3.f));
    assert(base->UpdateFloat(6.f, nullptr, out) && out == (compressed ? 12.f : 6.f));
    {
        CloneTestTable map;
        CloningProcess process{&map};
        NiPointer<NiObject> copy(base->MakeClone(process));
        auto* dest = static_cast<NiBSplineFloatInterpolator*>(copy.m_pObject);
        auto* clonedBasis = dest->m_spBasisData.m_pObject;
        assert(map.allocated == 2 && map.entries[0].m_val == dest && map.entries[1].m_val == clonedBasis);
        assert(dest->m_fLastTime == -FLT_MAX && dest->m_fFloatValue == out && base->IsEqual(dest));
        assert(dest->m_spData.m_pObject == data && data->GetRefCount() == 3);
        assert(clonedBasis && clonedBasis != basis && clonedBasis->GetRefCount() == 1);
        NiPointer<NiObject> next(base->MakeClone(process));
        auto* other = static_cast<NiBSplineFloatInterpolator*>(next.m_pObject);
        assert(map.allocated == 2 && other->m_spBasisData.m_pObject == clonedBasis);
        assert(clonedBasis->GetRefCount() == 2 && data->GetRefCount() == 4);
        assert(other->UpdateFloat(2.f, nullptr, out) && out == (compressed ? 8.f : 0.f));
        assert(basis->GetBSplineBasis().m_fLastTime == 1.f);
        dest->m_fEndTime = 7.f;
        assert(!base->IsEqual(dest));
        dest->m_fEndTime = 6.f;
        dest->m_spData = static_cast<NiBSplineData*>(nullptr);
        assert(base->IsEqual(dest));
        dest->m_kFloatCPHandle = 2;
        assert(!base->IsEqual(dest));
        if (compressed)
        {
            dest->m_kFloatCPHandle = 1;
            static_cast<NiBSplineCompFloatInterpolator*>(dest)->m_afCompScalars[1] = -2.f;
            assert(!base->IsEqual(dest));
        }
    }
    assert(data->GetRefCount() == 2 && basis->GetRefCount() == 2);
    for (unsigned length : {3u, 10u, 15u, 17u, unsigned(record.size()-1)})
    {
        NiPointer<NiObject> partial(factory());
        transfer(input, *partial.m_pObject, record, false, length);
    }
    NiStream output;
    assert(track->RegisterStreamables(output) && !track->RegisterStreamables(output));
    assert(output.GetLoadedObject(0) == track && output.GetLoadedObject(1) == data && output.GetLoadedObject(2) == basis);
}

void checkPointSpline(bool compressed)
{
    NiStream input;
    auto* data = new NiBSplineData;
    auto* basis = new NiBSplineBasisData;
    assert(input.RegisterSaveObject(data) && input.RegisterSaveObject(basis));
    basis->GetBSplineBasis().m_iNumControlPoints = 4;
    Bytes controls;
    put(controls, 13u);
    put(controls, -99.f);
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 3; ++j)
            put(controls, float(2*i + 10*j));
    put(controls, 13u);
    put<short>(controls, 888);
    for (int i = 0; i < 4; ++i)
        for (short v : {i < 2 ? -32767 : 32767, 0, i < 2 ? 32767 : -32767})
            put(controls, v);
    transfer(input, *data, controls, false, controls.size());

    auto factory = compressed ? NiBSplineCompPoint3Interpolator_CreateObject : NiBSplinePoint3Interpolator_CreateObject;
    NiPointer<NiObject> obj(factory());
    auto* track = static_cast<NiBSplinePoint3Interpolator*>(obj.m_pObject);
    NiBSplineInterpolator* base = track;
    assert(base->IsPoint3ValueSupported() && !base->IsFloatValueSupported());
    assert(base->IsCompressed() == compressed && base->GetChannelCount() == 1);
    assert(base->GetChannelPosed(0) && !base->GetChannelPosed(1));
    assert(base->GetDimension(0) == 3 && !base->GetDimension(1));
    assert(base->GetDegree(0) == 3 && !base->GetDegree(1));
    assert(base->GetControlPointHandle(0) == 0xffff && !base->GetControlPointCount(0));
    if (compressed)
    {
        auto* comp = static_cast<NiBSplineCompPoint3Interpolator*>(track);
        assert(comp->GetRTTI() == &NiBSplineCompPoint3Interpolator::ms_RTTI);
        assert(comp->m_afCompScalars[0] == FLT_MAX && comp->m_afCompScalars[1] == FLT_MAX);
    }
    else
        assert(track->GetRTTI() == &NiBSplinePoint3Interpolator::ms_RTTI);
    Bytes record;
    put(record, 2.f); put(record, 6.f);
    put(record, 0u); put(record, 1u);
    put(record, -1.f); put(record, -2.f); put(record, -3.f); put(record, 1u);
    if (compressed) { put(record, 10.f); put(record, 2.f); }
    for (bool write : {false, true})
        assert(transfer(input, *track, record, write, record.size()) == unsigned(compressed));
    assert(base->GetControlPointCount(0) == 4 && !base->GetChannelPosed(0));
    assert(base->GetAllocatedSize(0) == (compressed ? 24u : 48u));
    base->SetControlPointHandle(0xffff, 0);
    NiPoint3 value;
    assert(base->UpdatePoint3(2.f, nullptr, value) && value.x == -1 && value.y == -2 && value.z == -3);
    base->SetControlPointHandle(1, 0);
    base->SetControlPointHandle(13, 1);
    assert(base->GetControlPointHandle(0) == 1 && base->GetControlPointHandle(1) == 0xffff);
    assert(base->UpdatePoint3(2.f, nullptr, value) && value.z == -3);
    assert(base->UpdatePoint3(4.f, nullptr, value));
    assert(value.x == (compressed ? 10 : 3) && value.y == (compressed ? 10 : 13) && value.z == (compressed ? 10 : 23));
    assert(base->UpdatePoint3(6.f, nullptr, value));
    assert(value.x == (compressed ? 12 : 6) && value.y == (compressed ? 10 : 16) && value.z == (compressed ? 8 : 26));
    {
        CloneTestTable map;
        CloningProcess process{&map};
        NiPointer<NiObject> copy(base->MakeClone(process));
        auto* dest = static_cast<NiBSplinePoint3Interpolator*>(copy.m_pObject);
        assert(map.allocated == 2 && dest->m_spData.m_pObject == data && dest->m_spBasisData.m_pObject != basis);
        assert(dest->m_fLastTime == -FLT_MAX && dest->m_kPoint3CPHandle == 1);
        assert(!std::memcmp(&dest->m_kPoint3Value, &value, sizeof(value)) && base->IsEqual(dest));
        dest->m_kPoint3Value.y = -8.f;
        assert(!base->IsEqual(dest));
        assert(dest->UpdatePoint3(2.f, nullptr, value));
        assert(value.x == (compressed ? 8 : 0) && value.y == 10 && value.z == (compressed ? 12 : 20));
        assert(basis->GetBSplineBasis().m_fLastTime == 1.f);
    }
    assert(data->GetRefCount() == 2 && basis->GetRefCount() == 2);
    for (unsigned length : {18u, 22u, 26u, 30u, unsigned(record.size()-1)})
    {
        NiPointer<NiObject> partial(factory());
        transfer(input, *partial.m_pObject, record, false, length);
    }
}

void checkSplineColorCopy()
{
    // A51A60: exact RGBA bits and handle; +30 and the compact coefficients
    // are not part of this copy. A missing source basis leaves the old one.
    NiBSplineColorInterpolator src;
    NiBSplineCompColorInterpolator dst;
    NiPointer<NiBSplineData> original(new NiBSplineData), shared(new NiBSplineData);
    NiPointer<NiBSplineBasisData> previous(new NiBSplineBasisData), basis(new NiBSplineBasisData);
    src.m_spData = shared.m_pObject;
    src.m_fStartTime = -2.f;
    src.m_fEndTime = 17.f;
    dst.m_spData = original.m_pObject;
    dst.m_spBasisData = previous.m_pObject;
    const unsigned rgba[] = {0x7f812345, 0x80000000, 0x7fc01234, 0xff800000};
    std::memcpy(&src.m_kColorAValue, rgba, 16);
    src.m_kColorACPHandle = 0xdeadbeef;
    src.m_kBasisHandle = 31;
    dst.m_kBasisHandle = 17;
    dst.m_afOffsetAndHalfRange[0] = 7.f;
    dst.m_afOffsetAndHalfRange[1] = 8.f;
    CloneTestTable map;
    CloningProcess process{&map};
    src.CopyTo(&dst, process);
    assert(map.allocated == 1 && map.entries[0].m_val == &dst);
    assert(original->GetRefCount() == 1 && shared->GetRefCount() == 3);
    assert(dst.m_spData.m_pObject == shared.m_pObject && dst.m_fStartTime == -2 && dst.m_fEndTime == 17);
    assert(dst.m_spBasisData.m_pObject == previous.m_pObject && previous->GetRefCount() == 2);
    src.m_spBasisData = basis.m_pObject;
    src.CopyTo(&dst, process);
    src.CopyTo(&dst, process);
    auto* clone = dst.m_spBasisData.m_pObject;
    assert(map.allocated == 2 && clone == map.entries[1].m_val && clone != basis.m_pObject);
    assert(previous->GetRefCount() == 1 && clone->GetRefCount() == 1 && shared->GetRefCount() == 3);
    assert(!std::memcmp(&dst.m_kColorAValue, rgba, 16) && dst.m_kColorACPHandle == 0xdeadbeef);
    assert(dst.m_kBasisHandle == 17 && dst.m_afOffsetAndHalfRange[0] == 7 && dst.m_afOffsetAndHalfRange[1] == 8);
    src.m_spData = static_cast<NiBSplineData*>(nullptr);
    src.CopyTo(&dst, process);
    assert(shared->GetRefCount() == 1 && !dst.m_spData.m_pObject);
}

void checkColorSpline(bool compressed)
{
    NiStream input;
    auto* data = new NiBSplineData;
    auto* basis = new NiBSplineBasisData;
    assert(input.RegisterSaveObject(data) && input.RegisterSaveObject(basis));
    basis->GetBSplineBasis().m_iNumControlPoints = 4;
    Bytes controls;
    put(controls, 17u);
    put(controls, 98.f);
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            put(controls, float(2*i + 10*j));
    put(controls, 17u);
    put<short>(controls, 999);
    for (int i = 0; i < 4; ++i)
        for (short v : {-32767, 0, 32767, i < 2 ? -32767 : 32767})
            put(controls, v);
    transfer(input, *data, controls, false, controls.size());

    auto factory = compressed ? NiBSplineCompColorInterpolator_CreateObject : NiBSplineColorInterpolator_CreateObject;
    NiPointer<NiObject> obj(factory());
    auto* track = static_cast<NiBSplineColorInterpolator*>(obj.m_pObject);
    NiBSplineInterpolator* base = track;
    assert(base->IsColorAValueSupported() && !base->IsPoint3ValueSupported());
    assert(base->GetChannelCount() == 1 && base->IsCompressed() == compressed);
    assert(base->GetDegree(0) == 3 && base->GetDimension(0) == 4 && !base->GetDimension(1));
    assert(base->GetChannelPosed(0) && !base->GetChannelPosed(1));
    assert(track->m_kColorAValue == NiColorA(0,0,0,0) && track->m_kColorACPHandle == 0xffff);
    track->m_kBasisHandle = 0xabababab;
    Bytes record;
    put(record, 2.f); put(record, 6.f);
    put(record, 0u); put(record, 1u);
    for (float v : {-1.f, -2.f, -3.f, -4.f}) put(record, v);
    put(record, 1u);
    if (compressed) { put(record, 10.f); put(record, 2.f); }
    for (bool write : {false, true})
        assert(transfer(input, *track, record, write, record.size()) == unsigned(compressed));
    assert(track->m_kBasisHandle == 0xabababab && base->GetControlPointHandle(0) == 1);
    assert(base->GetAllocatedSize(0) == (compressed ? 32u : 64u) && !base->GetChannelPosed(0));
    NiColorA value;
    base->SetControlPointHandle(0xffff, 0);
    assert(base->UpdateColorA(2.f, nullptr, value) && value == NiColorA(-1,-2,-3,-4));
    base->SetControlPointHandle(1, 0);
    assert(base->UpdateColorA(2.f, nullptr, value) && value.a == -4.f);
    assert(base->UpdateColorA(4.f, nullptr, value));
    assert(value == (compressed ? NiColorA(8,10,12,10) : NiColorA(3,13,23,33)));
    {
        CloneTestTable map;
        CloningProcess process{&map};
        NiPointer<NiObject> copy(base->MakeClone(process));
        auto* dest = static_cast<NiBSplineColorInterpolator*>(copy.m_pObject);
        assert(map.allocated == 2 && dest->m_spData.m_pObject == data && dest->m_spBasisData.m_pObject != basis);
        assert(dest->m_kColorAValue == value && dest->m_kColorACPHandle == 1 && base->IsEqual(dest));
        dest->m_kColorAValue.a += 1.f;
        assert(!base->IsEqual(dest));
        assert(dest->UpdateColorA(6.f, nullptr, value));
        assert(value == (compressed ? NiColorA(8,10,12,12) : NiColorA(6,16,26,36)));
        assert(basis->GetBSplineBasis().m_fLastTime == .5f);
    }
    assert(data->GetRefCount() == 2 && basis->GetRefCount() == 2);
    for (unsigned length : {33u, unsigned(record.size()-1)})
    {
        NiPointer<NiObject> partial(factory());
        transfer(input, *partial.m_pObject, record, false, length);
    }
}

void checkTransformSpline(bool compressed)
{
    NiStream input;
    auto* data = new NiBSplineData;
    auto* basis = new NiBSplineBasisData;
    assert(input.RegisterSaveObject(data) && input.RegisterSaveObject(basis));
    basis->GetBSplineBasis().m_iNumControlPoints = 4;
    // Non-overlapping translation, WXYZ and scale blocks at handles 1, 13 and 29.
    Bytes controls;
    put(controls, 33u);
    put(controls, 999.f);
    for (int i = 0; i < 4; ++i)
        for (float v : {2.f * i, 10.f, 20.f}) put(controls, v);
    for (int i = 0; i < 4; ++i)
        for (float v : {.5f, -.5f, .5f, 0.f}) put(controls, v);
    for (int i = 0; i < 4; ++i) put(controls, 2.f * i);
    put(controls, 33u);
    put<short>(controls, 999);
    for (int i = 0; i < 4; ++i)
        for (short v : {i < 2 ? -32767 : 32767, 0, -32767}) put(controls, v);
    for (int i = 0; i < 4; ++i)
        for (short v : {32767, -32767, 32767, 0}) put(controls, v);
    for (int i = 0; i < 4; ++i) put<short>(controls, i < 2 ? 32767 : -32767);
    transfer(input, *data, controls, false, controls.size());

    auto factory = compressed ? NiBSplineCompTransformInterpolator_CreateObject : NiBSplineTransformInterpolator_CreateObject;
    NiPointer<NiObject> obj(factory());
    auto* track = static_cast<NiBSplineTransformInterpolator*>(obj.m_pObject);
    NiBSplineInterpolator* base = track;
    assert(base->IsTransformValueSupported() && !base->IsFloatValueSupported());
    assert(base->GetChannelCount() == 3 && base->IsCompressed() == compressed);
    assert(base->GetDimension(0) == 3 && base->GetDimension(1) == 4 && base->GetDimension(2) == 1);
    for (unsigned short i = 0; i < 4; ++i)
    {
        assert(!base->GetChannelPosed(i) && base->GetControlPointHandle(i) == 0xffff);
        assert(base->GetDegree(i) == (i == 3 ? 0 : 3));
    }
    if (compressed)
        for (float v : static_cast<NiBSplineCompTransformInterpolator*>(track)->m_afCompScalars)
            assert(v == FLT_MAX);
    NiQuatTransform out;
    track->m_kTransformValue.m_kRotate = 1.f;
    assert(!base->UpdateTransform(1.f, nullptr, out) && out.IsInvalid() && out.m_kRotate == 1.f);
    assert(track->m_fLastTime == -FLT_MAX && !base->GetChannelPosed(1));
    track->m_kTransformValue.qy = 0.f;
    assert(base->GetChannelPosed(1) && base->UpdateTransform(1.f, nullptr, out));
    assert(track->m_fLastTime == 1.f && out.qy == 0.f);
    Bytes record;
    put(record, 2.f); put(record, 6.f);
    put(record, 0u); put(record, 1u);
    for (float v : {7.f, 8.f, 9.f, 1.f, 0.f, 0.f, 0.f, 8.f}) put(record, v);
    for (unsigned h : {1u, 13u, 29u}) put(record, h);
    if (compressed)
        for (float v : {10.f, 2.f, 0.f, .5f, 3.f, 1.f}) put(record, v);
    for (bool write : {false, true})
        transfer(input, *track, record, write, record.size());
    assert(base->GetAllocatedSize(1) == (compressed ? 32 : 64));
    base->SetControlPointHandle(0xffff, 2);
    assert(base->GetChannelPosed(2) && !base->GetChannelPosed(0));
    assert(base->UpdateTransform(2.f, nullptr, out) && out.m_fScale == 8);
    base->SetControlPointHandle(29, 2);
    assert(base->UpdateTransform(2.f, nullptr, out) && out.m_fScale == 8);
    assert(base->UpdateTransform(4.f, nullptr, out));
    assert(out.m_kTranslate == (compressed ? 10 : 3) && out.y == 10 && out.z == (compressed ? 8 : 20));
    assert(out.m_fScale == 3 && out.m_kRotate > .57f && out.m_kRotate < .58f);
    assert(out.qy == -out.m_kRotate && out.qz == out.m_kRotate && out.qw == 0);
    {
        NiViewerStringsArray lines(0, 2);
        base->GetViewerStrings(&lines);
        assert(lines.m_usSize >= 8 + unsigned(compressed));
        const unsigned end = lines.m_usSize - unsigned(compressed);
        assert(!std::strcmp(lines.m_pBase[end-8], "--- NiBSplineTransformInterpolator ---"));
        assert(!std::strcmp(lines.m_pBase[end-7], "--- NiQuatTransform ---"));
        assert(std::strstr(lines.m_pBase[end-6], "m_kTranslate"));
        assert(std::strstr(lines.m_pBase[end-5], "m_kRotate"));
        assert(!std::strcmp(lines.m_pBase[end-4], "m_fScale = 3"));
        assert(!std::strcmp(lines.m_pBase[end-3], "m_kTransCPHandle = 1"));
        assert(!std::strcmp(lines.m_pBase[end-2], "m_kRotCPHandle = 13"));
        assert(!std::strcmp(lines.m_pBase[end-1], "m_kScaleCPHandle = 29"));
        if (compressed)
            assert(!std::strcmp(lines.m_pBase[end], "--- NiBSplineCompTransformInterpolator ---"));
        for (unsigned i = 0; i < lines.m_usSize; ++i)
            _NiFree_00aa10f0(const_cast<char*>(lines.m_pBase[i]));
    }

    {
        CloneTestTable map;
        CloningProcess process{&map};
        NiPointer<NiObject> copy(base->MakeClone(process));
        auto* dest = static_cast<NiBSplineTransformInterpolator*>(copy.m_pObject);
        assert(map.allocated == 2 && dest->m_spData.m_pObject == data && dest->m_spBasisData.m_pObject != basis);
        assert(dest->m_fLastTime == -FLT_MAX && base->IsEqual(dest));
        assert(!std::memcmp(&dest->m_kTransformValue, &out, sizeof(out)));
        assert(dest->UpdateTransform(6.f, nullptr, out) && !base->IsEqual(dest));
        assert(out.m_fScale == (compressed ? 2 : 6) && out.m_kTranslate == (compressed ? 12 : 6));
        assert(basis->GetBSplineBasis().m_fLastTime == .5f);
    }
    assert(data->GetRefCount() == 2 && basis->GetRefCount() == 2);
    for (unsigned length : {17u, 47u, 50u, 55u, unsigned(record.size()-1)})
    {
        NiPointer<NiObject> partial(factory());
        transfer(input, *partial.m_pObject, record, false, length);
    }
}

void checkTreadTrack()
{
    NiStream input;
    NiPointer<NiObject> obj(CreateTreadTrack());
    auto* track = static_cast<BSTreadTransfInterpolator*>(obj.m_pObject);
    assert(track->GetRTTI() == &BSTreadTransfInterpolator::ms_RTTI);
    assert(!track->Links && !track->uiNumLinks && !track->spLerpData.m_pObject);
    assert(track->GetKeyChannelCount() == 1 && !track->GetColorKeyCount(0));
    assert(!track->GetChannelKeys(0) && !track->ChannelType(0) && !track->ChannelPosed(0));
    assert(track->ChannelContent(0) == 0 && track->ChannelContent(1) == 6);
    assert(track->IsTransformValueSupported() && track->m_fLastTime == -FLT_MAX);
    assert(FnvKeys::RegisterTrack(1));
    auto* data = new NiFloatData;
    assert(input.RegisterSaveObject(data));
    Bytes keys;
    put(keys, 3u);
    put(keys, 1u);
    for (float v : {0.f, 0.f, 1.f, 1.f, 2.f, .5f}) put(keys, v);
    transfer(input, *data, keys, false, keys.size());
    NiFixedString left("TreadL"), right("TreadR");
    assert(input.RegisterFixedString(left) && input.RegisterFixedString(right));
    Bytes bytes;
    put(bytes, 2u);
    for (unsigned i = 0; i < 2; ++i)
    {
        put(bytes, i);
        for (unsigned j = 0; j < 16; ++j) put(bytes, float(1 + 16 * i + j));
    }
    put(bytes, 0u);
    transfer(input, *track, bytes, false, bytes.size());
    assert(track->uiNumLinks == 2 && track->Links[0].name.m_kHandle == left.m_kHandle);
    assert(track->Links[1].name.m_kHandle == right.m_kHandle && track->Links[1].second.m_fScale == 32.f);
    assert(track->spLerpData.m_pObject == data && data->GetRefCount() == 2);
    assert(track->GetColorKeyCount(0) == 3 && track->GetColorKeySize(0) == 8 && track->ChannelType(0) == 1);
    assert(track->GetChannelKeys(0) && !track->GetChannelKeys(1) && !track->ChannelPosed(0));
    assert(!track->GetColorKeyCount(1) && !track->GetColorKeySize(1) && !track->ChannelType(1));
    transfer(input, *track, bytes, true, bytes.size());
    NiStream output;
    assert(track->RegisterStreamables(output) && !track->RegisterStreamables(output));
    assert(output.GetLoadedObject(0) == track && output.GetLoadedObject(1) == data);
    bytes[bytes.size()-4] = 1; // output IDs: self, then the shared data
    transfer(output, *track, bytes, true, bytes.size());

    BSBlendTreadTransfInterpolator blend;
    assert(blend.InterpolatorIsCorrectType(track));
    assert(blend.AddInterpolatorItem(track, 1.f, 0, 1.f) == 0);
    NiQuatTransform out;
    out.m_kTranslate = 13.f;
    out.m_fScale = 4.f;
    assert(blend.UpdateTransform(1.f, nullptr, out) && blend.fCurrLerp == 1.f);
    assert(blend.UpdateTransform(1.5f, nullptr, out) && blend.fCurrLerp == .75f);
    assert(track->uiLastLerpIdx == 1 && track->fDiffLerp == -.25f);
    assert(out.m_kTranslate == 13.f && out.m_fScale == 4.f && out.qy == -FLT_MAX);
    const auto references = data->GetRefCount();
    {
        CloneTestTable map;
        CloningProcess process{&map};
        NiPointer<NiObject> copy(track->MakeClone(process));
        auto* dest = static_cast<BSTreadTransfInterpolator*>(copy.m_pObject);
        assert(dest->Links != track->Links && dest->uiNumLinks == 2);
        assert(dest->Links[1].name.m_kHandle == right.m_kHandle);
        assert(dest->Links[0].first.m_kTranslate == 1.f && dest->Links[0].second.m_kTranslate == 9.f);
        assert(dest->Links[1].first.m_kTranslate == 17.f && dest->Links[1].second.m_fScale == 32.f);
        dest->Links[0].first.m_kTranslate = 15.f;
        assert(track->Links[0].first.m_kTranslate == 1.f && track->IsEqual(dest));
        assert(dest->spLerpData.m_pObject == data && data->GetRefCount() == references + 1);
        assert(dest->fCurrLerp == .75f && dest->fDiffLerp == -.25f);
        assert(!dest->uiLastLerpIdx && dest->m_fLastTime == -FLT_MAX);
    }
    assert(data->GetRefCount() == references);
    // Time and value both decrease, so the child crosses the seam.
    assert(blend.UpdateTransform(.25f, nullptr, out) && blend.fCurrLerp == .25f);
    assert(!track->uiLastLerpIdx && track->fDiffLerp == .5f);
    assert(blend.UpdateTransform(.125f, nullptr, out) && blend.fCurrLerp == .125f);
    assert(track->fDiffLerp == .875f && track->m_fLastTime == .125f);
    data->ReplaceAnim(nullptr, 0, NiAnimationKey::NOINTERP);
    assert(track->UpdateTransform(3.f, nullptr, out) && track->m_fLastTime == 3.f);
    assert(track->fDiffLerp == .875f && track->fCurrLerp == .125f);
    for (auto length : {3u, 15u, 117u, unsigned(bytes.size()-1)})
    {
        BSTreadTransfInterpolator partial;
        transfer(input, partial, bytes, false, length);
        assert(!partial.spLerpData.m_pObject);
    }
    std::puts("Win32 tread track: real phase sampling, links, clone and two-transform round trip passed");
}

void checkTreadBlend()
{
    NiPointer<NiObject> obj(BSBlendTreadTransfInterpolator_CreateObject());
    auto* tread = static_cast<BSBlendTreadTransfInterpolator*>(obj.m_pObject);
    assert(tread->GetRTTI() == &BSBlendTreadTransfInterpolator::ms_RTTI);
    assert(!tread->IsTransformValueSupported() && !tread->InterpolatorIsCorrectType(tread));
    NiStream stream;
    auto current = blendPayload(true);
    transfer(stream, *tread, current, false, current.size());
    tread->fCurrLerp = .875f;
    CloneTestTable map;
    CloningProcess process{&map};
    NiPointer<NiObject> copy(tread->MakeClone(process));
    assert(copy->GetRTTI() == tread->GetRTTI());
    assert(static_cast<BSBlendTreadTransfInterpolator*>(copy.m_pObject)->fCurrLerp == .875f);
    transfer(stream, *copy.m_pObject, current, true, current.size());

    BSBlendTreadTransfInterpolator active;
    // A370A0 initializes only the pointer in unused managed slots. Compare
    // two empty arrays so the only difference is the phase, not stale weights.
    BSBlendTreadTransfInterpolator differentPhase;
    differentPhase.fCurrLerp = .125f;
    assert(active.IsEqual(&differentPhase));
    NiQuatTransform out;
    out.m_kTranslate = 12.f;
    out.y = 13.f;
    assert(!active.UpdateTransform(1.f, nullptr, out) && out.m_kTranslate == 12.f && active.m_fLastTime == 1.f);
    auto* a = new TreadSample;
    assert(active.InterpolatorIsCorrectType(a));
    assert(active.AddInterpolatorItem(a, 1.f, 0, 1.f) == 0);
    active.m_uFlags |= 1;
    assert(!active.UpdateTransform(2.f, nullptr, out) && out.IsInvalid() && out.y == 13.f && a->time == -1.f);
    active.m_fSingleTime = 8.f;
    a->writeRotation = true;
    a->fDiffLerp = 1.f;
    assert(active.UpdateTransform(3.f, nullptr, out) && active.fCurrLerp == 1.f);
    assert(a->time == 8.f && active.m_fLastTime == 3.f && out.qz == .6f && out.qw == .8f);
    a->fDiffLerp = 1.5f;
    assert(active.UpdateTransform(4.f, nullptr, out) && active.fCurrLerp == 1.5f); // wrap once
    a->fDiffLerp = -1.75f;
    assert(active.UpdateTransform(5.f, nullptr, out) && active.fCurrLerp == .75f);
    a->success = false;
    assert(!active.UpdateTransform(6.f, nullptr, out) && out.IsInvalid() && active.fCurrLerp == .75f);

    auto* b = new TreadSample;
    assert(active.AddInterpolatorItem(b, 3.f, 0, 1.f) == 1);
    auto* items = active.m_pkInterpArray;
    items[0].m_fLastEvaluationTime = 21.f;
    items[1].m_fLastEvaluationTime = 22.f;
    b->fDiffLerp = .5f;
    // One failed child: retain the other's .75 weight, no rescaling.
    assert(active.UpdateTransform(7.f, nullptr, out) && out.IsInvalid() && out.y == 13.f);
    assert(active.fCurrLerp == .125f && a->time == 21.f && b->time == 22.f);
    a->success = true;
    a->fDiffLerp = -.5f;
    assert(active.UpdateTransform(8.f, nullptr, out) && active.fCurrLerp == .375f);
    items[0].m_fLastEvaluationTime = items[1].m_fLastEvaluationTime = -FLT_MAX;
    assert(active.UpdateTransform(9.f, nullptr, out) && active.fCurrLerp == .375f && active.m_fLastTime == 9.f);
}

void checkTreadStorage()
{
    const auto live = NiRefObject::ms_lObjectCount;
    TargetA35 targets{};
    targets.BSMultiTargetTreadTransfController_AllocateStorage(0, 2);
    assert(!targets.count && targets.nodeCount == 2 && !targets.entries && !targets.nodes);
    targets.BSMultiTargetTreadTransfController_AllocateStorage(3, 2);
    assert(targets.count == 3 && targets.nodeCount == 2);
    assert(targets.nodes[0] != targets.nodes[1]);
    for (unsigned i = 0; i < targets.nodeCount; ++i)
        for (auto word : targets.nodes[i]->words) assert(!word);
    NiPointer<TreadSample> child(new TreadSample);
    for (unsigned i = 0; i < targets.count; ++i)
    {
        auto& slot = targets.entries[i];
        assert(slot.GetRefCount() == 1 && slot.fCurrLerp == 0.f && !slot.m_pkInterpArray);
        assert(slot.GetRTTI() == &BSBlendTreadTransfInterpolator::ms_RTTI);
        assert(slot.AddInterpolatorItem(child.m_pObject, 1.f, 0, 1.f) == 0);
    }
    assert(child->GetRefCount() == 4);
    ReleaseTreadStorage(targets.entries, targets.nodes, targets.nodeCount);
    assert(child->GetRefCount() == 1 && NiRefObject::ms_lObjectCount == live + 1);
}

void checkTransformStream()
{
    NiStream stream;
    NiPointer<NiObject> obj(NiBlendTransformInterpolator_CreateObject());
    auto* blend = static_cast<NiBlendTransformInterpolator*>(obj.m_pObject);
    assert(blend->GetRTTI() == &NiBlendTransformInterpolator::ms_RTTI);
    NiBlendFloatInterpolator scalar;
    assert(blend->InterpolatorIsCorrectType(blend) && !blend->InterpolatorIsCorrectType(&scalar));
    auto current = blendPayload(true);
    transfer(stream, *obj.m_pObject, current, false, current.size());
    CloneTestTable map;
    CloningProcess process{&map};
    NiPointer<NiObject> copy(obj->MakeClone(process));
    assert(copy->GetRTTI() == blend->GetRTTI());
    transfer(stream, *copy.m_pObject, current, true, current.size());

    for (unsigned version : {0x0a01006du, 0x0a01006eu})
    {
        stream.m_uiNifFileVersion = version;
        const bool wide = version < 0x0a01006e;
        Bytes record;
        put(record, 0u); // NiObject group
        if (wide) { put<unsigned short>(record, 0); put<unsigned short>(record, 4); }
        else put<unsigned char>(record, 0);
        put<unsigned char>(record, 1);
        put(record, .375f);
        put<unsigned char>(record, 0);
        if (wide) { put<unsigned short>(record, 0); put<unsigned short>(record, 0xffff); }
        else { put<unsigned char>(record, 0); put<unsigned char>(record, 0xff); }
        put(record, 0xffffffffu);
        put(record, 9.f);
        if (wide) { put(record, INT_MIN); put(record, -5); }
        else { put<char>(record, -128); put<char>(record, -5); }
        const auto end = record.size();
        if (wide)
        {
            for (int i = 0; i < 8; ++i) put(record, static_cast<float>(i));
            for (int i = 0; i < 3; ++i) put<unsigned char>(record, 1);
            for (unsigned cut = end; cut < record.size(); ++cut)
                transfer(stream, *blend, record, false, cut);
        }
        transfer(stream, *blend, record, false, record.size());
        assert(blend->m_fWeightThreshold == .375f && blend->m_fSingleTime == 9.f);
        assert(blend->m_cNextHighPriority == -5 && blend->m_ucArraySize == 0);
    }
}

void checkLegacy()
{
    NiStream stream;
    stream.m_uiNifFileVersion = 0x0a01006d;
    PayloadBlend blend(false, 0.f, 0);
    Bytes record;
    put(record, 0u); // Old NiObject group ID.
    put<unsigned short>(record, 1);
    put<unsigned short>(record, 4); // Legacy growth increment.
    put(record, 0xffffffffu);
    put(record, 0.125f);
    put(record, 0.25f);
    put(record, INT_MIN);
    put(record, 0.5f);
    put<unsigned char>(record, 0);
    put(record, 0.75f);
    put<unsigned char>(record, 1);
    put<unsigned short>(record, 0);
    put<unsigned short>(record, 0xffff);
    put(record, 0xffffffffu);
    put(record, 8.f);
    put(record, INT_MIN);
    put(record, -13);
    transfer(stream, blend, record, false, record.size());
    assert(blend.m_ucArraySize == 1 && blend.m_ucSingleIdx == 0xff);
    assert(blend.m_pkInterpArray[0].m_cPriority == -128);
    assert(blend.m_uFlags == 2 && blend.m_fWeightThreshold == 0.75f);
    assert(blend.m_cHighPriority == -128 && blend.m_cNextHighPriority == -13);
    assert(blend.m_fSingleTime == 8.f);
}

struct AccumSample final : NiInterpolator
{
    std::vector<float> times;
    bool IsTransformValueSupported() const override { return true; }
    void GetInterpolatorTimeRange(float& lo, float& hi) const override { lo = 0.f; hi = 10.f; }
    bool UpdateTransform(float t, NiObjectNET*, NiQuatTransform& out) override
    {
        times.push_back(t);
        out.m_kTranslate = t;
        out.y = out.z = out.qy = out.qz = out.qw = 0.f;
        out.m_kRotate = out.m_fScale = 1.f;
        return true;
    }
};

void checkAccumulation()
{
    NiPointer<NiObject> object(NiBlendAccumTransformInterpolator_CreateObject());
    auto* blend = static_cast<Accumulated*>(object.m_pObject);
    assert(blend->GetRTTI() == &Accumulated::ms_RTTI && blend->IsTransformValueSupported());
    assert(blend->GetRTTI()->m_pkBaseRTTI == &NiBlendInterpolator::ms_RTTI);
    assert(!blend->m_pkAccumArray && !blend->m_bReset && blend->m_kAccumulatedTransformValue.IsInvalid());
    NiQuatTransform out;
    out.y = 19.f;
    assert(!blend->GetValue(&out) && out.y == 19.f);
    assert(!blend->UpdateTransform(4.f, nullptr, out) && blend->m_fLastTime == 4.f);
    auto* a = new AccumSample;
    assert(blend->AddInterpolatorItem(a, 1.f, 0, 1.f) == 0);
    assert(blend->m_bReset && blend->m_ucArraySize == 4 && blend->m_pkAccumArray);
    assert(blend->UpdateTransform(2.f, nullptr, out) && out.m_kTranslate == 0.f);
    assert(blend->UpdateTransform(8.f, nullptr, out) && out.m_kTranslate == 6.f);
    assert(blend->UpdateTransform(8.f, nullptr, out) && a->times.size() == 2);
    assert(blend->UpdateTransform(1.f, nullptr, out) && out.m_kTranslate == 9.f);
    assert(a->times == std::vector<float>({2.f, 8.f, 0.f, 10.f, 1.f}));
    assert(blend->GrowInterpolatorArray() && blend->m_ucArraySize == 6);
    assert(blend->GetValue(&out) && out.m_kTranslate == 9.f);
    assert(blend->m_pkAccumArray[0].time == 1.f && blend->m_pkAccumArray[5].time == -FLT_MAX);
    auto* b = new AccumSample;
    assert(blend->AddInterpolatorItem(b, 1.f, 0, 1.f) == 1);
    assert(blend->m_pkAccumArray[0].time == -FLT_MAX);
    assert(blend->UpdateTransform(2.f, nullptr, out) && out.m_kTranslate == 9.f);
    assert(blend->UpdateTransform(4.f, nullptr, out) && out.m_kTranslate == 11.f);
    assert(blend->UpdateTransform(4.f, nullptr, out) && out.m_kTranslate == 11.f);
    assert(blend->UpdateTransform(1.f, nullptr, out) && out.m_kTranslate == 18.f);
    assert(b->times == std::vector<float>({2.f, 2.f, 4.f, 10.f, 0.f, 1.f}));
    blend->RemoveInterpolatorAt(1);
    assert(blend->m_bReset && blend->m_pkAccumArray[0].value.IsInvalid());
    assert(blend->UpdateTransform(3.f, nullptr, out) && out.m_kTranslate == 18.f);
    blend->ClearAccumulatedTransform();
    assert(blend->m_bReset && blend->m_kAccumulatedTransformValue.IsInvalid());
    blend->RemoveInterpolatorAt(0);
    blend->ClearAccumulatedTransform();
    assert(blend->GetValue(&out) && out.m_fScale == 1.f && out.m_kTranslate == 0.f);

    Accumulated managed(true, 0.f, 2);
    auto* c = new AccumSample;
    auto* d = new AccumSample;
    assert(managed.AddInterpolatorItem(c, 1.f, 0, 1.f) == 0);
    assert(!managed.UpdateTransform(10.f, nullptr, out) && c->times.empty());
    assert(managed.AddInterpolatorItem(d, 1.f, 0, 1.f) == 1);
    auto& x = managed.m_pkAccumArray[0];
    auto& y = managed.m_pkAccumArray[1];
    x.value.m_kTranslate = 4.f; x.value.y = 2.f; x.value.z = 3.f;
    y.value.m_fScale = 8.f;
    x.value.m_kRotate = 1.f; y.value.m_kRotate = -1.f;
    x.value.qy = x.value.qz = x.value.qw = y.value.qy = y.value.qz = y.value.qw = 0.f;
    assert(managed.UpdateTransform(12.f, nullptr, out) && c->times.empty() && d->times.empty());
    assert(out.m_kTranslate == 4.f && out.m_fScale == 8.f && out.m_kRotate == 1.f);
    managed.m_pkInterpArray[0].m_fNormalizedWeight = 1.e-5f;
    managed.m_pkInterpArray[1].m_fNormalizedWeight = 0.f;
    x.accum = x.value;
    assert(!managed.BlendValues(12.f, nullptr, out) && out.m_kTranslate == 4.f);
    managed.m_pkInterpArray[0].m_fNormalizedWeight = 2.e-5f;
    assert(managed.BlendValues(12.f, nullptr, out) && out.m_kTranslate > 4.f && out.m_fScale == -FLT_MAX);

    CloneTestTable map;
    CloningProcess process{&map};
    NiPointer<NiObject> copy(managed.MakeClone(process));
    auto* dest = static_cast<Accumulated*>(copy.m_pObject);
    assert(!dest->m_bReset && !dest->m_ucInterpCount && dest->m_pkAccumArray != managed.m_pkAccumArray);
    assert(dest->m_pkAccumArray[0].value.y == 2.f && dest->m_pkAccumArray[1].value.m_fScale == 8.f);
    assert(dest->m_kAccumulatedTransformValue.m_kTranslate == out.m_kTranslate);
    Accumulated empty, other;
    assert(empty.IsEqual(&other));
    other.m_kAccumulatedTransformValue.qw = 0.f;
    assert(!empty.IsEqual(&other));
}

void checkAccumulated(bool managed)
{
    NiStream stream;
    auto* linked = new NiInterpolator;
    assert(stream.RegisterSaveObject(linked));
    Bytes record = blendPayload(managed);
    const unsigned baseSize = record.size();
    // Two transforms and a 3x3 matrix per allocated slot, even for the
    // manager-controlled variant. A final transform follows both slots.
    for (unsigned i = 1; i <= 58; ++i)
        put(record, static_cast<float>(i));
    const unsigned length = record.size();
    assert(length == baseSize + 2 * 100 + 32);
    Accumulated blend;
    transfer(stream, blend, record, false, length);
    assert(blend.m_ucArraySize == 2 && blend.m_pkAccumArray);
    auto& first = blend.m_pkAccumArray[0];
    auto& second = blend.m_pkAccumArray[1];
    assert(first.time == -FLT_MAX && second.time == -FLT_MAX);
    assert(first.value.m_kTranslate == 1.f && first.value.m_fScale == 8.f);
    assert(first.accum.m_kTranslate == 9.f && first.accum.qw == 15.f);
    assert(first.rotation.m_pEntry[1][0] == 20.f && first.rotation.m_pEntry[0][1] == 18.f);
    assert(second.value.m_kTranslate == 26.f && second.accum.m_fScale == 41.f);
    assert(second.rotation.m_pEntry[2][2] == 50.f);
    assert(blend.m_kAccumulatedTransformValue.m_kTranslate == 51.f);
    assert(blend.m_kAccumulatedTransformValue.m_fScale == 58.f);
    first.time = 42.f;
    transfer(stream, blend, record, true, length);
    for (unsigned cut = 0; cut < length; ++cut)
    {
        const unsigned refs = linked->GetRefCount();
        {
            Accumulated truncated;
            transfer(stream, truncated, record, false, cut);
            assert(!truncated.m_pkAccumArray);
        }
        assert(linked->GetRefCount() == refs);
        transfer(stream, blend, record, true, cut);
    }
}

void checkTransform()
{
    NiStream stream;
    NiQuatTransform xform;
    assert(xform.m_kTranslate == -FLT_MAX && xform.qy == -FLT_MAX && xform.m_fScale == -FLT_MAX);
    Bytes data, expected;
    for (float f : {1.e-8f, 2.f, 3.f, 1.e-8f, -1.e-8f, -0.f, 2.e-8f, 1.f})
        put(data, f);
    for (float f : {1.e-8f, 2.f, 3.f, 0.f, 0.f, -0.f, 2.e-8f, 1.f})
        put(expected, f);
    Payload input(data, false, 32), output(expected, true, 32);
    stream.m_pkIstr = &input;
    xform.LoadBinary(stream);
    assert(input.GetPosition() == 32);
    stream.m_pkOstr = &output;
    xform.SaveBinary(&stream);
    assert(output.GetPosition() == 32 && std::memcmp(output.bytes.data(), expected.data(), 32) == 0);
    assert(xform.m_kRotate == 0.f && xform.qy == 0.f && std::signbit(xform.qz) && xform.qw == 2.e-8f);
    stream.m_pkOstr = nullptr;
    stream.m_uiNifFileVersion = 0x0a01006d;
    data.insert(data.end(), {0, 0, 0});
    Payload old(data, false, 35);
    stream.m_pkIstr = &old;
    xform.LoadBinary(stream);
    assert(old.GetPosition() == 35 && xform.m_kTranslate == -FLT_MAX && xform.qy == -FLT_MAX);
    assert(xform.m_fScale == -FLT_MAX && xform.y == 2.f && xform.m_kRotate == 1.e-8f);
    stream.m_pkIstr = nullptr;
}

void checkTransformMath()
{
    const auto approx = [](float a, float b) { return std::fabs(a - b) < 1.e-5f; };
    NiQuatTransform a, b, inv;
    a.m_kTranslate = 2.f; a.y = 4.f; a.z = 6.f;
    a.m_kRotate = a.qw = std::sqrt(0.5f);
    a.qy = a.qz = 0.f;
    a.m_fScale = 2.f;
    b.m_kTranslate = 1.f; b.y = 2.f; b.z = 3.f;
    b.qy = 3.f; b.m_kRotate = b.qz = b.qw = 0.f;
    b.m_fScale = 3.f;
    const auto simple = a * b;
    const auto hier = a.HierApply(b);
    assert(simple.m_fScale == 6.f && hier.m_fScale == 6.f);
    assert(simple.m_kTranslate == 3.f && simple.y == 6.f && simple.z == 9.f);
    assert(approx(hier.m_kTranslate, -10.f) && approx(hier.y, 10.f) && approx(hier.z, 24.f));
    // Z followed by X is not commutative. Both products are normalized.
    for (auto* t : {&simple, &hier})
        assert(t->m_kRotate == 0.f && approx(t->qy, a.qw) && approx(t->qz, a.qw) && t->qw == 0.f);
    a.Invert(inv);
    assert(inv.m_fScale == .5f && inv.qw == -a.qw && inv.m_kRotate == a.m_kRotate);
    assert(inv.m_kTranslate == -2.f && inv.y == -4.f && inv.z == -6.f);
    a.HierInvert(inv);
    assert(approx(inv.m_kTranslate, -2.f) && approx(inv.y, 1.f) && approx(inv.z, -3.f));
    b.Invert(b);
    assert(b.qy == -3.f && b.y == -2.f && b.m_fScale == 1.f / 3.f);

    NiMatrix3 frame;
    NiQuatTransform missing;
    missing.ReferenceFrame(b, frame);
    assert(frame.m_pEntry[1][1] == -17.f); // raw conjugate, not a unit quaternion
    a.ReferenceFrame(missing, frame);
    assert(approx(frame.m_pEntry[1][0], 1.f));
    missing.ReferenceFrame(a, frame);
    assert(approx(frame.m_pEntry[1][0], -1.f));
    missing.HierInvert(b);
    assert(b.m_kTranslate == -FLT_MAX && b.qy == -FLT_MAX && b.m_fScale == -FLT_MAX);
    assert(b.y == -2.f && b.z == -3.f && b.m_kRotate == 0.f);
    b.m_kTranslate = 1.f;
    const auto partial = a.HierApply(b);
    assert(partial.qy == -FLT_MAX && partial.m_fScale == -FLT_MAX);
    assert(partial.m_kTranslate == 3.f && partial.y == 2.f && partial.z == 3.f);
    b.HierInvert(b);
    assert(b.m_kTranslate == -1.f && b.y == 2.f && b.z == 3.f);
    assert((a * missing).m_kTranslate == -FLT_MAX);
}

void checkRotation()
{
    const float half = std::sqrt(0.5f);
    NiQuaternion q(half, 0.f, 0.f, half);
    NiMatrix3 a, b;
    q.ToRotationMatrix(a);
    q.ToRotationMatrix(&b);
    // Matrix columns are the transformed X, Y and Z basis vectors.
    const float expected[3][3] = {{0, -1, 0}, {1, 0, 0}, {0, 0, 1}};
    for (unsigned r = 0; r < 3; ++r)
        for (unsigned c = 0; c < 3; ++c)
        {
            assert(a.m_pEntry[r][c] == b.m_pEntry[r][c]);
            assert(std::fabs(a.m_pEntry[r][c] - expected[r][c]) < 1.e-6f);
        }
}
}

int main()
{
    const auto before = NiRefObject::ms_lObjectCount;
    checkBlend(false);
    checkBlend(true);
    checkScalarStreams();
    checkUpdates();
    checkChildClone();
    checkPointBlend();
    checkColorBlend();
    checkColorData();
    checkPositionIO();
    checkRotationControls();
    checkPositionData();
    checkRotationBlend();
    checkTransformStorage();
    checkTransformStream();
    checkTransformUpdates();
    checkTransformMath();
    checkTreadStorage();
    checkTreadBlend();
    checkTreadTrack();
    checkEulerRange();
    checkRotationData();
    checkRotationSampling();
    checkQuaternionInterpolator();
    checkTransformData();
    checkKeyedTransforms();
    checkControllerLinkReads();
    checkPlayback();
    checkSplineBasis();
    checkSplineData();
    checkScalarSpline(false);
    checkScalarSpline(true);
    checkPointSpline(false);
    checkPointSpline(true);
    checkSplineColorCopy();
    checkColorSpline(false);
    checkColorSpline(true);
    checkTransformSpline(false);
    checkTransformSpline(true);
    std::puts("Win32 transform splines: validity, WXYZ, independent ranges, streams and clones passed");
    std::puts("Win32 color spline: RGBA transfers, compact alpha, shared basis, exact copy bounds passed");
    std::puts("Win32 XYZ spline tracks: plain and compact transfers, channels, caching and clones passed");
    std::puts("Win32 spline tracks: scalar and compact links, sampling, channels and clone map passed");
    std::puts("Win32 tread blend: phase, partial samples, clone, stream and storage passed");
    checkLegacy();
    checkAccumulated(false);
    checkAccumulated(true);
    checkAccumulation();
    std::puts("Win32 accumulated blend: activation, cycle, time cache, mixed channels and clone passed");
    checkTransform();
    checkRotation();
    std::puts("Win32 scalar blend: factories, partial payloads, weights, growth and ownership passed");
    std::puts("Win32 point and quaternion blends: factories, XYZ/WXYZ transfer, clone and update passed");
    std::puts("Win32 color blend: RGBA transfer, clone, validity, viewer and update passed");
    std::puts("Win32 transform blend: legacy payload, clone, channel weights and controller arrays passed");
    assert(NiRefObject::ms_lObjectCount == before);
    std::puts("Win32 blend: rich, managed, legacy, short transfers and link ownership passed");
    std::puts("Win32 accumulated blend: both formats, transform snapping and quaternion rotation passed");
}
