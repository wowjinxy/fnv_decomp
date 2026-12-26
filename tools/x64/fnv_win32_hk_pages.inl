#include "fnv_win32_hk_pages.h"

// An out-of-line nontrivial destructor restores the base method table
// during teardown of the embedded provider (PC D60540).
hkMemoryBlockServer::~hkMemoryBlockServer() {}

// PC CB0020 is the shared false result for non-resizable providers.
hkBool hkSystemMemoryBlockServer::canExtend() { return false; }

// @fnv 0x00d603f0
unsigned hkSystemMemoryBlockServer::GetBlockSize(unsigned bytes)
{
    if (limit) {
        unsigned available = limit - used;
        return available >= bytes ? available : bytes;
    }
    return bytes < minimum ? minimum : (bytes + 0x7fffu) & ~0x7fffu;
}

// @fnv 0x00d60420
void* hkSystemMemoryBlockServer::allocate(unsigned bytes, unsigned* actual)
{
    if (limit && used + bytes > limit)
        return nullptr;
    *actual = bytes;
    used += bytes; // PC counts before calling the parent, even on failure.
    return owner->blockAlloc(bytes);
}

// @fnv 0x00d60460
void hkSystemMemoryBlockServer::release(void* page, unsigned bytes)
{
    used -= bytes;
    owner->blockFree(page, bytes);
}

// @fnv 0x00d60480
int hkSystemMemoryBlockServer::remaining() { return limit ? int(limit - used) : -1; }

// @fnv 0x00d60490
unsigned hkSystemMemoryBlockServer::getMemoryLimit() { return limit; }

// @fnv 0x00d604a0
hkBool hkSystemMemoryBlockServer::setMemoryLimit(unsigned bytes)
{
    if (bytes && used > bytes)
        return false;
    limit = bytes;
    return true;
}

// @fnv 0x00d604e0
void* hkSystemMemoryBlockServer::criticalAlloc(unsigned bytes)
{
    return owner->blockAlloc(bytes);
}

// @fnv 0x00d604f0
void hkSystemMemoryBlockServer::criticalFree(void* p, unsigned bytes)
{
    owner->blockFree(p, bytes);
}

// @fnv 0x00d60530
hkBool hkSystemMemoryBlockServer::resize(void*, unsigned, unsigned, unsigned*) { return false; }
