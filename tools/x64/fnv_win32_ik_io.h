#pragma once
#include "fnv_win32_ik_notes.h"
#include "NiRTTI.h"
#include "NiBinaryStream.h"
#include "NiStream.h"
#include "NiViewerStrings.h"
#include "fnv_win32_key_io.h"
#include <cstring>

namespace FnvNoteIO {
template<class T> inline void Read(NiStream& stream, T& field)
{
    static_assert(sizeof(T) == 4);
    auto* in = stream.m_pkIstr;
    unsigned width = sizeof(T);
    in->m_uiAbsoluteCurrentPos += in->m_pfnRead(in, &field, width, &width, 1);
}

inline void Label(NiViewerStringsArray* strings, const char* name, const char* value)
{
    AppendViewerString(*strings, NiGetViewerString_00a7d5e0(name, value));
}
}
