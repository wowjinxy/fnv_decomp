// BSStream extra-data payloads, shared by the game and the archive tests.
// Included after the NiExtraData and NiIntegerExtraData implementations.
#include <array>
#include <vector>
#include <memory>
#if defined(_M_IX86)
#include "fnv_win32_bswarray.h"
#endif

namespace {
using FnvStartup::ReadStreamBytes;
using FnvStartup::ReadStreamValue;
using FnvStartup::WriteStreamBytes;
using FnvStartup::WriteStreamValue;

void CheckStreamCount(NiStream& stream, unsigned count, unsigned width, unsigned limit)
{
    if (count > limit || count > FnvNif::RemainingBlockBytes(stream) / width)
        throw std::runtime_error("Invalid BSStream array count");
}

const NiRTTI kBound("BSBound", &kExtra);
const NiRTTI kFloats("NiFloatsExtraData", &kExtra);
#if defined(_M_IX86)
const NiRTTI kIntegers("NiIntegersExtraData", &kExtra);
const NiRTTI kWeights("BSWArray", &kIntegers); // 00FBC8E0
#else
const NiRTTI kWeights("BSWArray", &kFloats);
#endif
const NiRTTI kFurniture("BSFurnitureMarker", &kExtra);
const NiRTTI kPlacement("BSDecalPlacementVectorExtraData", &kInt);

template<class T>
NiObject* CloneExtra(const T& from)
{
    auto copy = std::make_unique<T>();
    copy->SetName(from.m_kName);
    copy->data = from.data;
    return copy.release();
}

// 00c54e30 / 00c54ec0: center and half extents are two three-float
// vectors, with no padding in the file.
class BoundData final : public NiExtraData {
public:
    std::array<float, 6> data{};
    const NiRTTI* GetRTTI() const override { return &kBound; }
    NiObject* MakeClone(CloningProcess&) override { return CloneExtra(*this); }
    void LoadBinary(NiStream& stream) override
    {
        NiExtraData::LoadBinary(stream);
        ReadStreamBytes(stream, data.data(), 24, sizeof(float));
    }
    void SaveBinary(NiStream& stream) override
    {
        NiExtraData::SaveBinary(stream);
        WriteStreamBytes(stream, data.data(), 24, sizeof(float));
    }
    bool IsEqual(NiObject* other) const override
    {
        return NiExtraData::IsEqual(other) && data == static_cast<BoundData*>(other)->data;
    }
};

#if !defined(_M_IX86)
// Preserve the separate x64 representation until its layout is verified.
class WeightData final : public NiExtraData {
public:
    std::vector<float> data;
    const NiRTTI* GetRTTI() const override { return &kWeights; }
    NiObject* MakeClone(CloningProcess&) override { return CloneExtra(*this); }
    void LoadBinary(NiStream& stream) override
    {
        NiExtraData::LoadBinary(stream);
        unsigned count;
        ReadStreamValue(stream, count);
        CheckStreamCount(stream, count, sizeof(float), 0x100000);
        data.resize(count);
        ReadStreamBytes(stream, data.data(), count * 4, sizeof(float));
    }
    void SaveBinary(NiStream& stream) override
    {
        NiExtraData::SaveBinary(stream);
        auto count = static_cast<unsigned>(data.size());
        WriteStreamValue(stream, count);
        WriteStreamBytes(stream, data.data(), count * 4, sizeof(float));
    }
    bool IsEqual(NiObject* other) const override
    {
        return NiExtraData::IsEqual(other) && data == static_cast<WeightData*>(other)->data;
    }
};
#endif

// 00c545d0 and 00c54660. PC consumes two marker bytes but writes the
// first one twice. Old negative headings are converted into milliradians.
struct Mark {
    std::array<float, 3> position;
    unsigned short heading;
    unsigned char type;
    bool operator==(const Mark& rhs) const
    {
        return position == rhs.position && heading == rhs.heading && type == rhs.type;
    }
};
class FurnitureData final : public NiExtraData {
public:
    std::vector<Mark> data;
    const NiRTTI* GetRTTI() const override { return &kFurniture; }
    NiObject* MakeClone(CloningProcess&) override { return CloneExtra(*this); }
    void LoadBinary(NiStream& stream) override
    {
        NiExtraData::LoadBinary(stream);
        unsigned count;
        ReadStreamValue(stream, count);
        CheckStreamCount(stream, count, 16, 0xffff);
        data.resize(count);
        for (auto& mark : data) {
            unsigned char pad;
            ReadStreamBytes(stream, mark.position.data(), 12, sizeof(float));
            ReadStreamValue(stream, mark.heading);
            ReadStreamValue(stream, mark.type);
            ReadStreamValue(stream, pad);
            if (mark.heading & 0x8000u) {
                float radians = static_cast<float>((static_cast<int>(mark.heading) - 65536) / 1000.0);
                while (radians < 0)
                    radians += 6.2831853071795864769f;
                mark.heading = static_cast<unsigned short>(radians * 1000.0);
            }
        }
    }
    void SaveBinary(NiStream& stream) override
    {
        NiExtraData::SaveBinary(stream);
        WriteStreamValue(stream, static_cast<unsigned>(data.size()));
        for (const auto& mark : data) {
            WriteStreamBytes(stream, mark.position.data(), 12, sizeof(float));
            WriteStreamValue(stream, mark.heading);
            WriteStreamValue(stream, mark.type);
            WriteStreamValue(stream, mark.type);
        }
    }
    bool IsEqual(NiObject* other) const override
    {
        return NiExtraData::IsEqual(other) && data == static_cast<FurnitureData*>(other)->data;
    }
};

// Groups contain parallel vertex and normal arrays. The PC object reserves
// eight group pointers and each group has room for eight three-float points.
struct Placement {
    std::vector<std::array<float, 3>> points, normals;
    bool operator==(const Placement& rhs) const
    {
        return points == rhs.points && normals == rhs.normals;
    }
};
class PlacementData final : public NiIntegerExtraData {
public:
    std::vector<Placement> data;
    const NiRTTI* GetRTTI() const override { return &kPlacement; }
    NiObject* MakeClone(CloningProcess&) override
    {
        auto* copy = static_cast<PlacementData*>(CloneExtra(*this));
        copy->m_iValue = m_iValue;
        return copy;
    }
    void LoadBinary(NiStream& stream) override
    {
        NiIntegerExtraData::LoadBinary(stream);
        unsigned short groups;
        ReadStreamValue(stream, groups);
        CheckStreamCount(stream, groups, 2, 8);
        data.resize(groups);
        for (auto& group : data) {
            unsigned short count;
            ReadStreamValue(stream, count);
            CheckStreamCount(stream, count, 24, 8);
            group.points.resize(count);
            group.normals.resize(count);
            ReadStreamBytes(stream, group.points.data(), count * 12, sizeof(float));
            ReadStreamBytes(stream, group.normals.data(), count * 12, sizeof(float));
        }
    }
    void SaveBinary(NiStream& stream) override
    {
        NiIntegerExtraData::SaveBinary(stream);
        WriteStreamValue(stream, static_cast<unsigned short>(data.size()));
        for (const auto& group : data) {
            const auto count = static_cast<unsigned short>(group.points.size());
            WriteStreamValue(stream, count);
            WriteStreamBytes(stream, group.points.data(), count * 12, sizeof(float));
            WriteStreamBytes(stream, group.normals.data(), count * 12, sizeof(float));
        }
    }
    bool IsEqual(NiObject* other) const override
    {
        return NiExtraData::IsEqual(other) && NiIntegerExtraData::IsEqual(other) &&
               data == static_cast<PlacementData*>(other)->data;
    }
};
}

namespace FnvNif {
NiObject* CreateBoundData() { return new BoundData; }
NiObject* CreatePlacementData() { return new PlacementData; }
NiObject* CreateFurnitureData() { return new FurnitureData; }
#if defined(_M_IX86)
NiObject* CreateWeightData()
{
    auto* object = new BSWArray;
    object->SetName(NiFixedString()); // 00C61510: 011F49E0 is the empty name.
    return object;
}
#else
NiObject* CreateWeightData() { return new WeightData; }
#endif

void RegisterBSExtraData()
{
    NiStream::RegisterObjectLoader("BSBound", CreateBoundData);
    NiStream::RegisterObjectLoader("BSXFlags", BSXFlags_CreateObject);
    NiStream::RegisterObjectLoader("BSDecalPlacementVectorExtraData", CreatePlacementData);
    NiStream::RegisterObjectLoader("BSFurnitureMarker", CreateFurnitureData);
    NiStream::RegisterObjectLoader("BSWArray", CreateWeightData);
}
}
