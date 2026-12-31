#include "fnv_win32_collision_shapes.h"
#include "fnv_native_stream_bytes.h"

// EAE5D0 and EAE630: four point transfers followed by one three-float
// block. Extents use a single component width, not a 12-byte scalar.
void NiBox::LoadBinary(NiStream& stream)
{
    center.LoadBinary(stream);
    for (auto& axis : axes)
        axis.LoadBinary(stream);
    FnvStartup::ReadStreamBytes(stream, extents, sizeof(extents), sizeof(float));
}

void NiBox::SaveBinary(NiStream& stream)
{
    center.SaveBinary(&stream);
    for (auto& axis : axes)
        axis.SaveBinary(&stream);
    FnvStartup::WriteStreamBytes(stream, extents, sizeof(extents), sizeof(float));
}
