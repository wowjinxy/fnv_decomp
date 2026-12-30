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
#include "NiStream.h"
#include "niblendinterpolator_types_NiBlendInterpolator.h"
#include "niblendinterpolator_types_NiBlendInterpolator__InterpArrayItem.h"
#include "fnv_native_binary_stream.inl"
#include "fnv_native_stream_bytes.h"
#include "NiAccumItem.h"
#include "blend_test_accum.h"
#include "blend_stream_bodies.inl"

using Item = NiBlendInterpolator__InterpArrayItem;
static_assert(sizeof(Item) == 24 && sizeof(NiBlendInterpolator) == 48);
static_assert(sizeof(NiBlendAccumTransformInterpolator) == 88);

#include "fnv_win32_interpolator.inl"

// The derived blend constructor still needs its own isolated fixture.
NiBlendInterpolator::NiBlendInterpolator(bool managed, float threshold, unsigned char size)
    : m_uFlags(managed), m_ucArraySize(size), m_ucInterpCount(0), m_ucSingleIdx(0xff),
      m_cHighPriority(-128), m_cNextHighPriority(-128), m_pkInterpArray(size ? new Item[size]() : nullptr),
      m_pkSingleInterpolator(nullptr), m_fWeightThreshold(threshold), m_fSingleTime(-FLT_MAX),
      m_fHighSumOfWeights(-FLT_MAX), m_fNextHighSumOfWeights(-FLT_MAX), m_fHighEaseSpinner(-FLT_MAX)
{}
NiBlendInterpolator::~NiBlendInterpolator() { delete[] m_pkInterpArray; }

// Fail if the serializers try to evaluate animation, clone, or open files.
#define UNTESTED(method) method { std::abort(); }
UNTESTED(NiFile* NiFile::GetFile(const char*, OpenMode, unsigned))
UNTESTED(NiObject* NiObject::Clone())
UNTESTED(void NiBlendInterpolator::ProcessClone(CloningProcess&))
UNTESTED(unsigned char NiBlendInterpolator::AddInterpolatorItem(NiInterpolator*, float, char, float))
UNTESTED(void NiBlendInterpolator::RemoveInterpolatorAt(unsigned char))
UNTESTED(bool NiBlendInterpolator::ControlsTransform(NiInterpolator*))
UNTESTED(bool NiBlendInterpolator::GrowInterpolatorArray())
UNTESTED(bool NiBlendInterpolator::IsEqual(NiObject*) const)
UNTESTED(bool NiBlendAccumTransformInterpolator::vf59(NiQuatTransform*))
#undef UNTESTED

namespace {
struct Accumulated final : NiBlendAccumTransformInterpolator
{
    Accumulated() : NiBlendAccumTransformInterpolator(false, 0.f, 0)
    {
        m_pkAccumArray = nullptr;
        m_bReset = false;
    }
    ~Accumulated() override { delete[] m_pkAccumArray; }
};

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
        assert(GetPosition() <= limit && n % *width == 0);
        return (std::min)(n, limit - GetPosition());
    }
};

void transfer(NiStream& stream, NiObject& object, const Bytes& record, bool write, unsigned length)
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
    assert(failed == (length < record.size()));
    assert(payload.GetPosition() == length && payload.bytes.back() == 0xa5);
    if (write)
        assert(std::memcmp(payload.bytes.data(), record.data(), length) == 0);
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
    NiBlendInterpolator blend(false, 0.f, 1);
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

void checkLegacy()
{
    NiStream stream;
    stream.m_uiNifFileVersion = 0x0a01006d;
    NiBlendInterpolator blend(false, 0.f, 0);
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
    checkLegacy();
    checkAccumulated(false);
    checkAccumulated(true);
    checkTransform();
    checkRotation();
    assert(NiRefObject::ms_lObjectCount == before);
    std::puts("Win32 blend: rich, managed, legacy, short transfers and link ownership passed");
    std::puts("Win32 accumulated blend: both formats, transform snapping and quaternion rotation passed");
}
