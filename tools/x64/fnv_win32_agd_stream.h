#pragma once
#include <stddef.h>

struct NiStream;
template<class T> class NiTPrimitiveArray;
struct NiAGDDataStream {
    unsigned char flags;
    unsigned type, unitSize, totalSize, stride, block, offset;

    NiAGDDataStream();
    unsigned char ConvertFromConsistency(int);
    void SetConsistency(int);
    static void* operator new[](size_t);
    static void operator delete[](void*);
    unsigned ComponentCount() const;
    void FillInByteSizeArray(unsigned*, unsigned*, unsigned) const;
    void LoadBinary(NiStream&);
    void SaveBinary(NiStream&) const;
    bool IsEqual(const NiAGDDataStream&) const;
};
static_assert(sizeof(NiAGDDataStream) == 28 && offsetof(NiAGDDataStream, type) == 4 &&
              offsetof(NiAGDDataStream, stride) == 16 && offsetof(NiAGDDataStream, offset) == 24);

class NiAGDDataBlock {
public:
    virtual ~NiAGDDataBlock();
    virtual char* AllocateBuffer(unsigned);
    virtual void Lock(unsigned, unsigned);
    virtual void Unlock(unsigned, unsigned);
    virtual void FreeBuffer(void*);

    unsigned size = 0;
    char* data = nullptr;
    bool owned = false;
    bool smallBuffer;

    static void* operator new(size_t) noexcept;
    static void operator delete(void*);
    void LoadBinary(NiStream&, unsigned, NiAGDDataStream*, unsigned, unsigned short);
    void SaveBinary(NiStream&, unsigned, NiAGDDataStream*, unsigned, unsigned short);
    void GetViewerStrings(NiTPrimitiveArray<const char*>*);
};
static_assert(sizeof(NiAGDDataBlock) == 16 && offsetof(NiAGDDataBlock, data) == 8 &&
              offsetof(NiAGDDataBlock, owned) == 12 && offsetof(NiAGDDataBlock, smallBuffer) == 13);
