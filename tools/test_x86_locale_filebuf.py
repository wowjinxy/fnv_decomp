"""Win32 checks for the mapped locale, filebuf and vector helper owners."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition


def run():
    stem = 'src/staging/blk_00ac0000_od'
    owner = source(stem + '.cpp')
    variant = source(stem + '_ob1_variant.cpp')
    words = source('src/staging/blk_00aa0000_od.cpp')
    alternate = source('src/staging/blk_00aa0000_od_ob1_variant.cpp')
    error = source('src/fallout_shared/facegen/bsfacegenmodel_ob1_variant.cpp')
    assert 'void __cdecl Object_Length_error_Thunk();' in words
    assert 'inline void Object_Length_error_Thunk()' not in variant
    assert 'inline void __cdecl Object_Length_error_Thunk()' in variant
    assert 'FUN_00abc260_cls::AllocateZeroedElementStorage(' not in alternate
    text = '#include <cassert>\n#include <cstddef>\n'
    for name in ('FUN_00abc260_cls', 'FUN_00abc260_frame'):
        decl = definition(words, 'struct ' + name + '\n')
        if name == 'FUN_00abc260_cls':
            assert decl in alternate
        text += decl + ';\n'
    # Observe the allocation boundary and use the host STL for the
    # exception boundary, not the incomplete reconstructed CRT classes.
    text += r'''
#include <stdexcept>
#include <cstring>
static unsigned storage[4], allocated;
extern "C" unsigned* __cdecl Object_AllocateCheckedWords(unsigned n, unsigned zero) {
    assert(n==4 && !zero && !allocated);
    ++allocated;
    return storage;
}
'''
    text += definition(error, 'void __cdecl Object_Length_error_Thunk()\n') + '\n'
    text += definition(words, 'bool FUN_00abc260_cls::AllocateZeroedElementStorage(') + '\n'
    for name in ('FUN_00ace790_class', 'S_00acfb90_Class'):
        decl = definition(owner, 'struct ' + name + '\n')
        assert decl in variant
        text += decl + ';\n'
    text += definition(owner, 'struct FUN_00ec32e3_t\n') + ';\n'
    text += r'''
static_assert(offsetof(FUN_00ace790_class,m_iWordAt04)==4);
static_assert(offsetof(S_00acfb90_Class,unk4c)==0x4c);
static int events;
static bool flushOK, closeOK;
static int file;
void FUN_00ec32e3_t::FUN_00ec32e3(int n) { assert(!events && !n); events=1; }
void FUN_00ec32e3_t::FUN_00ec330b() { assert(events==1); events=2; }
bool S_00acfb90_Class::ProcessEntries_00acfcd0() {
    assert(!events && unk4c==&file); events=1; return flushOK;
}
int __cdecl FUN_00ec9907(void* p) {
    assert(events==1 && p==&file); events=2; return closeOK ? 0 : -1;
}
void S_00acfb90_Class::std_basic_filebuf_char_std_char_traits_char_Init(int a,int b) {
    assert(events==(unk4c ? 2 : 0) && a==0 && b==2); events=3;
}
'''
    for sig in ('void FUN_00ace790_class::IncrementCounter()',
                'void* __thiscall S_00acfb90_Class::UpdateState_00acfb90()'):
        assert sig not in variant
        text += definition(owner, sig) + '\n'
    text += r'''
int main() {
    FUN_00abc260_cls v={1,2,3,storage,storage,storage};
    assert(!v.AllocateZeroedElementStorage(0));
    assert(!allocated && !v.m_0c && !v.m_10 && !v.m_14);
    assert(v.AllocateZeroedElementStorage(4));
    assert(allocated==1 && v.m_0c==storage && v.m_10==storage && v.m_14==storage+4);
    try {
        v.AllocateZeroedElementStorage(0x40000000u);
        assert(false);
    } catch (const std::length_error& e) {
        assert(!std::strcmp(e.what(),"vector<T> too long"));
    }
    assert(allocated==1 && !v.m_0c && !v.m_10 && !v.m_14);
    assert(v.m_00==1 && v.m_04==2 && v.m_08==3);
    const unsigned counts[]={0,17,0xfffffffeu,0xffffffffu};
    for (auto n:counts) {
        events=0;
        FUN_00ace790_class c={91,n};
        c.IncrementCounter();
        assert(events==2 && c.m_iWordAt00==91 && c.m_iWordAt04==(n==~0u?n:n+1));
    }
    for (unsigned mask=0;mask<8;++mask) {
        events=0;
        S_00acfb90_Class f={};
        f.unk4c=(mask&1)?&file:nullptr;
        flushOK=(mask&2)!=0;
        closeOK=(mask&4)!=0;
        assert(f.UpdateState_00acfb90()==(mask==7?&f:nullptr));
        assert(events==3);
    }
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-filebuf-') as tmp:
        cpp = Path(tmp) / 'filebuf.cpp'
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: locale counter, filebuf close/reset and vector limits passed')


if __name__ == '__main__':
    run()
