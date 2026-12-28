"""Win32 owners of the legacy 28-byte string assign and C-string constructor."""
from x86_doors import block, edit

TILE = 'src/bsmenu/tileimage_decl_variant.cpp'
LOADER = 'src/fallout_shared/modelloader.h'
PARSER = 'src/fallout_shared/tesobject_ob1_variant.cpp'
STAGE = 'src/staging/blk_00440000_od.cpp'
TREE = 'src/speedtree/treeengine_ob1_variant.cpp'


def string_owners(text, path):
    if path == LOADER:
        # The specialization is the last item. Keep both actual loader
        # methods; the header's opaque 24-byte prefix cannot own a string.
        start = text.index('template <>\n// @fnv 0x0044a7f0')
        tail = text[start:]
        if tail.count('// @fnv') != 1 or not tail.rstrip().endswith('return *this;\n}'):
            raise ValueError('Review model loader header tail')
        return text[:start] + '// 0044A7F0 is instantiated with the complete string in the atlas unit.\n'
    if path == TILE:
        text = edit(text, '    _Myt& assign(const _Elem* _Ptr, size_type _Count)',
                    '    // @fnv 0x0044a7f0\n    _Myt& assign(const _Elem* _Ptr, size_type _Count)')
        return edit(text, 'typedef basic_string<char> string;', '''// 0044A5BE uses the four-byte sentinel at 010173F0.
template<> const unsigned int basic_string<char>::npos = ~0u;
typedef basic_string<char> string;
static_assert(sizeof(string)==28 && offsetof(string, _Bx)==4);
static_assert(offsetof(string, _Mysize)==20 && offsetof(string, _Myres)==24);''')
    if path == STAGE:
        # 0044A4C0 -> 0044A730(false,0), 0044A640(text). The parser
        # already emits this constructor and the matching destruction path.
        return block(text, 'struct Allocator125\n', 'class GlobalObject_00528cb0\n', '')
    if path == PARSER:
        text = edit(text, '    explicit FUN_0044a4c0(const char* s) : BxStringVal()',
                    '    // @fnv 0x0044a4c0\n    explicit FUN_0044a4c0(const char* s) : BxStringVal()')
        begin = 'inline bool operator==(const FUN_0044a4c0& a, const FUN_0044a4c0& b)'
        return edit(text, begin, '''static_assert(sizeof(FUN_0044a4c0)==28 && offsetof(FUN_0044a4c0, storage)==4);
static_assert(offsetof(FUN_0044a4c0, length)==20 && offsetof(FUN_0044a4c0, capacity)==24);
''' + begin)
    if path == TREE:
        tail = '    void fopen_0044a730(bool b, unsigned n);\n};\nstruct FUN_00b096a0'
        return edit(text, tail, '''    void fopen_0044a730(bool b, unsigned n);
};
static_assert(sizeof(FUN_0044a4c0)==28 && offsetof(FUN_0044a4c0, acBuf)==4);
static_assert(offsetof(FUN_0044a4c0, iSize)==20 && offsetof(FUN_0044a4c0, iRes)==24);
struct FUN_00b096a0''', 2)
    return text
