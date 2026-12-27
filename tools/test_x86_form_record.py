"""Win32 production form chunk writer and expansion on the native allocator."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, compile_global_new, is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x64_sources import prepare_selected_tree


def run():
    form = source('src/fallout_shared/tesform.cpp')
    endian = source('src/fallout_shared/tesdescription.cpp')
    skill = source('src/fallout_shared/tesskill.cpp')
    chunk = source('src/staging/blk_00400000_od.cpp')
    manager = source('src/bscore/memorymanager.cpp')
    types = (ROOT / 'tools/x64/fnv_native_tes_form_types.inl').read_text()
    version = source('src/unmapped/debugtexttexture.cpp')
    pointer = (ROOT / 'src/gamebryo2.2/corelibs/nimain/nismartpointer.h').read_text(encoding='latin1')
    code = r'''
#include <cassert>
#include <cstring>
#include "MemoryManagerGlobals.h"
#include "fnv_native_allocator.h"
#include "fnv_save_endian.h"
#include "fnv_append_chunk.h"
#include "fnv_chunk_record.h"
#include "FormRecordHeader.h"
#include "TESForm.h"
#include "fnv_form_record_start.h"
#include "fnv_tes_metadata.h"
static_assert(offsetof(TESForm, iFormFlags) == 8);
'''
    code += '\n'.join([
        next(line for line in endian.splitlines() if line.startswith('unsigned char DAT_011c54ba =')),
        method(endian, 'unsigned char TESForm_QEndianSwapOnSave()'),
        method(pointer, 'MemoryManager* MemoryManager_Instance()'),
        method(manager, 'void* Reallocate(void* pointer,'),
        method(skill, 'void __cdecl TESForm_AddChunk_00485910(unsigned int a,'),
        method(chunk, 'void __thiscall FUN_004141e0_class::CHUNK_Endian()'),
        form[form.index('\nvoid* DAT_011c54cc;'):form.index('class FUN_00484a10_cls')],
        next(line for line in types.splitlines() if line.startswith('bool TESForm::IsTemporary() const')),
        method(form, 'void __fastcall ConvertFormRecordEndian('),
        method(form, 'void TESForm::FinishFormRecord()'),
        'namespace {\n' + types[types.index('constexpr char kFormNames'):types.index('int __cdecl FindFormEnumIndex')],
        next(line for line in types.splitlines() if line.startswith('int TESForm::GetFormType()')),
        next(line for line in types.splitlines() if line.startswith('unsigned TESForm::GetFormID() {')),
        method(version, 'int __cdecl return15()'),
        method(form, 'void TESForm::BeginFormRecord()'),
    ])
    code += r'''
using Byte = unsigned char;
static unsigned dispatches;
static TESForm* receiver;
static void __fastcall observe(TESForm* form, void*)
{
    assert(form == receiver && DAT_011c54d0 == 24);
    const auto* header = static_cast<FormRecordHeader*>(DAT_011c54cc);
    assert(header && header->iFormID == form->iFormID && header->m_usFormVersion == 15);
    assert(!header->length && !header->m_uiVersionControlInfo && !header->m_usHeaderUnknown);
    ++dispatches;
}
static Byte* at(unsigned offset) { return static_cast<Byte*>(DAT_011c54cc) + offset; }
static void expect(unsigned offset, unsigned value, unsigned count)
{
    for (unsigned i = 0; i < count; ++i) {
        unsigned shift = (DAT_011c54ba ? count - i - 1 : i) * 8;
        assert(*at(offset + i) == Byte(value >> shift));
    }
}

int main()
{
    // Isolated Win32 receiver. Only the final virtual notification is observed.
    alignas(TESForm) Byte instance[sizeof(TESForm)]{};
    decltype(&observe) slots[56]{};
    slots[55] = observe;
    auto* table = slots;
    memcpy(instance, &table, sizeof table);
    receiver = reinterpret_cast<TESForm*>(instance);
    receiver->iFormFlags = 0x4000;
    receiver->BeginFormRecord();
    assert(!dispatches && !DAT_011c54cc && !DAT_011c54d0);
    receiver->iFormFlags = 0xffffbfff;
    receiver->iFormID = 0x8213579a;
    for (unsigned i = 0; i < 121; ++i) {
        receiver->cFormType = Byte(i);
        receiver->BeginFormRecord();
        assert(dispatches == i + 1);
        auto* header = static_cast<FormRecordHeader*>(DAT_011c54cc);
        assert(!memcmp(&header->form, kFormNames[i], 4));
        assert(header->flags == (i == 1 ? 0xffffbfffu : 0x30032fe0u));
        FormRecordHeader disk{};
        FnvTES::StartRecord(disk, *receiver, false);
        assert(disk.flags == 0x30032fe0u);
        disk.flags = header->flags;
        assert(!memcmp(&disk, header, sizeof disk));
        receiver->FinishFormRecord();
        assert(header->length == 0);
        FnvMemory::Free(header);
        DAT_011c54cc = nullptr;
    }
    using namespace fnv_00485a70;
    FUN_00485a70_class owner;
    static Byte data[65536];
    for (unsigned i = 0; i < sizeof(data); ++i) data[i] = Byte(i * 17 + 3);
    for (unsigned mode = 0; mode < 2; ++mode) {
        DAT_011c54ba = mode ? 0x80 : 0;
        // Start with a populated 24-byte record header; no TESForm vtable fixture.
        DAT_011c54d0 = 24;
        DAT_011c54cc = ::operator new(24);
        memset(at(0), 0xa5, 24);
        AppendChunk(0x12345678, data, 1);
        assert(DAT_011c54d0 == 31);
        expect(24, 0x12345678, 4);
        expect(28, 1, 2);
        AppendChunk(0x41424344, nullptr, 0);
        assert(DAT_011c54d0 == 37);
        auto record = [](unsigned offset) { return reinterpret_cast<CHUNK*>(at(offset)); };
        void* old = DAT_011c54cc;
        assert(!owner.TESForm_ExpandChunk(record(31), 0));
        assert(DAT_011c54cc == old && DAT_011c54d0 == 37);
        expect(31, 0x41424344, 4);
        expect(35, 0, 2);
        assert(owner.TESForm_ExpandChunk(record(31), 0x123));
        assert(DAT_011c54d0 == 37 + 0x123);
        expect(31, 0x41424344, 4);
        expect(35, 0x123, 2);
        memset(at(37), 0xfe, 0x123);

        const unsigned normal = DAT_011c54d0;
        AppendChunk(0x01020304, data, 65535);
        assert(DAT_011c54d0 == normal + 6 + 65535);
        old = DAT_011c54cc;
        assert(!owner.TESForm_ExpandChunk(record(normal), 1));
        assert(DAT_011c54cc == old && DAT_011c54d0 == normal + 6 + 65535);
        expect(normal, 0x01020304, 4);
        expect(normal + 4, 65535, 2);
        assert(owner.TESForm_ExpandChunk(record(normal), 0));
        const unsigned extended = normal + 6 + 65535;
        AppendChunk(0x11223344, data, 65536);
        assert(DAT_011c54d0 == extended + 16 + 65536);
        assert(FnvMemory::Size(DAT_011c54cc) >= unsigned(DAT_011c54d0));
        expect(extended, 0x58585858, 4);
        expect(extended + 4, 4, 2);
        expect(extended + 6, 65536, 4);
        expect(extended + 10, 0x11223344, 4);
        expect(extended + 14, 0, 2);
        for (int i = 0; i < 24; ++i) assert(*at(i) == 0xa5);
        assert(*at(30) == data[0] && *at(normal - 1) == 0xfe);
        assert(!memcmp(at(normal + 6), data, 65535));
        assert(!memcmp(at(extended + 16), data, 65536));
        // Field-only receiver fixture: no virtual calls or game startup.
        alignas(TESForm) Byte storage[sizeof(TESForm)]{};
        auto* form = reinterpret_cast<TESForm*>(storage);
        FormRecordHeader prefix{0x11223344, 99, 0x01234567, 0x89abcdef,
                                0x012389ab, 0x4567, 0xcdef};
        memcpy(at(0), &prefix, sizeof prefix);
        form->iFormFlags = 0x4000;
        form->FinishFormRecord();
        assert(!memcmp(at(0), &prefix, sizeof prefix));
        form->iFormFlags = 0x8000;
        form->FinishFormRecord();
        expect(0, prefix.form, 4);
        expect(4, DAT_011c54d0 - 24, 4);
        expect(8, prefix.flags, 4);
        expect(12, prefix.iFormID, 4);
        expect(16, prefix.m_uiVersionControlInfo, 4);
        expect(20, prefix.m_usFormVersion, 2);
        expect(22, prefix.m_usHeaderUnknown, 2);
        expect(24, 0x12345678, 4);
        if (mode) ConvertFormRecordEndian(static_cast<FormRecordHeader*>(DAT_011c54cc));
        prefix.length = DAT_011c54d0 - 24;
        assert(!memcmp(at(0), &prefix, sizeof prefix));
        FnvMemory::Free(DAT_011c54cc);
        DAT_011c54cc = nullptr;
    }
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-form-record-') as tmp:
        out = Path(tmp)
        generated = out / 'generated'
        prepare_selected_tree(ROOT, generated, [], 'x86')
        inc = generated / 'include'
        allocator = compile_allocator(cl, env, out, generated)
        operators = compile_global_new(cl, env, out, generated)
        cpp = out / 'record.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(inc), '/Zc:sizedDealloc-', '/FI' + str(inc / 'fnv_x64.h'),
                            str(allocator), str(operators), str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 record test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: 121 form tags, flags, begin/finish, expansion, XXXX and byte orders passed')


if __name__ == '__main__':
    run()
