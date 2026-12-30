"""Exercise Win32's actual narrow CRT and script cursor at 005AF160."""
from test_x86_actor_stop import source
from test_x86_pair_map import check


def run():
    script = source('src/fallout_shared/tesscriptcompiler.cpp')
    line = script[script.index('struct Line95\n'):script.index('struct Queue95\n')]
    begin = script.index('::strcpy_s(line8->input,')
    shift = script[begin:script.index('apCompileData->m_uiLastLineNumber = line8->number;', begin)]
    radio = source('src/fallout/audio/falloutradio.cpp')
    ext = radio[radio.index('::strcpy_s(ext, 4, dot + 1);'):][:len('::strcpy_s(ext, 4, dot + 1);')]
    check('bounded_copy', '\n'.join((script.splitlines()[0], r'''
#include <cassert>
#include <cerrno>
#include <cstring>
#include <cstdlib>
#include <cstddef>
''', line, r'''
static_assert(offsetof(Line95, input) == 4 && offsetof(Line95, cursor) == 0x208);
static int errors;
void __cdecl invalid(const wchar_t*,const wchar_t*,const wchar_t*,unsigned,uintptr_t) { ++errors; }
void shiftBuffer(Line95* line8) {
''', shift, r'''
}
Line95::Line95() = default;
int main() {
    Line95 data{};
    data.number = 11;
    for (unsigned i = 0; i != sizeof(data.input); ++i) {
        char orig[512];
        for (unsigned j = 0; j != 511; ++j) orig[j] = char('a' + j % 26);
        orig[511] = 0;
        memcpy(data.input, orig, sizeof(orig));
        data.cursor = i;
        data.size = 511;
        shiftBuffer(&data);
        assert(data.size == 511-i && !strcmp(data.input, orig+i));
        assert(data.cursor == i && data.number == 11);
    }
    char ext[4];
    const char* dot = ".wav";
''', ext, r'''
    assert(!strcmp(ext, "wav"));
    auto prior = _set_invalid_parameter_handler(invalid);
    char small[5] = {0,0,0,0,'!'};
    assert(::strcpy_s(small, 4, "abcd") == ERANGE && !small[0] && small[4] == '!');
    assert(::strcpy_s(small, 4, nullptr) == EINVAL && !small[0]);
    assert(errors == 2);
    _set_invalid_parameter_handler(prior);
}
''')))


if __name__ == '__main__':
    run()
