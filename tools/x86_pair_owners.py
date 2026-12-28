"""Separate the PC shader constant-map entry from two-word scratch records."""
import hashlib

from x86_curve_owners import definition
from x86_doors import edit

MAIN = 'src/gamebryo2.2/corelibs/nimain/'
SKIN = MAIN + 'niskinpartition_decl_variant.cpp'
SHADERS = MAIN + 'nishaderconstantmap.cpp'
STAGING = 'src/staging/blk_00a80000_o2.cpp'
DICT = 'src/havok/common/serialize/data/dict/hkdataobjectdict.cpp'


def pair_owners(text, path):
    if path == SKIN:
        # A839E5 and A839E9 reset two stack indices, not a fixed string.
        text = edit(text, '''// Selection fields are initialized explicitly at each restart.
inline Pair::Pair() throw()
{}''', '')
        return edit(text, '    Pair sel;', '    struct { int a, b; } sel;')
    if path == DICT:
        # DC9F20 explicitly supplies zeros for +8/+C. This is the only
        # default construction in this unit; other Pair uses are borrowed.
        text = edit(text, '''__forceinline Pair::Pair() throw()
{
    *reinterpret_cast<volatile int*>(&a) = 0;
    a = 0;
    b = 0;
}''', '')
        text = edit(text, '''struct InfoX
{
    InfoX() {}
    InfoX(const InfoX& o) : m_08(o.m_08) {}
    Pair m_08;''', '''struct InfoX
{
    InfoX() : m_08{} {}
    InfoX(const InfoX& o) : m_08(o.m_08) {}
    struct { int a, b; } m_08;''')
        return edit(text, '    __forceinline EntryX() throw()\n    {}\n};',
                    '''    __forceinline EntryX() throw()
    {}
};
static_assert(sizeof(EntryX) == 24 && offsetof(EntryX, m_info) == 8);
static_assert(offsetof(InfoX, m_10) == 8 && offsetof(InfoX, m_14) == 12);''')
    if path == STAGING:
        body = definition(text, 'Pair::Pair() throw()')
        if hashlib.sha256(' '.join(body.split()).encode()).hexdigest() != (
                '84a24a1e13f9b99fc34824bcf39831051d2e9794553456b61f5443d9e0cdf713'):
            raise ValueError('Recheck A9BDF0 owner before moving it')
        return edit(text, '''extern "C" void* __cdecl FUN_00a5b690(int);

// @fnv 0x00a9bdf0
''' + body, '')
    if path == SHADERS:
        # A9C2E7 and A9F56F push this constructor for 136 and 25 entries
        # respectively. Keep both original allocations and the fixed-string member.
        return edit(text, 'inline NiShaderConstantMap::ShaderConstantMapEntry::ShaderConstantMapEntry()',
                    '''static_assert(sizeof(NiShaderConstantMap::ShaderConstantMapEntry) == 8);
static_assert(offsetof(NiShaderConstantMap::ShaderConstantMapEntry, m_kConstantName) == 4);
// @fnv 0x00a9bdf0
NiShaderConstantMap::ShaderConstantMapEntry::ShaderConstantMapEntry()''')
    return text
