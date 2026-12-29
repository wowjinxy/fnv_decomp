"""Exercise the Win32 startup name and the progress export's first column."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source


def run():
    cl, env = find_msvc('x86')
    startup = source('src/staging/blk_004a0000_od.cpp')
    player = source('src/fallout/ai/playercharacter.cpp')
    fill = method(startup, 'void __cdecl FillUserNameGlobal(const char* pcHeading)')
    owner, = [line for line in startup.splitlines() if line.startswith('char FnvStartup::UserName[')]
    a = player.index('    if (FnvStartup::UserName[0])')
    column = player[a:player.index('    qpTd->WriteStr(', a)]
    with TemporaryDirectory(prefix='fnv-startup-name-') as tmp:
        cpp = Path(tmp) / 'name.cpp'
        cpp.write_text(r'''
#include "fnv_win32_startup_name.h"
#include "fnv_program_flow.h"
#include <cassert>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>
''' + owner + r'''
static_assert(sizeof(FnvStartup::UserName) == 260);
std::string input, heading, message;
int calls;
bool success;
int __stdcall GetUserNameA(char* dest, unsigned long* size) {
    assert(dest == FnvStartup::UserName && *size == 260);
    if (!success) return 0;
    *size = input.size() + 1;
    std::memcpy(dest, input.c_str(), *size);
    return 1;
}
const char* PrepareScriptMessage(const char* p, bool flag) {
    assert(p == FnvStartup::UserName && !flag);
    return p;
}
void __cdecl ProgramFlow(const char* text, ...) {
    if (++calls % 2) {
        assert(!std::strcmp(text, "%s"));
        va_list args;
        va_start(args, text);
        heading = va_arg(args, const char*);
        va_end(args);
    } else message = text;
}
void xFormat(std::string* out, const char* fmt, const char* value) {
    assert(!std::strcmp(fmt, "%s\t"));
    *out = value;
}
''' + fill + r'''
std::string firstColumn() {
    std::string qpqRa;
''' + column + r'''
    return qpqRa;
}
int main() {
    assert(firstColumn() == "UNKNOWN");
    FillUserNameGlobal("first");
    assert(!calls && firstColumn() == "UNKNOWN");
    success = true;
    for (auto& name : {std::string("test%name"), std::string(240, 'x'), std::string("X"), std::string()}) {
        input = name;
        calls = 0;
        FillUserNameGlobal("header");
        assert(calls == 2 && heading == "header" && message == "Computer Name: " + name);
        assert(firstColumn() == (name.empty() ? "UNKNOWN" : name));
    }
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 startup name test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: startup name, diagnostics and export fallback passed')


if __name__ == '__main__':
    run()
