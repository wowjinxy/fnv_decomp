#include "fnv_win32_agd_stream.h"
#include "BSPackedAdditionalGeometryData.h"
#include "NiRenderer.h"

// 0109DED8. The shared NiRenderer declaration currently ends at slot 74.
// Do not add guessed virtuals to every renderer just to reach these four.
namespace {
class NiBSPackedAGDDataBlock final : public NiAGDDataBlock {
    template<class Fn> static Fn rendererSlot(NiRenderer* renderer, unsigned slot)
    {
        return reinterpret_cast<Fn>((*reinterpret_cast<void***>(renderer))[slot]);
    }

    void transfer(unsigned slot, void* buffer, unsigned bytes)
    {
        if (!buffer && owned) {
            buffer = data;
            bytes = size;
        }
        if (!smallBuffer) {
            using Method = void (__thiscall*)(NiRenderer*, void*, unsigned);
            auto* renderer = NiRenderer::ms_pRenderer;
            rendererSlot<Method>(renderer, slot)(renderer, buffer, bytes);
        }
    }

public:
    NiBSPackedAGDDataBlock() { smallBuffer = false; }
    char* AllocateBuffer(unsigned bytes) override
    {
        using Allocate = char* (__thiscall*)(NiRenderer*, unsigned);
        auto* renderer = NiRenderer::ms_pRenderer;
        return rendererSlot<Allocate>(renderer, 75)(renderer, bytes);
    }
    void Lock(void* buffer, unsigned bytes) override { transfer(76, buffer, bytes); }
    void Unlock(void* buffer, unsigned bytes) override { transfer(77, buffer, bytes); }
    void FreeBuffer(void* buffer) override
    {
        using Release = void (__thiscall*)(NiRenderer*, void*);
        auto* renderer = NiRenderer::ms_pRenderer;
        rendererSlot<Release>(renderer, 78)(renderer, !buffer && owned ? data : buffer);
    }
};
static_assert(sizeof(NiBSPackedAGDDataBlock) == 16);
}

NiAGDDataBlock* BSPackedAdditionalGeometryData::CreateNiAGDDataBlock()
{
    return new NiBSPackedAGDDataBlock;
}
