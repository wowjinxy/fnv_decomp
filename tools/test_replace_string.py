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
        probe.write_text('#include <stddef.h>\n' + receiver + include + r'''
int main()
{
    fnv_007ab0a0::ReplaceString s = {};
    char buffer[32] = "heap";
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
            s._Bx._Ptr = buffer;
            expected = buffer;
        }
        if (s._Myptr() != expected || s._Myptr() != expected) return 1;
        if (s.m_pContainerProxy != &s || s._Mysize != 4 || s._Myres != cap) return 2;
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
