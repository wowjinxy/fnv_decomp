#pragma once
#include "NiBinaryStream.h"
#include <stddef.h>

static_assert(sizeof(NiBinaryStream) == 16 && sizeof(bool) == 1);
static_assert(offsetof(NiBinaryStream, m_uiAbsoluteCurrentPos) == 4);
static_assert(offsetof(NiBinaryStream, m_pfnRead) == 8);

namespace FnvStream {
// The PC calls the installed reader even for a zero-length byte array.
// It advances by the returned count, not by the requested size.
inline void Read(NiBinaryStream& stream, void* out, unsigned bytes, unsigned width)
{
    stream.m_uiAbsoluteCurrentPos += stream.m_pfnRead(&stream, out, bytes, &width, 1);
}
}

void __cdecl ReadStreamBool(NiBinaryStream&, bool&);
void __cdecl NiStreamLoadBinary_00a575b0(NiBinaryStream&, unsigned int&);
void __cdecl AdvancePosition(NiBinaryStream*, void*, unsigned int);
