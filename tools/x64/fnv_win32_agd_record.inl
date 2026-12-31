#include "fnv_win32_agd_stream.h"
#include "MemoryManagerGlobals.h"
#include <new>

// 00639940. Only the low byte at +0 is initialized, not the padding.
NiAGDDataStream::NiAGDDataStream()
    : flags(0), type(0), unitSize(0), totalSize(0), stride(0), block(0), offset(0)
{
    SetConsistency(0);
}

// 006399E0, including the default case for values other than 0x4000.
unsigned char NiAGDDataStream::ConvertFromConsistency(int value)
{
    return value == 0 ? 2 : 3;
}

// 006399A0. Bit zero survives the mask, and can be set by the conversion.
void NiAGDDataStream::SetConsistency(int value)
{
    flags = static_cast<unsigned char>((flags & ~6u) | ConvertFromConsistency(value));
}

void* NiAGDDataStream::operator new[](size_t bytes)
{
    if (void* ptr = g_memoryManager.Allocate(bytes))
        return ptr;
    throw std::bad_alloc();
}

void NiAGDDataStream::operator delete[](void* memory)
{
    g_memoryManager.Deallocate(memory);
}
