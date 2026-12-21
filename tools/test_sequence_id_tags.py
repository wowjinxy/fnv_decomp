"""Win32 fixed-string reads and NiControllerSequence ID-tag lifetime."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import RENDERER, prepare_headers, section

SOURCE = 'src/gamebryo2.2/corelibs/nianimation/nicontrollersequence.cpp'


def bodies():
    return '\n'.join((
        section(RENDERER + 'nid3dhlslpixelshader.cpp', 'inline bool NiFixedString::Exists()\n',
                'inline bool NiFixedString::Exists() const'),
        section(RENDERER + 'nid3dshader.cpp', 'inline unsigned int NiFixedString::GetLength()'),
        section('src/fallout_shared/tesmodeltextureswap.cpp', 'int NiFixedString::IsNotEmpty() const'),
        section(SOURCE, 'inline NiFixedString& NiFixedString::operator=(const NiFixedString&'),
        section(SOURCE, 'struct NiControllerSequence__IDTag', end='\n};'),
        section(SOURCE, 'void NiControllerSequence__IDTag::ResetStrings()'),
        section(SOURCE, 'struct FUN_00a30750_shell', end='\n};'),
        section(SOURCE, 'void FUN_00a30750_shell::NiControllerSequence_IDTag_dtor()'),
        section(SOURCE, 'static void Release33130(', 'static void Assign33130('),
        section(SOURCE, 'class A1400StringGroup', end='\n};'),
        section(SOURCE, 'A1400StringGroup& A1400StringGroup::NiControllerSequence_IDTag_Operator_Set('),
    ))


PROBE = r'''
#include <cassert>
#include <windows.h>
#include "NiFixedString.h"
#include "fnv_native_allocator.h"
#include "fnv_native_string_table.inl"
#include "sequence_tags.inl"

static_assert(sizeof(NiControllerSequence__IDTag) == 0x14);
static_assert(sizeof(FUN_00a30750_shell) == 0x14 && sizeof(A1400StringGroup) == 0x14);

static void exercise(char* shared, char* empty) {
    char* sentinel = NiGlobalStringTable::ms_pcEmptyString;
    auto refs = [&](int normal, int blank) {
        assert(StringRecord(shared)->refs == normal && StringRecord(empty)->refs == blank);
        if (sentinel) assert(StringRecord(sentinel)->refs == 1);
    };
    {
        // Only absence is the sentinel; the interned empty string is present.
        NiFixedString absent, blank(""), named("shared");
        auto check = [](NiFixedString& value, bool present, unsigned length) {
            const NiFixedString& view = value;
            assert(value.Exists() == present && view.Exists() == present);
            assert(view.IsNotEmpty() == static_cast<int>(present) && value.GetLength() == length);
        };
        check(absent, false, 0);
        check(blank, true, 0);
        check(named, true, 6);
        refs(2, 2);
    }
    refs(1, 1);
    {
        A1400StringGroup src, dst;
        Assign33130(src.m_kName0, shared);
        Assign33130(src.m_kName0, shared);
        Assign33130(src.m_kName2, "");
        Assign33130(src.m_kName4, shared);
        Assign33130(dst.m_kName1, shared);
        refs(4, 2);
        assert(&dst.NiControllerSequence_IDTag_Operator_Set(src) == &dst);
        dst.NiControllerSequence_IDTag_Operator_Set(dst);
        assert(dst.m_kName0.m_kHandle == shared && dst.m_kName4.m_kHandle == shared);
        assert(dst.m_kName1.m_kHandle == sentinel && dst.m_kName3.m_kHandle == sentinel);
        assert(dst.m_kName2.m_kHandle == empty);
        refs(5, 3);
        Assign33130(dst.m_kName2, nullptr);
        assert(dst.m_kName2.m_kHandle == sentinel);
        refs(5, 2);
    }
    refs(1, 1);
    for (unsigned mask = 0; mask < 32; ++mask) {
        NiControllerSequence__IDTag tag{};
        FUN_00a30750_shell other{};
        char** fields[] = {&tag.m_kAVObjectName, &tag.m_kPropertyType, &tag.m_kCtlrType,
                           &tag.m_kCtlrID, &tag.m_kInterpolatorID};
        int normal = 0, blank = 0;
        for (unsigned i = 0; i < 5; ++i) {
            const char* value = nullptr;
            if (mask & (1u << i)) {
                value = i % 2 ? empty : shared;
                if (i % 2) ++blank; else ++normal;
            }
            *fields[i] = NiGlobalStringTable::AddString(value);
            other.m_kPointA[i] = NiGlobalStringTable::AddString(value);
        }
        refs(1 + 2 * normal, 1 + 2 * blank);
        tag.ResetStrings();
        for (auto field : fields) assert(*field == sentinel);
        tag.ResetStrings();
        refs(1 + normal, 1 + blank);
        other.NiControllerSequence_IDTag_dtor();
        refs(1, 1);
    }
}

int main() {
    assert(FnvMemory::Initialize());
    NiGlobalStringTable__SDMInit();
    auto& sentinel = NiGlobalStringTable::ms_pcEmptyString;
    assert(!sentinel);
    StringHeader* records[3];
    {
        NiFixedString shared("shared"), empty(""), marker("sentinel");
        records[0] = StringRecord(shared.m_kHandle);
        records[1] = StringRecord(empty.m_kHandle);
        records[2] = StringRecord(marker.m_kHandle);
        exercise(shared.m_kHandle, empty.m_kHandle);
        // A live marker distinguishes a canonical sentinel check from a null check.
        sentinel = marker.m_kHandle;
        exercise(shared.m_kHandle, empty.m_kHandle);
        sentinel = nullptr;
        NiGlobalStringTable_FreeUnusedStrings();
        for (auto* rec : records) assert(FnvMemory::Size(rec) && rec->refs == 1);
    }
    for (auto* rec : records) assert(rec->refs == 0);
    NiGlobalStringTable__SDMShutdown();
    for (auto* rec : records) assert(!FnvMemory::Size(rec));
}
'''


def run():
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    (ROOT / 'out').mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='sequence-tags-', dir=ROOT / 'out') as folder:
        out = Path(folder)
        env.update(TEMP=folder, TMP=folder)
        probe = out / 'tags.cpp'
        probe.write_text(PROBE)
        prepare_headers(out, runtime, probe)
        (out / 'sequence_tags.inl').write_text(bodies(), encoding='latin1')
        exe = out / 'tags.exe'
        for mode in ('/Od', '/O2'):
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', mode,
                            '/FI' + str(runtime / 'fnv_x64.h'), '/I' + folder, '/I' + str(runtime),
                            str(probe), str(runtime / 'fnv_native_allocator.cpp'),
                            str(runtime / 'fnv_native_global_new.cpp'), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 sequence ID-tag test')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=20)
            print(f'Win32 {mode}: string reads, ID-tag assignment, 32 field masks, reset and destruction passed')


if __name__ == '__main__':
    run()
