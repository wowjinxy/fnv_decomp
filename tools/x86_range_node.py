"""Win32 range node methods: use the node layout seen by the debris factory."""
from x86_doors import block, edit

DEBRIS = 'src/staging/blk_00c40000_od_ob1_variant.cpp'


def range_node(text, path):
    if path == DEBRIS:
        text = edit(text, 'extern "C" void* __cdecl NiGetViewerString_00a7d5e0(const char*, const char*);',
                    '#include "NiViewerStrings.h"')
        text = edit(text, 'extern "C" char* __cdecl NiGetViewerString_00a7d5e0(const char* pcPrefix, const char* pcValue);', '')
        text = block(text, 'struct FUN_00c455a0_cls\n', 'struct OwnerWord\n', '')
        return text + '\n#include "fnv_win32_range_node.inl"\n'
    return text
