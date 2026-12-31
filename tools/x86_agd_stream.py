"""Win32 additional geometry stream descriptors and their data blocks."""
from x86_doors import block, edit
from x86_light_types import MAIN


def agd_stream(text, path):
    if path == 'src/staging/blk_00620000_od.cpp':
        text = block(text, 'struct FUN_006399a0_Class\n{\n    void __thiscall SetFlagsFromValue',
                     'namespace fnv_00639a60 {', '#include "fnv_win32_agd_stream.h"\n\n')
        text = block(text, 'class FUN_00639940\n', 'class FUN_00639830 :', '')
        # Keep <new> after unrelated legacy array expressions: introducing
        # its declarations earlier changes their allocator relocations.
        text = edit(text, 'FUN_00639940', 'NiAGDDataStream', 2)
        return text + '\n#include "fnv_win32_agd_record.inl"\n'
    if path == 'src/staging/blk_00ba0000_o2.cpp':
        text = block(text, 'namespace fnv_00ba63e0 {', 'struct S_00ba63e0_ArrBase',
                     '#include "fnv_win32_agd_stream.h"\nnamespace fnv_00ba63e0 {\n')
        return edit(text, 'S_00ba63e0_Elem', 'NiAGDDataStream', 2)
    if path != MAIN + 'niadditionalgeometrydata_o2_variant.cpp':
        return text

    # Preserve the unrelated A746E0 NiLines constructor in this variant.
    for key in ('00a72510', '00a727c0', '00a73080', '00a72330', '00a72530',
                '00a72eb0', '00a730e0', '00a734c0', '00a73e20', '00a746e0',
                '00a72440', '00a73160', '00a73370', '00a73d90', '00a73e40',
                '00a728d0', '00a724e0', '00a73530', '00a727f0'):
        if text.count('// @fnv 0x' + key) != 1:
            raise ValueError('AGD unit changed: ' + key)
    lines = text[text.index('struct Impl00a8a680'):text.index('extern "C" int __cdecl memcmp(')]
    return '''#define FNV64_NITARRAY_INLINE_BODIES
#include "fnv_native_tes_array.inl"
#include "fnv_win32_agd_binary.inl"
#include "fnv_win32_agd_object.inl"

// Other viewer units use 96AD30 and 96AE90 out of line, even though
// the AGD viewer now calls the common AppendViewerString helper.
template void NiTArray<const char*, NiTMallocInterface<const char*>>::SetSize(unsigned);
template void NiTArray<const char*, NiTMallocInterface<const char*>>::SetAt(unsigned, const char* const&);

''' + lines
