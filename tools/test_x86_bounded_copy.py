"""Exercise Win32's actual narrow CRT and script cursor at 005AF160."""
from test_x86_actor_stop import source
from test_x86_pair_map import check


def run():
    script = source('src/fallout_shared/tesscriptcompiler.cpp')
    line = script[script.index('struct Line95\n'):script.index('struct Queue95\n')]
    begin = script.index('::strcpy_s(line8->input,')
    shift = script[begin:script.index('apCompileData->m_uiLastLineNumber = line8->number;', begin)]
    radio = source('src/fallout/audio/falloutradio.cpp')
    save = source('src/fallout_shared/tessaveloadgame.cpp')
    menu = source('src/fallout/interface/menus/startmenu.cpp')

    def statement(body, prefix):
        return next(line.strip() for line in body.splitlines() if line.strip().startswith(prefix))

    ext = statement(radio, '::strcpy_s(ext, 4,')
    mono = statement(radio, 'static const char radioUpdateMonoSuffix')
    suffix = statement(radio, '::strcat_s(buf, 0x104, radioUpdateMonoSuffix')
    extension = statement(radio, '::strcat_s(buf, 0x104, ext')
    space = statement(save, '::strcat_s(text, 50,')
    append = statement(save, '::strcat_s(apString, 500,')
    masks = [line.strip() for line in menu.splitlines()
             if line.strip().startswith(('::strcat_s(s, 260, "', '::strcat_s(szPath, 260, "'))]
    assert len(masks) == 4
    check('bounded_copy', '\n'.join((script.splitlines()[0], radio.splitlines()[0], r'''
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
    char buf[260] = "track";
''', mono, suffix, extension, r'''
    assert(!strcmp(buf, "track_mono.wav"));
    char s[260] = "saves/", szPath[260] = "saves/";
''', *masks, r'''
    assert(!strcmp(s, "saves/*.fos") && !strcmp(s, szPath));
    char text[50] = {};
    memset(text, 'x', 48);
    char apString[501] = {};
    memset(apString, 'y', 450);
    apString[500] = '!';
''', space, append, r'''
    assert(text[48] == ' ' && !text[49]);
    assert(apString[449] == 'y' && apString[450] == 'x' && apString[498] == ' ');
    assert(!apString[499] && apString[500] == '!');
    auto prior = _set_invalid_parameter_handler(invalid);
    char small[5] = {0,0,0,0,'!'};
    assert(::strcpy_s(small, 4, "abcd") == ERANGE && !small[0] && small[4] == '!');
    assert(::strcpy_s(small, 4, nullptr) == EINVAL && !small[0]);
    assert(::strcat_s(apString, 500, "x") == ERANGE && !*apString && apString[500] == '!');
    memset(small, 'z', 4);
    assert(::strcat_s(small, 4, "a") == EINVAL && !small[0] && small[4] == '!');
    assert(errors == 4);
    _set_invalid_parameter_handler(prior);
}
''')))


if __name__ == '__main__':
    run()
