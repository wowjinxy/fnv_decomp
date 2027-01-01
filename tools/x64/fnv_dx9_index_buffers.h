#pragma once

#include "NiRefObject.h"

struct IDirect3DDevice9;
struct IDirect3DIndexBuffer9;
struct _D3DINDEXBUFFER_DESC;

class NiDX9IndexBufferManager : public NiRefObject
{
public:
    explicit NiDX9IndexBufferManager(IDirect3DDevice9* device);
    ~NiDX9IndexBufferManager() override;
    NiDX9IndexBufferManager(const NiDX9IndexBufferManager&) = delete;
    NiDX9IndexBufferManager& operator=(const NiDX9IndexBufferManager&) = delete;

    // Caller owns a newly created buffer. Upload never releases the supplied
    // buffer; a compatible result is the same caller-owned reference.
    IDirect3DIndexBuffer9* CreateIndexBuffer(unsigned bytes, unsigned long usage, int format, int pool,
                                            _D3DINDEXBUFFER_DESC* desc = nullptr);
    IDirect3DIndexBuffer9* Upload(const unsigned short* indices, unsigned count, IDirect3DIndexBuffer9* buffer,
                                 unsigned capacity, unsigned long usage, int pool, unsigned& capacityBytes);
#if defined(_M_IX86)
    // E8F200 has different ownership on Lock failure: the returned address
    // may already have been released. Keep Upload for new native callers.
    IDirect3DIndexBuffer9* PackBuffer(const unsigned short* indices, unsigned count, unsigned capacity,
                                     IDirect3DIndexBuffer9* previous, unsigned& capacityBytes,
                                     unsigned pool, unsigned usage);
#endif

    // These three methods return borrowed references owned by this manager.
    IDirect3DIndexBuffer9* GetQuadBuffer(unsigned minQuads, unsigned capacityQuads, bool populate,
                                        unsigned long usage, int pool);
    IDirect3DIndexBuffer9* ResizeTempLineConnectivityIB(unsigned vertexCount, const unsigned char* connect,
                                                        unsigned* indexCount, unsigned long usage, int pool);
    IDirect3DIndexBuffer9* AcquireCachedBuffer(unsigned bytes, unsigned long usage, int format, int pool);
    void DestroyDefaultBuffers();

private:
    struct State;
    State* m_state;
};
