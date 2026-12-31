"""NiSequence: Win32 loader A47F20 and native 01098454 stream slots."""
from x86_doors import block, edit
from x86_sequence_helper import ANIMATION, CONVERSION

SEQUENCE = 'src/gamebryo2.2/corelibs/nianimation/nisequence.cpp'
CONSOLE = 'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolepersistentsrctexturerendererdata.cpp'


def sequence_loader(text, path):
    if path == 'include/NiSequence.h':
        return '#pragma once\n#include "fnv_win32_sequence.h"\n'
    if path == ANIMATION:
        text = edit(text, 'void NiSequence_CreateObject();', 'NiObject* __cdecl NiSequence_CreateObject();')
        text = edit(text, 'FUN_00a64900(s_sz51, NiSequence_CreateObject);',
                    'NiStream::RegisterObjectLoader(s_sz51, NiSequence_CreateObject);')
        return edit(text, 'NiStream_UnregisterLoader(s_sz51);', 'NiStream::UnregisterObjectLoader(s_sz51);')
    if path == SEQUENCE:
        # The five original entries now share one typed object. MSVC supplies
        # the scalar deleting destructor and the sentinel belongs to Assign.
        return '#include "fnv_win32_sequence.inl"\n'
    if path == CONSOLE:
        # Units 938, 1534 and 2793 still use the StrArr overload. Its only
        # emitting call used to be the sequence loader, now in its own unit.
        text = edit(text, 'inline void StrArr::SetAt(', 'void StrArr::SetAt(')
        return block(text, 'template <class T> inline void NiBinaryStreamLoad(',
                     'namespace fnv_00e8ff60 {', '')
    if path == CONVERSION:
        text = block(text, 'namespace fnv_00a47f20 {', 'void __cdecl _NiFree(void*);', '')
        text = block(text, 'extern "C" void _NiFreeAlias(void*);', 'extern int DAT_0109893c;', '')
        text = block(text, '// NiSequence::NiSequence(const char* pcName,',
                     'extern "C" volatile unsigned long _tls_index;', '')
        text = edit(text, 'extern unsigned int NiSequence_ms_RTTI;', '')
        # A47FCA passes 011F3F48 to 00653290. Keep the old KF adapter's
        # output type local until its callers and pre-4.1 conversion agree.
        return edit(text, 'object->DynamicCast(static_cast<const void*>(&NiSequence_ms_RTTI))',
                    'object->DynamicCast(&NiSequence::ms_RTTI)')
    return text
