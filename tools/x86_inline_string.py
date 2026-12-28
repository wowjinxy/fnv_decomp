"""Unify three Win32 Havok temporary strings, including their ownership."""
from x86_doors import block, edit
from x86_curve_owners import definition

ENV = 'src/havok/common/scenedata/environment/hkxenvironment_gs_ehsc_nogs_noehsc_variant.cpp'
DISPATCH = 'src/havok/physics/collide/dispatch/hkpcollisiondispatcher_gs_ehsc_nogs_noehsc_variant.cpp'
REPLACE = 'src/staging/blk_00d60000_o2_gs_nogs_variant.cpp'
BUFFER = '#include "fnv_win32_inline_string.h"\n'


def inline_string(text, path):
    if path == ENV:
        text = edit(text, 'hkMemoryRouter* getMemoryRouter();', '')
        return block(text, 'class InlineStorageString\n', 'struct hkxEnvironmentTransition\n', BUFFER)
    if path == DISPATCH:
        text = block(text, 'struct InlineStorageString\n', '// @fnv 0x00cfc1d0', BUFFER)
        text = edit(text, definition(text, 'InlineStorageString::~InlineStorageString()'),
                    '''#include "hkArray.h"
#include "fnv_win32_inline_string.inl"

// CC05F0: both CFC1D0 call sites discard the returned stream.
static_assert(offsetof(hkOstream, m_writer) == 8);
void hkOstream::InvokeFromRequest(const InlineStorageString& str)
{
    if (str.cString())
        m_writer->write(str.cString(), str.getLength());
    else
        m_writer->write("(null)", 6);
}''')
    if path == REPLACE:
        return block(text, 'class InlineStorageString\n', '// @fnv 0x00d62190', BUFFER)
    return text
