#pragma once
#include "hkMemoryAllocator.h"
#include "hkBool.h"

// PC 010CAD0C and 010D14C8. The first slot resets an embedded object;
// it never releases storage owned by hkFreeListMemorySystem.
class hkMemoryBlockServer {
public:
    virtual hkMemoryBlockServer* destroy(unsigned);
    virtual hkBool canExtend() = 0;
    virtual unsigned GetBlockSize(unsigned) = 0;
    virtual void* allocate(unsigned, unsigned*) = 0;
    virtual void release(void*, unsigned) = 0;
    virtual hkBool resize(void*, unsigned, unsigned, unsigned*) = 0;
    virtual int remaining() = 0;
    virtual unsigned getMemoryLimit() = 0;
    virtual hkBool setMemoryLimit(unsigned) = 0;
    virtual void* criticalAlloc(unsigned) = 0;
    virtual void criticalFree(void*, unsigned) = 0;

    unsigned minimum;
protected:
    ~hkMemoryBlockServer();
};

class hkSystemMemoryBlockServer : public hkMemoryBlockServer {
public:
    hkSystemMemoryBlockServer(hkMemoryAllocator* parent = nullptr, unsigned requested = 0);
    hkBool canExtend() override;
    unsigned GetBlockSize(unsigned) override;
    void* allocate(unsigned, unsigned*) override;
    void release(void*, unsigned) override;
    hkBool resize(void*, unsigned, unsigned, unsigned*) override;
    int remaining() override;
    unsigned getMemoryLimit() override;
    hkBool setMemoryLimit(unsigned) override;
    void* criticalAlloc(unsigned) override;
    void criticalFree(void*, unsigned) override;

    unsigned used;
    unsigned limit;
    hkMemoryAllocator* owner;
};
static_assert(sizeof(hkMemoryBlockServer) == 8 && sizeof(hkSystemMemoryBlockServer) == 0x14 &&
              offsetof(hkSystemMemoryBlockServer, minimum) == 4 &&
              offsetof(hkSystemMemoryBlockServer, used) == 8 &&
              offsetof(hkSystemMemoryBlockServer, limit) == 12 &&
              offsetof(hkSystemMemoryBlockServer, owner) == 16);
