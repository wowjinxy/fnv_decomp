// gamebryo2.2/corelibs/nimain/nipoint3.cpp: NiColor, NiPoint3

#include "NiStream.h"
#include "NiPoint3.h"
#include "NiColor.h"
#include "fnv_native_stream_bytes.h"
#include "fnv_native_viewer_strings.inl"

// PC 0x011f426c is one zero-initialized point. Keep it valid even for
// callers in another translation unit's static initialization.
const NiPoint3 NiPoint3::ZERO{};

// The three PC axes are static data, not values constructed by scene startup.
// Keep them distinct from the identity matrix ending immediately before X.
constexpr NiPoint3 NiPoint3::UNIT_X(Axis::X); // 011a946c
constexpr NiPoint3 NiPoint3::UNIT_Y(Axis::Y); // 011a9478
constexpr NiPoint3 NiPoint3::UNIT_Z(Axis::Z); // 011a9484
constexpr NiPoint3 NiPoint3::UNIT_ALL(Axis::All); // 011a9490

// PC 0045BB20. Preserve the single-precision products and value return.
NiPoint3 NiPoint3::ApplyScaled(float scale) const
{
    NiPoint3 result;
    result.x = scale * x;
    result.y = scale * y;
    result.z = scale * z;
    return result;
}

// PC 00439090 negates the exact component comparison at 004390C0.
// Both receiver qualifications occur in the reconstruction.
bool NiPoint3::operator!=(const NiPoint3& point) const
{
    return !(x == point.x && y == point.y && z == point.z);
}

bool NiPoint3::operator!=(const NiPoint3& point)
{
    return static_cast<const NiPoint3&>(*this) != point;
}

// PC 004B6190: the intermediate products stay on the x87 stack until
// the final sum is stored as a float. Both reference declarations are
// in use; neither may depend on an incidental inline emission elsewhere.
float NiPoint3::DotProduct(const NiPoint3& point) const
{
    return static_cast<float>(double(x) * point.x + double(y) * point.y + double(z) * point.z);
}

float NiPoint3::DotProduct(const NiPoint3& point)
{
    return static_cast<const NiPoint3&>(*this).DotProduct(point);
}

// @fnv 0x004a7290
// Squared XYZ length. PC retains the products on the x87 stack and
// rounds to float after the final addition, as in DotProduct above.
float NiPoint3::SqrLength() const
{
    return static_cast<float>(double(x) * x + double(y) * y + double(z) * z);
}

float NiPoint3::SqrLength()
{
    return static_cast<const NiPoint3&>(*this).SqrLength();
}

// PC 00A59BE0 and 00A69780 are folded with the three-channel color
// methods below. Keep each scalar as a separate four-byte stream call.
void NiPoint3::LoadBinary(NiStream& stream)
{
    FnvStartup::ReadStreamValue(stream, x);
    FnvStartup::ReadStreamValue(stream, y);
    FnvStartup::ReadStreamValue(stream, z);
}

void NiPoint3::SaveBinary(NiStream* stream)
{
    FnvStartup::WriteStreamValue(*stream, x);
    FnvStartup::WriteStreamValue(*stream, y);
    FnvStartup::WriteStreamValue(*stream, z);
}

// @fnv 0x00a59be0
void NiColor::LoadBinary(NiStream& stream)
{
    FnvStartup::ReadStreamValue(stream, r);
    FnvStartup::ReadStreamValue(stream, g);
    FnvStartup::ReadStreamValue(stream, b);
}

// @fnv 0x00a69780
void NiColor::SaveBinary(NiStream& stream)
{
    FnvStartup::WriteStreamValue(stream, r);
    FnvStartup::WriteStreamValue(stream, g);
    FnvStartup::WriteStreamValue(stream, b);
}

// @fnv 0x00a59af0
char* NiPoint3::GetViewerString_00a59af0(const char* prefix)
{
    return FormatViewerText(prefix, 0x40, "%s = (%g,%g,%g)", x, y, z);
}

#include "NiPoint3Sqrt.h"
#include "NiMathTolerance.h"
#include <cmath>
#include <new>

// @fnv 0x004a0c10
// This in-place operation does not return the original length (00457910).
// PC 00457990 rounds the sum of squares to float before the square root.
__declspec(noalias) void NiPoint3::Unitize_004a0c10()
{
    UnitizeGetLength();
}

// @fnv 0x004b3800
// PDB: NiPoint3::Cross. Unlike UnitCross, the result keeps its magnitude.
NiPoint3 NiPoint3::Cross(const NiPoint3& pt) const
{
    // The PC rounds each difference to float, not the two products.
    NiPoint3 cross;
    cross.x = static_cast<float>(double(y) * pt.z - double(z) * pt.y);
    cross.y = static_cast<float>(double(z) * pt.x - double(x) * pt.z);
    cross.z = static_cast<float>(double(x) * pt.y - double(y) * pt.x);
    return cross;
}

// @fnv 0x0053d1a0
// pdb: NiPoint3::UnitCross | TESLand.obj | debug, call graph, high
NiPoint3 NiPoint3::CrossProduct(const NiPoint3& pt) const
{
    NiPoint3 cross = Cross(pt);
    // Same 00457990 magnitude, 01017cf8 cutoff and float reciprocal as 0053d280.
    cross.Unitize_004a0c10();
    return cross;
}

unsigned int* NiPoint3_ms_pSqrtTable = nullptr;

// @fnv 0x00a59b50
unsigned int* __cdecl BuildSqrtLut()
{
    auto* table = static_cast<unsigned*>(_NiMalloc_00aa1070(256 * sizeof(unsigned)));
    if (!table)
        throw std::bad_alloc();
    // The two 128-entry halves sample [1, 2) and [2, 4) respectively.
    // Only the mantissa of each single-precision result is stored.
    for (unsigned i = 0; i < 256; ++i)
    {
        unsigned bits = (0x3f80u + i) << 16;
        float sample;
        std::memcpy(&sample, &bits, sizeof(sample));
        const float root = std::sqrt(sample);
        std::memcpy(&bits, &root, sizeof(bits));
        table[i] = bits & 0x7fffff;
    }
    return table;
}

// @fnv 0x00a7e930
void NiPoint3::InitializePoint3()
{
    if (!NiPoint3_ms_pSqrtTable)
        NiPoint3_ms_pSqrtTable = BuildSqrtLut();
}

// @fnv 0x00a7e940
void NiPoint3::ShutdownPoint3()
{
    _NiFree_00aa10f0(NiPoint3_ms_pSqrtTable);
    NiPoint3_ms_pSqrtTable = nullptr;
}
