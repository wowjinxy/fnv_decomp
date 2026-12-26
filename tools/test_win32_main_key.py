"""Check the native INI main key extraction with the real CRT."""
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image


def main():
    code = function(unit('src/staging/blk_00c40000_od.cpp'), '// @fnv 0x00c43da0')
    cl, env = find_msvc('x86')
    with TemporaryDirectory() as temp:
        source = Path(temp) / 'ini.cpp'
        source.write_text('#include <cassert>\n#include <cstring>\n' + code + r'''
struct Setting { unsigned unused[2]; const char* path; };
static_assert(sizeof(Setting) == 12);

static void check(const char* path, const char* expected) {
    Setting setting = {{}, path};
    char buffer[66];
    std::memset(buffer, '!', sizeof(buffer));
    CopyMainNameFromPath(reinterpret_cast<int>(&setting), buffer + 1);
    assert(buffer[0] == '!' && buffer[65] == '!');
    assert(!std::strcmp(buffer + 1, expected));
}
int main() {
    CopyMainNameFromPath(0, nullptr);
    check(nullptr, "MAIN");
    check("no separator", "MAIN");
    check("a:b:c", "b:c");
    check(":", "");
    char longest[65];
    std::memset(longest, 'x', 64);
    longest[0] = ':';
    longest[64] = 0;
    check(longest, longest + 1);
}
''', encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = source.with_name(mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/' + mode, source, '/Fe:' + str(exe)],
                           env=env, cwd=temp, check=True)
            subprocess.run([exe], cwd=temp, check=True)
            release_image(exe)
            print(f'Win32 {mode} INI main key and bounds passed')


if __name__ == '__main__':
    main()
