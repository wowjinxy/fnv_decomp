"""Restore the concrete Win32 form load buffer shared by load and revert."""
from x86_doors import block, edit

BASE_VIRTUALS = '''
// PC 01082048 slots 1..3 are all 00ACBB70. Only form buffers
// have a current object; the base is also instantiated on its own.
TESForm* BGSLoadGameBuffer::GetForm() { return nullptr; }
TESObjectREFR* BGSLoadGameBuffer::GetReference() { return nullptr; }
Actor* BGSLoadGameBuffer::GetActor() { return nullptr; }
'''

FIELDS = '''
#include <stddef.h>
#include <string.h>
static_assert(sizeof(BGSLoadGameBuffer) == 0x10);
static_assert(sizeof(BGSLoadFormBuffer) == 0x30);
static_assert(offsetof(BGSLoadFormBuffer, iFormID) == 0x10);
static_assert(offsetof(BGSLoadFormBuffer, Header) == 0x14);
static_assert(sizeof(BGSLoadFormBuffer::Header) == 9);
static_assert(offsetof(BGSLoadFormBuffer, iSize) == 0x20);
static_assert(offsetof(BGSLoadFormBuffer, pForm) == 0x24);
static_assert(offsetof(BGSLoadFormBuffer, iFlags) == 0x28);
static_assert(offsetof(BGSLoadFormBuffer, iOldChangeFlags) == 0x2c);
static_assert(sizeof(FormChangeMask) == 4);

// 0081DB90: only the base owns the read buffer.
BGSLoadFormBuffer::~BGSLoadFormBuffer() = default;

void BGSLoadFormBuffer::SetForm(TESForm* form) { pForm = form; }

// 00428110 / 00428130: the current flags follow the packed 3-byte ID.
// 0042CE30 / 0086CF00: the previous flags are a separate aligned word.
FormChangeMask BGSLoadFormBuffer::GetChangeFlags()
{
    FormChangeMask result;
    memcpy(&result.flags, Header + 3, sizeof(result.flags));
    return result;
}
void BGSLoadFormBuffer::SetChangeFlags(FormChangeMask flags)
{
    memcpy(Header + 3, &flags.flags, sizeof(flags.flags));
}
FormChangeMask BGSLoadFormBuffer::GetOldChangeFlags() { return iOldChangeFlags; }
void BGSLoadFormBuffer::SetOldChangeFlags(FormChangeMask flags) { iOldChangeFlags = flags.flags; }

// 00849240
void BGSLoadFormBuffer::SetRevertOnly(bool value)
{
    if (value) iFlags |= 4u;
    else iFlags &= ~4u;
}
'''


def form_buffer(text):
    text = edit(text, 'return reinterpret_cast<FormLoadContext*>(Header)->cVersion;',
                'return static_cast<unsigned char>(Header[8]);')
    # 00864450 zeroes 3 + 4 + 1 + 1 bytes, not the following padding.
    text = edit(text, 'reinterpret_cast<FormLoadContext*>(Header)->FormLoadContext::FormLoadContext();',
                'memset(Header, 0, sizeof(Header));')
    text = edit(text, 'reinterpret_cast<FormChangeMask*>(&iOldChangeFlags)->FormChangeMask::FormChangeMask();',
                'iOldChangeFlags = 0;')
    text = edit(text, 'pForm = GetFormByID(iFormID);', 'pForm = TESForm_GetFormByNumericID(iFormID);')
    return edit(text, '// @fnv 0x008a81c0',
                '#include <string.h>\nTESForm* __cdecl TESForm_GetFormByNumericID(unsigned);\n// @fnv 0x008a81c0') + FIELDS


def use_form_buffer(text):
    # The SDK's SetForm macro must not rename this C++ member.
    text = edit(text, '#undef GetForm\n', '#undef GetForm\n#undef SetForm\n')
    text = block(text, 'class RevertLoadFormBuffer\n', 'class RevertFormChangesView\n', '')
    text = edit(text, 'RevertLoadFormBuffer buffer;', 'BGSLoadFormBuffer buffer;')
    text = edit(text, 'buffer.SetSource(key->unk00);', 'buffer.SetOldChangeFlags(key->unk00);')
    text = edit(text, 'buffer.SetMode(1);', 'buffer.SetRevertOnly(true);')
    text = edit(text, 'current->Revert((BGSLoadFormBuffer*)&buffer);', 'current->Revert(&buffer);')
    text = block(text, '// The legacy flag constructor must build directly',
                 '// Buffer-returning access', '')
    text = edit(text, '((LoadFormBufferLegacyFlags*)apLoadGameBuffer)->SetChangeFlags(0);',
                'apLoadGameBuffer->SetOldChangeFlags(0);', 3)
    text = edit(text, 'struct FUN_008c71b0;\n', '')
    text = block(text, 'struct FUN_008c71b0\n', 'struct FUN_0044dee0\n', '')
    text = edit(text, 'current->FUN_0086cf00(reinterpret_cast<FormChangeMask&>(currentVal));',
                'current->SetOldChangeFlags(currentVal.flags);')
    text = edit(text, '((LoadFormBufferLegacyFlags*)current)->FUN_0086cf00(FUN_008c71b0(0));',
                'current->SetOldChangeFlags(0);')
    text = edit(text, 'current->FUN_007037c0(form_);', 'current->SetForm(reinterpret_cast<TESForm*>(form_));')
    text = edit(text, 'current->FUN_007037c0(0);', 'current->SetForm(nullptr);')
    text = edit(text, 'current->FUN_00428110()', 'current->GetChangeFlags()', 3)
    return edit(text, 'currentVal = reinterpret_cast<UnloadFlags&>(current->BGSLoadFormBuffer_GetOldChangeFlags());',
                'currentVal.flags = current->GetOldChangeFlags().flags;')
