#include "fnv_win32_collision_tables.h"
#include "fnv_native_allocator.h"
#include "NiBoundingVolume.h"
#include "NiBinaryStream.h"
#include "NiStream.h"

static_assert(sizeof(NiBoundingVolume) == 4);
static_assert(offsetof(NiStream, m_pkIstr) == 0x24c);
static_assert(offsetof(NiStream, m_pkOstr) == 0x250);

// 010F16F4. The type was already consumed by the dispatcher.
void NiBoundingVolume::LoadBinary(NiStream&) {} // A89AF0: ret 4
NiBoundingVolume::~NiBoundingVolume() = default;
void NiBoundingVolume::operator delete(void* p) noexcept { FnvMemory::Free(p); }
int NiBoundingVolume::F3() const { return -1; } // E9C7C0
unsigned NiBoundingVolume::WhichObjectIntersect() const { return 0; } // E7CD40

// E9CB10: the virtual type precedes the concrete payload.
void NiBoundingVolume::SaveBinary(NiStream& stream)
{
    int type = F3();
    unsigned size = sizeof(type);
    auto* out = stream.m_pkOstr;
    out->m_uiAbsoluteCurrentPos += out->m_pfnWrite(out, &type, sizeof(type), &size, 1);
}

// E9CAB0: signed type; no callback for negative or out-of-range tags.
NiBoundingVolume* NiBoundingVolume::CreateFromStream(NiStream& stream)
{
    int type;
    unsigned size = sizeof(type);
    auto* in = stream.m_pkIstr;
    in->m_uiAbsoluteCurrentPos += in->m_pfnRead(in, &type, sizeof(type), &size, 1);
    if (type < 0 || type >= 6)
        return nullptr;
    return reinterpret_cast<FnvCollision::Loader*>(FnvCollision::tables.loaders[type])(stream);
}
