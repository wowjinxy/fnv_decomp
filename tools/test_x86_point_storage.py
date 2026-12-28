"""Run the native point vector methods with a recording FormHeap boundary."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_point_storage import ALLOC, OWNER, POINTS, CONTEXT


def run():
    unit = source(OWNER)
    for path in (OWNER, POINTS, CONTEXT):
        assert source(path).count(ALLOC + ';') == 1
    text = r'''
#include <cassert>
#include <cstring>
#include <cstddef>
#include <stdexcept>
#include <new>
static unsigned bytes, calls;
static void* result;
void* __cdecl FormHeap_Allocate(unsigned n) {
    ++calls;
    bytes=n;
    return result;
}
'''
    text += definition(unit, 'struct S_0065f7c0\n') + ';\n'
    text += definition(unit, 'unsigned int S_0065f7c0::ComputeValue_0065f7c0()') + '\n'
    text += definition(unit, 'namespace fnv_0065f640 {') + '\n'
    text += definition(unit, ALLOC + '\n') + '\n'
    text += unit[unit.index('struct Elem6_f380\n'):unit.index('bool VecF380::ProcessAndReturnValue_0065f380(')]
    text += definition(unit, 'bool VecF380::ProcessAndReturnValue_0065f380(')
    text += r'''
int main() {
    Elem6_f380 points[5] = {};
    result=points;
    VecF380 v={};
    v.unk00=14;
    v.unk04=25;
    v._Myfirst=v._Mylast=v._Myend=points;
    assert(v.ForwardCall_0065f580()==0x2aaaaaaau);
    assert(!v.ProcessAndReturnValue_0065f380(0) && !calls);
    assert(!v._Myfirst && !v._Mylast && !v._Myend);
    assert(v.ProcessAndReturnValue_0065f380(5));
    assert(v._Myfirst==points && v._Mylast==points && v._Myend==points+5);
    assert(calls==1 && bytes==30);
    try {
        v.ProcessAndReturnValue_0065f380(0x2aaaaaabu);
        assert(false);
    } catch (const std::length_error& e) {
        assert(!std::strcmp(e.what(),"vector<T> too long"));
    }
    assert(!v._Myfirst && !v._Mylast && !v._Myend);
    assert(calls==1 && v.unk00==14 && v.unk04==25);
    assert(Object_AllocateElementStorage_0065f9e0(0,0)==points && bytes==0);
    result=nullptr;
    assert(!Object_AllocateElementStorage_0065f9e0(0x2aaaaaaau,0));
    assert(bytes==0xfffffffcu && calls==3);
    for (unsigned n: {0x2aaaaaabu,0xffffffffu}) {
        try {
            Object_AllocateElementStorage_0065f9e0(n,0);
            assert(false);
        } catch (const std::bad_alloc&) {}
        assert(calls==3);
    }
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-points-') as tmp:
        cpp = Path(tmp) / 'points.cpp'
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: point vector stride, heap forwarding and exceptions passed')


if __name__ == '__main__':
    run()
