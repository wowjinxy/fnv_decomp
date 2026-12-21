"""Replace the x86 VB manager's aliases with the native device-backed owner."""

def port_vertex_buffers(source, path):
    if path == 'include/NiDX9VertexBufferManager.h':
        return '#pragma once\n#include "fnv_dx9_vertex_buffers.h"\n'
    if path == 'src/staging/blk_00e80000_o2.cpp':
        # Discard only the x86 constructor shell and its private map specializations.
        start = source.index('struct ComStub {\n')
        stop = source.index('extern "C" void (__stdcall* DAT_00fdf1c0)(void*);', start)
        # Use NiStream's struct tag before this unit declares the NiObjectNET vtable.
        return '#include "../../include/NiStream.h"\n' + source[:start] + source[stop:]
    if path == 'src/staging/blk_00e80000_o2_rtm_variant.cpp':
        start = source.index('typedef NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned int,\n')
        stop = source.index('#include "../../include/NiPoint3.h"', start)
        source = source[:start] + source[stop:]
        for start_text, stop_text in (
            ('struct Item_cd60 {', 'template <class TAlloc, class TKEY, class TVAL>\ninline void*'),
            ('// RemoveAll cannot throw; inlined map destruction', 'template <class TAlloc, class TKEY, class TVAL>\n__forceinline NiTMapBase'),
            ('template <>\ninline void VertexBufferMapBase::GetNext', 'extern "C" void __cdecl ShutdownE6EC20();'),
        ):
            start = source.index(start_text)
            stop = source.index(stop_text, start)
            source = source[:start] + source[stop:]
    return source
