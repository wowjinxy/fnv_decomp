"""Exercise generated reader forwarding with a recording controlling unknown."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_reader_com import FILTER, SETUP


def run():
    body, second = source(FILTER), source(SETUP)
    start = '#include "fnv_win32_reader_com.h"'
    methods = body[body.index(start):body.index('namespace fnv_0082f1b0 {')]
    methods += second[second.index(start):]
    types = body[body.index('struct AudGuid\n'):body.index('extern "C"', body.index('struct AudGuid\n'))]
    types += body[body.index('struct IAudUnk\n'):body.index('struct IAudGraph :')]
    check('reader_com', '#include <cassert>\n' + types + methods + r'''
using namespace FnvReader;
static IAudUnk* expected;
static AudGuid valid{1,2,3,4};
static unsigned long refs = 0x80000001;
static int queries = 0;
long __stdcall IAudUnk::QueryInterface(const AudGuid& id, void** out) {
    assert(this == expected);
    ++queries;
    if (!out) return long(0x80004003);
    *out = &id == &valid ? this : nullptr;
    return *out ? 0 : long(0x80004002);
}
unsigned long __stdcall IAudUnk::AddRef() { assert(this == expected); return ++refs; }
unsigned long __stdcall IAudUnk::Release() { assert(this == expected); return --refs; }
int main() {
    IAudUnk obj;
    expected = &obj;
    Prefix reader{};
    reader.controlling = &obj;
    reader.refs = 99;
    AudGuid other{};
    for (int i=0; i<64; ++i) {
        void* result = nullptr;
        assert(filterOf(&reader.setup) == &reader.filter);
        assert(query(&reader.filter, valid, &result) == 0 && result == &obj);
        assert(querySetup(&reader.setup, other, &result) == long(0x80004002) && !result);
        assert(querySetup(&reader.setup, valid, &result) == 0 && result == &obj);
        assert(query(&reader.filter, other, nullptr) == long(0x80004003));
        assert(addRef(&reader.filter) == 0x80000002);
        assert(addRefSetup(&reader.setup) == 0x80000003);
        assert(release(&reader.filter) == 0x80000002);
        assert(releaseSetup(&reader.setup) == 0x80000001);
    }
    assert(queries == 256 && reader.refs == 99);
}
''')


if __name__ == '__main__':
    run()
