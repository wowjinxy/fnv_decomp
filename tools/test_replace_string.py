"""Exercise the projected ReplaceSubstring receiver without the unresolved mutators."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from x64_sources import port_source


def check(arch):
    unit = 'src/fallout_shared/tesobject.cpp'
    source = port_source((ROOT / unit).read_text(encoding='latin1'), unit, arch)
    include = '#include "fnv_native_replace_string.inl"'
    if source.count(include) != 1:
        raise RuntimeError('Missing or repeated native ReplaceString definition')
    start = source.index('namespace fnv_007ab0a0 {')
    end = source.index('extern unsigned int DAT_010173f0;', start)
    receiver = source[start:end] + '}  // namespace fnv_007ab0a0\n'
    cl, env = find_msvc(arch)
    with TemporaryDirectory(ignore_cleanup_errors=True) as temp:
        probe = Path(temp) / 'probe.cpp'
        probe.write_text('#include <stddef.h>\n#include <stdint.h>\n' + receiver + include + r'''
int main()
{
    fnv_007ab0a0::ReplaceString s = {};
    char buffer[34] = {};
    s.m_pContainerProxy = &s;
    s._Mysize = 4;
    const unsigned capacities[] = {0, 15, 16, 31, 0x80000000u, 0xffffffffu, 15};
    for (unsigned cap : capacities) {
        s._Myres = cap;
        char* expected;
        if (cap < 16) {
            s._Bx._Buf[0] = 'i';
            expected = s._Bx._Buf;
        } else {
            s._Bx._Ptr = buffer + 1;
            expected = buffer + 1;
        }
        if (s._Myptr() != expected || s._Myptr() != expected) return 1;
        if (s.m_pContainerProxy != &s || s._Mysize != 4 || s._Myres != cap) return 2;
        if (cap != 15 && cap != 16 && cap != 31) continue;
        for (unsigned i = 0; i <= cap; ++i) expected[i] = 'x';
        if (s._Inside(nullptr) || !s._Inside(expected) || !s._Inside(expected + 3)) return 3;
        if (s._Inside(expected + 4) || s._Inside(expected + 5) || s._Inside(buffer)) return 4;
        s._Eos(cap);
        if (s._Mysize != cap || expected[cap] != 0 || expected[cap - 1] != 'x') return 5;
        if (s._Inside(expected + cap) || !s._Inside(expected + cap - 1)) return 6;
        s._Eos(0);
        if (s._Inside(expected) || expected[0] != 0 || expected[1] != 'x') return 7;
        if (s._Myptr() != expected || s._Myres != cap || s.m_pContainerProxy != &s) return 8;
        s._Mysize = 4;
    }
}
''', encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = Path(temp) / ('probe-' + opt[1:] + '.exe')
            subprocess.run([cl, '/nologo', '/MT', opt, '/I' + str(ROOT / 'tools/x64'),
                            'probe.cpp', '/Fe:' + str(image)], cwd=temp, env=env, check=True)
            subprocess.run([image], cwd=temp, env=env, check=True, timeout=10)
            print(arch, opt, 'string storage selection passed')


if __name__ == '__main__':
    for target in ('x86', 'x64'):
        check(target)
