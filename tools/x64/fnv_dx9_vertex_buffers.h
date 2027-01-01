#pragma once

#include "NiRefObject.h"
#include <cstdint>

struct IDirect3DDevice9;
struct IDirect3DVertexBuffer9;
class NiPoint2;
class NiColorA;

class NiDX9VertexBufferManager final : public NiRefObject
{
public:
    // A dynamic slice is a borrowed region, valid until wrap, end of frame,
    // or reset. Hold the renderer lock from upload through draw.
    struct DynamicSlice {
        explicit operator bool() const { return owner != nullptr; }
        unsigned VertexCount() const { return vertexCount; }
        unsigned Stride() const { return stride; }
        unsigned BaseVertex() const { return stride ? offset / stride : 0; }
        unsigned long Format() const { return fvf; }
        unsigned long LockFlags() const { return lockFlags; }

    private:
        friend class NiDX9VertexBufferManager;
        unsigned vertexCount = 0;
        unsigned stride = 0;
        unsigned offset = 0;
        unsigned long fvf = 0;
        unsigned long lockFlags = 0;

        const NiDX9VertexBufferManager* owner = nullptr;
        std::uint64_t serial = 0;
        unsigned frame = 0;
    };

    explicit NiDX9VertexBufferManager(IDirect3DDevice9& device);
    ~NiDX9VertexBufferManager() override;
    NiDX9VertexBufferManager(const NiDX9VertexBufferManager&) = delete;
    NiDX9VertexBufferManager& operator=(const NiDX9VertexBufferManager&) = delete;

    // Native version of the complete (all fields dirty) XYZRHW upload at
    // PC 0x00e8c570. Colors and UVs are optional parallel arrays.
    DynamicSlice PackTransformedVB(unsigned count, const NiPoint2* positions,
                                   const NiColorA* colors, const NiPoint2* uv);
    bool BindDynamic(const DynamicSlice&);
#if defined(_M_IX86)
    char* LockVB(IDirect3DVertexBuffer9*, unsigned offset, unsigned size, unsigned flags);
    bool UnlockVB(IDirect3DVertexBuffer9*);
    unsigned GetFrameID() const;
#endif
    void EndFrame();
    void DestroyDefaultBuffers();

private:
    struct State;
    State* m_state;
};
