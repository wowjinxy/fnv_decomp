"""Focused Win32 checks for the PC shape, text and ray helper owners."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_havok_helpers import CAST, LIST, RAY, SCAN, SHAPE, SOCKET, STRING
from x86_havok_helpers import COLLAPSE, CURVE_VARIANT, PULLEY, VECTOR_CTOR


def run():
    collapse = source(COLLAPSE)
    for other in (CURVE_VARIANT, PULLEY):
        assert 'hkVector4::hkVector4(float' not in source(other)
    constructor = next(line for line in collapse.splitlines() if line.startswith(VECTOR_CTOR))
    check('vector_lanes', r'''
#include <cassert>
#include <cstring>
#include "hkVector4.h"
''' + constructor + r'''
int main() {
    static_assert(sizeof(hkVector4)==16 && alignof(hkVector4)==16);
    const float extents[]={9.25f, 6.5f, 2.0f};
    for (int i=0; i<3; ++i)
        for (int j=0; j<3; ++j) {
            if (j==i) continue;
            hkVector4 v(extents[i],extents[j],extents[3-i-j],0.f);
            const float expected[]={extents[i],extents[j],extents[3-i-j],0.f};
            assert(!std::memcmp(&v, expected, sizeof(v)));
        }
    const float values[]={-0.f,-2.f,3.f,4.f};
    hkVector4 v(values[0],values[1],values[2],values[3]);
    assert(!std::memcmp(&v, values, sizeof(v)));
}
''')
    shape, provider = source(SHAPE), source(CAST)
    assert 'void* __cdecl GetValidatedPointer(void*);' in shape
    assert 'GetValidatedPointer(shape)' in shape
    assert 'inline hkStringBuf& hkStringBuf::operator=' not in source(SOCKET)
    string = source(STRING)
    assert '*self = str.cString();' in string
    rays = source(RAY)
    for path in (SCAN, LIST):
        caller = source(path)
        assert caller.count('Object_ProcessAndReturnValue_00e29920(') == 1
        assert '#include "fnv_win32_ray_similarity.h"' in caller
    # Supply the intrinsic type and the single FanVec storage lane used by the math.
    code = r'''
#include <cassert>
#include <limits>
#include <xmmintrin.h>
#include "fnv_win32_ray_similarity.h"
namespace FanSpace { struct FanVec { __m128 q; }; }
namespace RaySimilarityMath {
using LocalM128 = __m128;
''' + rays[rays.index('struct RayScalar\n'):]
    code += method(provider, 'void* __cdecl GetValidatedPointer(void* apObject)') + r'''
#include "hkStringBuf.h"
struct hkMemoryAllocator {};
static hkMemoryAllocator tmp;
static char storage[256];
hkMemoryAllocator& hkContainerTempAllocator::get(void*) { return tmp; }
void hkArrayUtil::_reserve(hkMemoryAllocator& a, void* p, int n, int stride) {
    assert(&a==&tmp && n==256 && stride==1);
    auto* s=static_cast<hkArrayBase<char>*>(p);
    s->m_data=storage;
    s->m_iCapacityState=256;
}
int hkString_strLen(const char* s) { return int(std::strlen(s)); }
void* hkString_memCpy(void* a,const void* b,unsigned n) { return std::memcpy(a,b,n); }
template<> hkArray<char,hkContainerTempAllocator>::~hkArray() {}
hkStringBuf::hkStringBuf() throw() : m_string(reinterpret_cast<char*>(m_storage),0,128) {}
hkStringBuf::~hkStringBuf() throw() {}
''' + string[string.index('template <typename T> __forceinline void hkArrayBase<T>::GrowArrayCapacity'):
             string.index('template <typename T> __forceinline void hkArrayUtil::constructWithCopy')] + '\n'
    code += method(string, 'hkStringBuf& hkStringBuf::operator=(const char* s)') + r'''
struct Shape { int pad[3]; unsigned type; int gap[9]; Shape* child; };
int main() {
    assert(!GetValidatedPointer(nullptr));
    Shape shape{}, wrap{};
    wrap.type=10;
    wrap.child=&shape;
    for (unsigned t=0;t<=40;++t) {
        if (t==10) continue;
        shape.type=t;
        Shape* expected=(t==23 || t==30 || t==31)?&shape:nullptr;
        assert(GetValidatedPointer(&shape)==expected && GetValidatedPointer(&wrap)==expected);
    }
    Shape nested=wrap;
    nested.child=&wrap;
    assert(!GetValidatedPointer(&nested));

    hkStringBuf buf;
    assert(&(buf="host")==&buf && buf.getLength()==4 && !std::strcmp(buf.cString(),"host"));
    buf=nullptr;
    assert(buf.getLength()==0 && buf.cString()[0]==0);
    char text[129];
    std::memset(text,'x',128);
    text[127]=0;
    buf=text;
    assert(buf.getCapacity()==128 && buf.getLength()==127 && !std::strcmp(buf.cString(),text));
    text[127]='y'; text[128]=0;
    buf=text;
    assert(buf.cString()==storage && buf.getLength()==128 && !std::strcmp(buf.cString(),text));

    FNV_Vec4 a{0,0,0,1000}, b{1,2,3,10}, n{1,0,0,100};
    FNV_Vec4 c{0,0,2,-1000}, d{3,2,3,-10}, m{0.5f,0,0,-100};
    auto similar=[&]() {
        bool x=Object_ProcessAndReturnValue_00e29920(a,b,n,c,d,m,0.5f,4);
        bool y=Object_ProcessAndReturnValue_00e29920(RayComponents(a),RayComponents(b),RayComponents(n),
                                                    RayComponents(c),RayComponents(d),RayComponents(m),0.5f,4);
        assert(x==y);
        return x;
    };
    assert(similar());
    m.x=0.49f;
    assert(!similar());
    m.x=1;
    d.y+=1;
    assert(!similar());
    d.y-=1;
    c.z+=1;
    assert(!similar());
    c.z=std::numeric_limits<float>::quiet_NaN();
    assert(similar());
}
'''
    check('havok_helpers', code)


if __name__ == '__main__':
    run()
