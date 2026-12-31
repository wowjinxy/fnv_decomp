"""Win32 metrics output array: PC RTTI 010A1460; module pointers are owned."""
from x86_doors import block
from x86_scene_defaults import NI

MAIN = NI + 'nimaterial.cpp'


def metrics(text, path):
    if path == MAIN:
        if not text.rstrip().endswith('LeaveCriticalSection(&DAT_011f600c);\n}'):
            raise ValueError('Unexpected metrics shutdown tail')
        return text[:text.index('struct ArrayStandIn\n')] + '#include "fnv_win32_metrics.inl"\n'
    if path == 'src/staging/blk_00a80000_o2.cpp':
        return block(text, 'struct StaticKeyB5542 {', '#include "NiBMPReader.h"', '')
    if path == 'src/bsshader/bsfogproperty.cpp':
        return block(text, 'void __cdecl ReleaseObjectArray(void*);', '// @fnv 0x00a99f30', '')
    return text
