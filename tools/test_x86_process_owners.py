"""Cross-unit checks for the shared package target and TryLock helpers."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_process_owners import OWNER, VARIANT, COMMON


def declarations(text):
    lock = text[text.index('namespace s44b130 {'):]
    return ('#include "ActorPackageContext.h"\n'
            + definition(text, 'struct ActorPackage_GetTarget_Helper :') + ';\n'
            + 'namespace s44b130 {\n' + definition(lock, 'struct Lock\n{') + ';\n}\n')


MAIN = r'''
#include <cassert>
#include <cstddef>
static_assert(offsetof(ActorPackageContext, pTarget) == 8);
class TESObjectREFR {};
static unsigned int result;
static void* last;
unsigned int __stdcall record(void* lock) { last=lock; return result; }
unsigned int (__stdcall* DAT_00fdf1b0)(void*) = record;
int main() {
    ActorPackage_GetTarget_Helper context{};
    assert(!context.GetTarget());
    TESObjectREFR object;
    context.pTarget=&object;
    context.iFlags=0x5555;
    assert(context.GetTarget()==&object && context.iFlags==0x5555);
    s44b130::Lock lock;
    assert(!lock.BSCriticalSection_TryLock() && last==&lock);
    result=256;
    assert(lock.BSCriticalSection_TryLock() && last==&lock);
}
'''


def run():
    owner, variant = source(OWNER), source(VARIANT)
    assert all('\n' + sig not in variant for sig in COMMON)
    assert 'MiddleHighProcess_EvaluateOrderAcquireList(' in variant
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-process-') as tmp:
        work = Path(tmp)
        (work / 'owner.cpp').write_text(declarations(owner) + definition(owner, COMMON[0])
            + '\nextern unsigned int (__stdcall* DAT_00fdf1b0)(void*);\nnamespace s44b130 {\n'
            + definition(owner, COMMON[1]) + '\n}\n')
        (work / 'caller.cpp').write_text(declarations(variant) + MAIN)
        for opt in ('Od', 'O2'):
            exe = work / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), 'owner.cpp', 'caller.cpp',
                            '/Fe' + str(exe)], cwd=work, env=env, check=True)
            assert is_native_image(exe, 'x86')
            subprocess.run([str(exe)], cwd=work, check=True, timeout=10)
            release_image(exe)
            print(opt, 'Win32 package target and TryLock result passed')


if __name__ == '__main__':
    run()
