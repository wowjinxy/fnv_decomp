"""Win32 tests for index/pose, binary stream and pixel-format owners."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_variant_helpers import (POSE, POSE_HELPERS, STREAM, STREAM_HELPERS, PIXEL,
                                 TRANSFORM, QUAT_MUL, definition)


def run():
    # Two variants already have other owners. Check generated output,
    # since duplicate dictionary keys silently discard an earlier rule.
    for prefix, suffix, methods in (
        (POSE, '_gs_nogs_rtm_variant', POSE_HELPERS),
        (POSE, '_rtm_variant', POSE_HELPERS + QUAT_MUL),
        (STREAM, '_gs_nogs_variant', STREAM_HELPERS),
        (STREAM, '_gs_nogs_variant_rtm_variant', STREAM_HELPERS + ('void hkVector4::broadcast(',)),
        (STREAM, '_rtm_variant', STREAM_HELPERS),
        (PIXEL, '_ehsc_noehsc_variant', TRANSFORM),
        (PIXEL, '_noehsc_variant', TRANSFORM),
        (PIXEL, '_rtm_variant', TRANSFORM + ('char PixelComponentReader093::GetEntryData(',)),
    ):
        variant = source(prefix + suffix + '.cpp')
        for name in methods:
            assert name not in variant, (prefix, suffix, name)
    pose, stream, pixel = (source(name + '.cpp') for name in (POSE, STREAM, PIXEL))
    code = r'''
#include <cassert>
#include <cstdlib>
#include <cstddef>
#include <xmmintrin.h>
using LocalM128 = __m128;
void* indexVtable[1];
int live;
void* _NiMalloc_00aa1070(unsigned bytes) { ++live; return malloc(bytes); }
void _NiFree_00aa10f0(void* p) { if (p) --live; free(p); }
struct PoseVector {
    LocalM128 value;
'''
    a = pose.index('    __forceinline void cross(')
    code += pose[a:pose.index('    __forceinline void addProduct(', a)] + '};\n'
    code += pose[pose.index('struct PoseQuaternion\n'):pose.index(POSE_HELPERS[1])]
    code += definition(pose, POSE_HELPERS[1]) + '\n'
    code += definition(pose, 'struct IndexArray\n{') + ';\n' + definition(pose, POSE_HELPERS[0])
    code += r'''
struct NiBinaryStream {
    unsigned words[8], n;
    void BinaryWrite(const void* data, unsigned size, unsigned* width, unsigned count) {
        assert(size==4 && *width==4 && count==1 && n<8);
        words[n++]=*static_cast<const unsigned*>(data);
    }
};
struct NiStream {
    char pad[0x1e4];
    char m_bSaveLittleEndian;
    char pad2[0x250-0x1e5];
    NiBinaryStream* m_pkOstr;
};
'''
    code += definition(stream, 'template <class T>\ninline void CF4BC0BinaryStreamSave(') + '\n'
    code += definition(stream, 'template <class T> inline void CF4BC0SaveBinary(') + '\n'
    for item in ('struct ArrayData\n{', 'class FUN_00ce5360_This\n{'):
        code += definition(stream, item) + ';\n'
    for item in STREAM_HELPERS:
        code += definition(stream, item) + '\n'
    code += pixel[pixel.index('struct FUN_00e9e840_Class\n'):pixel.index(TRANSFORM[0])]
    code += definition(pixel, TRANSFORM[0]) + '\n'
    for item in ('struct ShaderComponent093 {', 'struct ShaderRequest093 {', 'struct PixelComponentReader093 {'):
        code += definition(pixel, item) + ';\n'
    code += definition(pixel, '__declspec(noinline) char PixelComponentReader093::GetEntryData(')
    code += r'''
struct Receiver : FUN_00e9e840_Class {
    bool m_virtual09(int v) override { return v==42; }
};
int main() {
    static_assert(sizeof(IndexArray)==16 && offsetof(IndexArray,data)==4);
    {
        IndexArray a;
        a.SetAt(0,22);
        a.SetAt(3,7);
        assert(a.size==4 && a.capacity==4 && a.used==2 && a.data[1]==0 && a.data[2]==0);
        auto p=a.data;
        a.Resize(4);
        assert(a.data==p);
        a.Resize(10);
        assert(a.data[0]==22 && a.data[3]==7 && a.used==2 && live==1);
        for(int i=4;i<10;++i) assert(a.data[i]==0);
        a.Resize(2);
        assert(a.used==1 && a.size==2 && a.data[0]==22);
        a.Resize(0);
        assert(!a.data && !a.capacity && !a.used && !a.size && !live);
        a.Append(3);
    }
    assert(!live);
    for (int alias=0;alias<3;++alias) {
        PoseQuaternion a{{_mm_setr_ps(1,0,0,2)}}, b{{_mm_setr_ps(0,3,0,4)}}, dest;
        auto& q=alias==1?a:alias==2?b:dest;
        q.setMul(a,b);
        float f[4];
        _mm_storeu_ps(f,q.vector.value);
        assert(f[0]==4 && f[1]==6 && f[2]==3 && f[3]==8);
    }
    FUN_00ce5360_This obj;
    assert(obj.ComputeValue_00ce5360(55)==reinterpret_cast<unsigned>(&obj));
    unsigned data[]={0x11223344,0x55667788};
    for(int endian=0;endian<3;++endian) {
        NiBinaryStream out{};
        NiStream stream{};
        stream.m_pkOstr=&out;
        stream.m_bSaveLittleEndian=char(endian);
        assert(SaveUIntArray(stream,{data,2})==8);
        assert(out.n==3 && out.words[0]==2);
        assert(out.words[1]==(endian==1?data[0]:0x44332211));
        assert(out.words[2]==(endian==1?data[1]:0x88776655));
        assert(SaveUIntArray(stream,{nullptr,0})==0 && out.words[3]==0);
        assert(SaveUIntArray(stream,{nullptr,-1})==0xfffffffc && out.words[4]==0xffffffff);
        assert(out.n==5);
    }
    Receiver r;
    assert(!r.ProcessAndTransformResult_00e9e840(42));
    assert(r.ProcessAndTransformResult_00e9e840(41));
    ShaderRequest093 req{};
    auto reader=reinterpret_cast<PixelComponentReader093*>(&req);
    static_assert(offsetof(ShaderRequest093,components)==0x14 && sizeof(ShaderComponent093)==12);
    for(int i=0;i<4;++i) {
        req.components[i]={17+i,50+i,char(7+i),char(100+i)};
        int type,format;
        char width,flag;
        assert(reader->GetEntryData(i,&type,&format,&width,&flag)==(i!=2));
        assert(type==17+i && format==50+i && width==7+i && flag==100+i);
    }
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-owner-') as tmp:
        cpp = Path(tmp) / 'owners.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: index, pose, stream and pixel helpers passed')


if __name__ == '__main__':
    run()
