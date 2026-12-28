"""Check Win32 NiNode* buffer lifecycle without constructing live scene nodes."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image


def run():
    cl, env = find_msvc('x86')
    owner = unit('src/staging/blk_00460000_od.cpp')
    code = r'''
#include <cassert>
#include <cstring>
class NiNode { public: int tag; };
#include "fnv_win32_node_array.inl"
static NiNode* storage[5];
static unsigned allocations, frees, resized;
void* FormHeap_Allocate(unsigned bytes) {
    assert(bytes == 12 && allocations == frees);
    ++allocations;
    return storage;
}
void FormHeapFreeAndLog_00401030(void* block) {
    assert(block == storage && allocations == frees + 1);
    ++frees;
}
void* Reallocate(void* block, unsigned bytes) {
    assert(block == storage && bytes == 20);
    ++resized;
    return storage;
}
'''
    for name in ('BSSimpleArray', '~BSSimpleArray'):
        code += 'template <>\n' + function(owner, 'BSSimpleArray<NiNode*>::' + name + '()')
    code += r'''
int main() {
    NiNode node{88}, other{89};
    storage[0] = &node;
    {
        NodePointerArray a;
        assert(!a.pBuffer && !a.GetSize() && !a.SimpleArrayStorage && !allocations);
        a._InitialSetup(1, 3);
        assert(a.GetSize() == 3 && a.SimpleArrayStorage == 3 && a.GetAt(0) == &node);
        a.GetAt(1) = &other;
        assert(storage[1] == &other);
        a.Clear(false);
        assert(!a.GetSize() && !frees && a.SimpleArrayStorage == 3 && a.pBuffer == storage);
        assert(a._Reallocate(a.pBuffer, 5) == storage && resized == 1);
        a.Clear(true);
        assert(!a.pBuffer && !a.SimpleArrayStorage && frees == 1);
        a.Clear(true);
    }
    assert(allocations == 1 && frees == 1);
    {
        NodePointerArray a;
        a._InitialSetup(3, 1);
        assert(a.GetSize() == 1 && a.SimpleArrayStorage == 3);
    }
    assert(allocations == 2 && frees == 2 && node.tag == 88 && other.tag == 89);
}
'''
    with TemporaryDirectory(prefix='node-array-') as folder:
        temp = Path(folder)
        cpp = temp / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'tools/x64'), '/I' + str(ROOT / 'include'),
                            str(cpp), '/Fe:' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'node-array storage, reuse and release passed')


if __name__ == '__main__':
    run()
