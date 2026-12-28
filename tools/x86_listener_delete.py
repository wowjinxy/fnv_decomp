"""Win32 controller deletion via two embedded interfaces, not generic Derived."""
from hashlib import sha256
from x86_doors import block, edit

STAGE = 'src/staging/blk_00'
DELETE = STAGE + '8c0000_od.cpp'
CONTROLLER = STAGE + 'c60000_o2.cpp'
HEADER = '#include "fnv_win32_listener_entry.h"\n'
ENTRIES = {
    STAGE + '8c0000_o2.cpp': ('dd3b5ea566c0a4a1746578c031e713a0a6551db4f338d2cea1f36ca1214898ce',
                              'ListenerDeletion', '008D1550', '0x410'),
    STAGE + '9c0000_o2.cpp': ('900c98a906b5a3147022a084c3561b9dff3d7c2bf8e25f10b16054e81a09f81e',
                              'ContextDeletion', '009C6A20', '0x3e0'),
}

PRIMARY = '''// 008D1130 -> 008D1160 -> 00C705C0. 0087E9B0 forwards to 00553380.
void __cdecl ourMemalignFree(void*);
void* FnvCharacter::ControllerDeletion::destroy(unsigned flags)
{
    destruct();
    if (flags & 1)
        ourMemalignFree(this);
    return this;
}

'''

DESTRUCT = '''
// 008D1160: qualified, non-deleting call. 00C70C60 also uses this
// destructor, but inlines the aligned release rather than calling 0087E9B0.
void FnvCharacter::ControllerDeletion::destruct()
{
    using Owner = fnv_00c705c0::FUN_00c705c0;
    static_assert(offsetof(Owner, unk0C) - offsetof(hkpCharacterContext, unk0C) == 0x3e0);
    static_assert(sizeof(hkpCharacterContext) == 0x30);
    static_assert(offsetof(Owner, ref594) - sizeof(fnv_00c705c0::ListenerBase) == 0x410);
    reinterpret_cast<Owner*>(this)->Owner::~Owner();
}
'''


def listener_delete(text, path):
    if path in ENTRIES:
        digest, name, address, offset = ENTRIES[path]
        if sha256(text.encode()).hexdigest() != digest:
            raise ValueError('Check controller entry ' + address)
        return HEADER + f'''// {address} -> 008D1130
void* FnvCharacter::{name}::destroy(unsigned flags)
{{
    auto* owner = reinterpret_cast<unsigned char*>(this) - {offset};
    return reinterpret_cast<ControllerDeletion*>(owner)->destroy(flags);
}}
'''
    if path == DELETE:
        text = block(text, 'struct FUN_008d1160_Class\n', 'struct GlobalObject2_0096a2d0\n', HEADER)
        return block(text, 'void __cdecl CallWithParam(int);\n\nstruct FUN_008d1130_Class',
                     'extern "C" void __fastcall FUN_00a6d220', PRIMARY)
    if path == CONTROLLER:
        text = block(text, 'struct FUN_008d1160_Class\n', 'struct FUN_00c70c60_Class', HEADER)
        text = edit(text, 'struct FUN_00c70c60_Class : FUN_008d1160_Class',
                    'struct FUN_00c70c60_Class : FnvCharacter::ControllerDeletion')
        text = edit(text, '    FUN_00c705c0();\n    if ((abFree & 1)', '    destruct();\n    if ((abFree & 1)')
        end = '}  // namespace fnv_00c705c0\n'
        return edit(text, end, end + DESTRUCT)
    return text
