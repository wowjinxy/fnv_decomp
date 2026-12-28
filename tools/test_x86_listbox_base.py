"""Test the generated ItemChange list constructor at its external boundaries."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition


def run():
    unit = source('src/fallout/interface/listbox.cpp')
    text = r'''
#include <cassert>
#include <cstring>
#include <new>
int FUN_01070418[1];
void* DAT_01070890;
static unsigned char* base;
static int phase;
struct SL {
    void* links[2];
    SL() {
        assert(!phase && static_cast<void*>(this)==base+4);
        int* table;
        std::memcpy(&table,base,4);
        assert(table==FUN_01070418);
        ++phase;
    }
};
'''
    text += unit[unit.index('struct FUN_007240c0_shell'):unit.index('extern void* DAT_01070890;')]
    text += definition(unit, 'void* __thiscall FUN_007240c0_shell::DoNothing_007240c0()')
    text += r'''
void FUN_00730810::ListBox_ItemChange_SetFlag(int a,int b) {
    assert(phase==1 && a==0 && b==1 && (void*)this==base);
    assert(vtable==reinterpret_cast<int*>(&DAT_01070890));
    assert(!scrollbar && !selected && !container && !templateName);
    assert(!flags && !nextIndex && !totalHeight && !lastSelection && !lastScrollbar);
    ++phase;
}
void AddToHeadList(FUN_00730810* list) {
    assert(phase==2 && (void*)list==base);
    ++phase;
}
'''
    text += definition(unit, 'FUN_00730810::FUN_00730810()')
    text += r'''
int main() {
    alignas(16) unsigned char bytes[sizeof(FUN_00730810)];
    base=bytes;
    std::memset(base,0xcd,sizeof(bytes));
    ::new(base) FUN_00730810();
    assert(phase==3);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-listbox-') as tmp:
        cpp = Path(tmp) / 'listbox.cpp'
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: list base and registration order passed')


if __name__ == '__main__':
    run()
