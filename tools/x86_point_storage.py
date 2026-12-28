"""Win32 six-byte point storage: 65F380, 65F580, 65F6C0 and 65F9E0."""
from hashlib import sha256

from x86_curve_owners import definition
from x86_doors import edit


OWNER = 'src/staging/blk_00640000_od.cpp'
CONTEXT = 'src/staging/blk_00640000_od_ctx_variant.cpp'
POINTS = 'src/staging/blk_00aa0000_od_ob1_variant.cpp'
# /EHsc assumes that C-linkage helpers never throw. Both direct users
# need C++ linkage so the overflow exception can reach their handlers.
ALLOC = 'void* __cdecl Object_AllocateElementStorage_0065f9e0(unsigned int count, int unused)'


def pinned(text, body, digest, replacement):
    if sha256(body.encode()).hexdigest() != digest:
        raise ValueError('Changed point storage helper: ' + body[:55])
    return edit(text, body, replacement)


def point_storage(text, path):
    if path == POINTS:
        body = definition(text, 'extern "C" inline ShortPoint* __cdecl Object_AllocateElementStorage_0065f9e0(')
        text = pinned(text, body, '7586eba08f9a58113e8edd53d1700485c1c90af00e6dfba422706bd0fb2e7e6c',
                      'static_assert(sizeof(ShortPoint) == 6);\n' + ALLOC + ';')
        return edit(text, 'ShortPoint* _Newvec = Object_AllocateElementStorage_0065f9e0(_Capacity, 0);',
                    'ShortPoint* _Newvec = static_cast<ShortPoint*>(Object_AllocateElementStorage_0065f9e0(_Capacity, 0));')
    if path not in (OWNER, CONTEXT):
        return text

    # Both older void wrappers forward the value in EAX. Use the vector's
    # actual member declarations; keep the matching manifest unchanged.
    start = text.index('struct FUN_0065f7c0_Class\n')
    end = text.index('extern "C" void* __cdecl AllocateChecked', start)
    text = pinned(text, text[start:end], {
        OWNER: 'bfe1ab6557ad4f16dc7e754a0daff311f9657feaf90ff39d815f9d8fb12ba81a',
        CONTEXT: '6e7ec0480e748778f0390ebadeb90b63345d19bb74eddf65c918df4c7e14195f',
    }[path], ALLOC + ';\n')
    text = edit(text, 'struct Alloc_f380\n{', 'struct Alloc_f380 : S_0065f7c0\n{')
    text = edit(text, '    unsigned int ForwardCall_0065f580() const;',
                '    unsigned int ForwardCall_0065f580();')
    text = edit(text, 'extern "C" void __cdecl FormHeap_Allocate(int scaled);',
                'void* __cdecl FormHeap_Allocate(unsigned int size);')
    if path == CONTEXT:
        return text

    # 658C10, 65E310, 65E5E0, 65E670 and 65E3A0 call 401000 too.
    text = edit(text, 'extern "C" void* __cdecl FormHeap_Allocate(unsigned int size);', '', 2)
    text = edit(text, 'int __cdecl FormHeap_Allocate(unsigned int size);', '')
    text = edit(text, 'FormHeap_Allocate(aiValue * 60);', 'FormHeap_Allocate(unsigned(aiValue) * 60u);')
    text = edit(text, 'FormHeap_Allocate(aiCount << 3);', 'FormHeap_Allocate(unsigned(aiCount) << 3);')

    # Retail throw records 1140EF8 and 1140CB0 are std::bad_alloc and
    # std::length_error, not local lookalikes. Supply the native CRT types.
    start = text.index('namespace std {\nstruct exception\n')
    end = text.index('// @fnv 0x0064e430', start)
    text = pinned(text, text[start:end], '40d2ee225e958b25db4fbb7530828d447bb96615174e2fa274f3750612a7c53a', '')
    for ns, digest, replacement in (
        ('fnv_0065f640', 'a050dfa50968ce9c17637ed25c344a592bc7bd69030eb04b5c2724a610020d94',
         '''namespace fnv_0065f640 {
// @fnv 0x0065f640
void __cdecl ThrowVectorTooLong()
{
    throw std::length_error("vector<T> too long");
}
}  // namespace fnv_0065f640'''),
        ('fnv_0065f9e0', '7fd0b61ce9dfaa9bd89c4e6c67d3d92d717f067b5a98b28cc72ecc2236f7f19c',
         '// @fnv 0x0065f9e0\n' + ALLOC + '''
{
    if (count > 0xffffffffu / 6u)
        throw std::bad_alloc();
    return FormHeap_Allocate(count * 6u);
}'''),
    ):
        first = text.index('namespace ' + ns + ' {')
        marker = '}  // namespace ' + ns
        last = text.index(marker, first) + len(marker)
        text = pinned(text, text[first:last], digest, replacement)
    sig = 'bool VecF380::ProcessAndReturnValue_0065f380('
    body = definition(text, sig)
    text = edit(text, body, '''static_assert(sizeof(Elem6_f380) == 6 && alignof(Elem6_f380) == 2);
static_assert(offsetof(VecF380, _Alval) == 8 && offsetof(VecF380, _Myfirst) == 12);
static_assert(offsetof(VecF380, _Mylast) == 16 && offsetof(VecF380, _Myend) == 20);

// @fnv 0x0065f580
unsigned int VecF380::ForwardCall_0065f580()
{
    return _Alval.ComputeValue_0065f7c0();
}

// @fnv 0x0065f6c0
Elem6_f380* Alloc_f380::ForwardCall_0065f6c0(unsigned int n)
{
    return static_cast<Elem6_f380*>(Object_AllocateElementStorage_0065f9e0(n, 0));
}

// @fnv 0x0065f380
''' + edit(body, '        ThrowVectorTooLong();', '        fnv_0065f640::ThrowVectorTooLong();'))
    return '#include <cstddef>\n#include <new>\n#include <stdexcept>\n' + text
