"""Win32 animation note loaders, shared text keys and counted NiString."""
import re

from x86_anim_notes import ANIM, SDM, UNIT
from x86_bool_data import SHELL
from x86_doors import block, edit
from x86_fixed_string import MAIN

STRING = MAIN + 'nistring.cpp'
PALETTE = MAIN + 'nidefaultavobjectpalette.cpp'
GRAB = ANIM + 'bsgrabiknote.cpp'
LOOK = ANIM + 'bslookiknote.cpp'


def string_owner(text):
    # The three unrelated local shells all hold the same NiString handle.
    # Retain the original buffer allocation, length refresh and release order.
    text = block(text, 'struct StringPointerRecord', '// @fnv 0x00a88c00', '''#include <cstdlib>
#include <cstring>
#include "fnv_native_allocator.h"
#include "fnv_win32_ni_string.h"

''')
    text = block(text, 'bool FUN_00a88c00_shell::NiString_ToFloat', '// @fnv 0x00a88b80', '''bool NiString::ToFloat(float& value) const
{
    if (!m_kHandle)
        return false;
    value = static_cast<float>(std::atof(m_kHandle));
    if (value != 0.0f)
        return true;
    // ECBF20 is strpbrk. A minus OR a zero anywhere passes this check.
    const char* hit = std::strpbrk(m_kHandle, "-0");
    return hit && hit - m_kHandle >= 0;
}

char* __cdecl AllocStringHandle(const char*);
''')
    text = edit(text, 'MyStr& MyStr::AssignString(', 'NiString::NiString(')
    text = block(text, '    return *this;', '// @fnv 0x00a88bc0', '}\n\n')
    text = edit(text, 'void S00a88bc0::ReleaseHandle()', 'NiString::~NiString()')
    text = edit(text, '_NiFreeAlias(tmp - 12);', '_NiFree_00aa10f0(tmp - 12);')
    text = block(text, 'void* __cdecl _NiMalloc(', '// Allocates a handle', '\n')
    return edit(text, '_NiMalloc(uiRet)', '_NiMalloc_00aa1070(uiRet)')


def ik_notes(text, path):
    if path == STRING:
        return string_owner(text)
    if path == SDM:
        for i, name, factory in ((63, 'BSGrabIKNote', 'BSGrabIKNote_CreateObject'),
                                 (64, 'BSLookIKNote', 'CreateLookIKNote')):
            if f'static const char s_sz{i}[] = "{name}";' not in text:
                raise ValueError(f'Check {name} loader')
            text = edit(text, f'void {factory}();', f'NiObject* __cdecl {factory}();')
            text = edit(text, f'FUN_00a64900(s_sz{i}, {factory});',
                        f'NiStream::RegisterObjectLoader(s_sz{i}, {factory});')
        return text
    if path == SHELL:
        # Move 00A44850 out of the staging unit to the actual base class.
        return block(text, 'struct FUN_00a44850_holder : NiObject',
                     'extern MemoryManager g_memoryManager;', '')
    if path == 'include/NiDefaultAVObjectPalette.h':
        return edit(text, '    virtual void LoadBinary(NiStream&);',
                    '    virtual void LoadBinary(NiStream&);\n    bool RegisterStreamables(NiStream&) override;')
    if path == PALETTE:
        # 00A6E540 jumps to the same 00A84C70 parent wrapper, not a note.
        text = edit(text, 'bool __stdcall BSAnimNote_RegisterStreamables(void*);', '')
        return block(text, 'bool __stdcall NiDefaultAVObjectPalette_RegisterStreamables(',
                     '\n}', '''bool NiDefaultAVObjectPalette::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);''')
    if path == 'include/BSAnimNote.h' or path == 'include/BSLookIKNote.h':
        return '#pragma once\n#include "fnv_win32_ik_notes.h"\n'
    if path not in (UNIT, GRAB, LOOK):
        return text
    expected = {
        UNIT: '44930 44880 448c0 84c70 44bf0 44a90 44a30',
        GRAB: '44350 44360 44310 44380 43f10 443c0 44530 445c0 44650 44430',
        LOOK: '43f70 43f80 43f90 43fb0 43f30 44130 44190 43ff0 44050 441f0',
    }
    if re.findall(r'^// @fnv 0x(\w+)', text, re.M) != ['00a' + a for a in expected[path].split()]:
        raise ValueError(f'Review animation note owners in {path}')
    if path == UNIT:
        text = block(text, 'struct TimedTextEntry', '// @fnv 0x00a448c0',
                     '#include "fnv_win32_anim_note.inl"\n\n')
        return text[:text.index('// FUN_00a84c70')].rstrip() + '\n'
    owner = 'grab' if path == GRAB else 'look'
    return f'#include "fnv_win32_{owner}_ik.inl"\n'
