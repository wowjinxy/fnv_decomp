"""Exercise the actual Win32 load-buffer fields and virtual dispatch."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_save_maps import FOLDER, SAVE


def run():
    base = source(FOLDER + 'bgsloadgamebuffer.cpp')
    buf = source(FOLDER + 'bgsloadformbuffer.cpp')
    caller = source(SAVE)
    assert 'RevertLoadFormBuffer' not in caller
    assert caller.count('->SetOldChangeFlags(') == 5
    assert 'buffer.SetRevertOnly(true);' in caller
    assert 'current->Revert(&buffer);' in caller
    code = [FIXTURE]
    code += [method(base, name) for name in ('BGSLoadGameBuffer::BGSLoadGameBuffer()',
             'BGSLoadGameBuffer::~BGSLoadGameBuffer()', 'unsigned char BGSLoadGameBuffer::GetVersion()')]
    code.append(base[base.index('// PC 01082048 slots'):])
    code += [method(buf, name) for name in ('BGSLoadFormBuffer::BGSLoadFormBuffer()',
             'unsigned char BGSLoadFormBuffer::GetVersion()', 'TESForm* BGSLoadFormBuffer::GetForm()',
             'TESObjectREFR* BGSLoadFormBuffer::GetReference()', 'Actor* BGSLoadFormBuffer::GetActor()',
             'bool BGSLoadFormBuffer::IsFlag2Set()')]
    code += [buf[buf.index('static_assert(sizeof(BGSLoadGameBuffer)'):], TEST]
    check('save_buffers', '\n'.join(code),
          ('include/FormChangeMask.h', 'include/BGSLoadGameBuffer.h', 'include/BGSLoadFormBuffer.h'))


FIXTURE = r'''
#include <cassert>
#include <new>
#include <cstddef>
#include <cstring>
#include "BGSLoadFormBuffer.h"
struct Manager { unsigned char GetLoadState() { return 73; } } owner, *g_BGSSaveLoadGame = &owner;
class TESForm {
public:
    bool ref = false, actor = false;
    virtual bool GetIsReference() const { return ref; }
    virtual bool IsActor() { return actor; }
};
class TESObjectREFR : public TESForm {};
class Actor : public TESObjectREFR {};
Actor target;
unsigned lookups;
TESForm* TESForm_GetFormByNumericID(unsigned id) {
    ++lookups;
    return id == 81 ? &target : nullptr;
}
'''

TEST = r'''
int main() {
    BGSLoadGameBuffer empty;
    assert(empty.GetVersion() == 73 && !empty.GetActor() && !empty.GetReference() && !empty.GetForm());
    alignas(BGSLoadFormBuffer) unsigned char raw[0x30];
    memset(raw, 0xAB, sizeof(raw));
    auto* buf = new (raw) BGSLoadFormBuffer;
    BGSLoadGameBuffer* view = buf;
    assert(!view->pBuffer && !view->iBufferPosition && !view->iBufferSize);
    assert(!buf->iFormID && !buf->iSize && !buf->pForm && !buf->iFlags && !buf->iOldChangeFlags);
    for (int j = 0; j < 9; ++j) assert(!buf->Header[j]);
    for (int j = 0x1d; j < 0x20; ++j) assert(raw[j] == 0xAB);
    memset(buf->Header, 0xE8, sizeof(buf->Header));
    buf->SetOldChangeFlags(0xA0000042u);
    buf->SetChangeFlags(0x81234567u);
    assert(buf->GetChangeFlags().flags == 0x81234567u);
    assert(buf->GetOldChangeFlags().flags == 0xA0000042u);
    assert(raw[0x16] == 0xE8 && raw[0x17] == 0x67 && raw[0x1a] == 0x81 && raw[0x1b] == 0xE8);
    assert(view->GetVersion() == 0xE8);
    buf->iFlags = 0xFFF00011u;
    buf->SetRevertOnly(true);
    assert(buf->iFlags == 0xFFF00015u && !view->GetActor() && !lookups);
    buf->SetRevertOnly(false);
    assert(buf->iFlags == 0xFFF00011u);
    buf->iFlags |= 2;
    assert(!view->GetForm() && lookups == 1);
    buf->iFormID = 81;
    assert(view->GetForm() == &target && !view->GetReference() && !view->GetActor());
    target.ref = true;
    assert(view->GetReference() == &target && !view->GetActor());
    target.actor = true;
    assert(view->GetActor() == &target && lookups == 2);
    buf->SetForm(nullptr);
    assert(view->GetActor() == &target && lookups == 3);
    buf->pBuffer = static_cast<char*>(::operator new(4));
    buf->~BGSLoadFormBuffer();
}
'''

if __name__ == '__main__':
    run()
