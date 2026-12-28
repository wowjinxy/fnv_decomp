"""Win32: legacy atlas assignment and the parser's C-string constructor."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_string_owners import TILE, PARSER


def run():
    headers = r'''
#include <stddef.h>
#include <assert.h>
#include <string.h>
'''
    s = source(TILE)
    atlas = s[s.index('namespace std {'):s.index('typedef std::string AtlasPath;')]
    check('atlas_assign', headers + atlas + r'''
void std::_String_base::_Xlen() { throw 1; }
void std::_String_base::_Xran() { throw 2; }
int main() {
    std::string a;
    assert(a._Myres == 15 && !a._Mysize && !a._Myptr()[0]);
    assert(&a.assign("0123456789ABCDE",15) == &a);
    assert(a._Myptr() == a._Bx._Buf && !a._Myptr()[15]);
    a.assign(a._Myptr()+2, std::string::npos);
    assert(a._Mysize == 13 && !strcmp(a._Myptr(),"23456789ABCDE"));
    a.assign("0123456789ABCDEF",16);
    char *heap = a._Myptr();
    assert(a._Myres >= 16 && heap == a._Bx._Ptr && !heap[16]);
    a.assign(heap+3, 6);
    assert(a._Mysize == 6 && !strcmp(a._Myptr(),"345678"));
    a.assign("",0);
    assert(!a._Mysize && !a._Myptr()[0]);
}
''')
    s = source(PARSER)
    i = s.index('namespace wrac52 {')
    helpers = s[i:s.index('struct BxException', i)]
    storage = s[s.index('union BxQ_ad6bb0'):s.index('struct AlQ_ad6bb0')]
    p = s.index('class FUN_0044a4c0 : public BxStringVal')
    ctor = s[p:s.index('inline bool operator==(const FUN_0044a4c0& a, const FUN_0044a4c0& b)', p)]
    # Supply only the external CRT boundaries for this isolated constructor.
    check('parser_ctor', headers + 'const unsigned DAT_010173f0 = ~0u;\n' + helpers + r'''
BxBadAlloc::BxBadAlloc(const char*) { throw 1; }
BxBadAlloc::~BxBadAlloc() {}
void BxString::_Xlen() { throw 2; }
void BxString::_Xran() { throw 3; }
void FUN_00ec7c56() { throw 4; }
int FUN_00ec7c66(void* d,unsigned cap,const void* s,unsigned n) { return memcpy_s(d,cap,s,n); }
int FUN_00ec7c6b(void* d,unsigned cap,const void* s,unsigned n) { throw 5; }
}
using namespace wrac52;
''' + storage + 'using StringBase = BxString;\n' + ctor + r'''
int main() {
    const char* values[] = {"","123456789012345","1234567890123456","a much longer path with an extension.dds"};
    for (auto s : values) {
        FUN_0044a4c0 a(s);
        assert(a.size() == strlen(s) && !strcmp(a.data(),s));
        assert((a.data() == a.storage._Buf) == (strlen(s) < 16));
        FUN_0044a4c0 b(a);
        assert(!strcmp(b.data(),s) && a.data() != b.data());
    }
}
''')


if __name__ == '__main__':
    run()
