"""Verify Win32 matrix layout and lifetime with the real vector implementation."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from test_x86_tree_vectors import MAIN as TREE_TEST
from x86_face_control import MODEL, POINTS, OWNER
from x86_curve_owners import definition

MAIN = r'''
// AAAC10 invokes the fifth virtual slot. Supply only the stream boundary.
void AAStream::v0() { assert(false); }
void AAStream::v1() { assert(false); }
void AAStream::v2() { assert(false); }
void AAStream::v3() { assert(false); }
bool AAStream::Read(void*,unsigned,unsigned) { assert(false); return false; }
struct Reader : AAStream {
    unsigned step=0;
    bool Read(void* out,unsigned bytes,unsigned n) override {
        switch (step++) {
        case 0: assert(bytes==4 && n==1); *static_cast<unsigned*>(out)=1; break;
        case 1: assert(bytes==4 && n==3); static_cast<float*>(out)[2]=4.25f; break;
        case 2: assert(bytes==4 && n==1); *static_cast<unsigned*>(out)=16; break;
        case 3: assert(bytes==1 && n==16); memset(out,'X',16); break;
        default: assert(bytes==4 && n==1); *static_cast<unsigned*>(out)=0; break;
        }
        return true;
    }
};
int main() {
    alignas(FUN_00aade20) unsigned char storage[64];
    memset(storage, 0xcd, sizeof storage);
    tracking = true;
    auto* m = ::new (storage) FUN_00aade20;
    assert(used==1 && *m->values.proxy==m);
    assert(!m->values.first && !m->values.last && !m->values.limit);
    assert(!m->rows && !m->columns && !m->name.size && m->name.res==15);
    assert(!m->name.buffer[0]);
    for (unsigned i=4; i<64; ++i) {
        if ((i<12) || (i>=32 && i<36) || (i>36 && i<52) || i>=60)
            assert(storage[i]==0xcd);
    }
    auto proxy=m->values.proxy;
    m->resize(2,3);
    auto first=m->values.first;
    assert(m->rows==2 && m->columns==3 && m->values.limit==first+6);
    for (unsigned i=0; i<6; ++i) assert(first[i]==0);
    auto row=m->ForwardCall_0060b370(1);
    assert(row.data==first+3 && row.columns==3);
    row[0]=12;
    m->resize(1,7);
    assert(m->values.limit==m->values.first+9 && m->values.first[3]==12);
    assert(freed[0]==first && !m->values.first[6]);
    first=m->values.first;
    m->resize(0,0);
    assert(m->values.first==first && m->values.last==first);
    m->resize(2,4);
    assert(m->values.first==first && !first[3] && *proxy==m);

    failAt=calls+1;
    try { m->resize(2,5); assert(false); }
    catch(const std::bad_alloc&) {}
    assert(m->values.first==first && m->values.last==first+8);
    auto str=m->name.ptr=static_cast<char*>(::operator new(32));
    m->name.res=31;
    m->~FUN_00aade20();
    assert(used==0 && released==4 && freed[1]==str && freed[2]==first && freed[3]==proxy);
    for(unsigned i=60; i<64; ++i) assert(storage[i]==0xcd);
    { FUN_00aade20 empty; assert(used==1); }
    assert(!used && released==5);
    {
        FUN_00aade20 original;
        original.resize(3,4);
        original.resize(1,3);
        original.values.first[2]=2.5f;
        original.name.resize(15);
        assert(original.name.res==15 && !original.name.buffer[15]);
        original.name.buffer[1]='A';
        original.name.resize(16);
        assert(original.name.res==31 && !original.name.ptr[16]);
        FUN_00aade20 copy(original);
        assert(copy.values.first!=original.values.first && copy.values.first[2]==2.5f);
        assert(copy.values.limit==copy.values.first+3 && *copy.values.proxy==&copy);
        assert(copy.name.ptr!=original.name.ptr && copy.name.ptr[1]=='A');
        copy.name.ptr[1]='B';
        original.name.resize(3);
        assert(original.name.ptr[1]=='A' && original.name.res==31 && !original.name.ptr[3]);
        FUN_00aade20 small(original);
        assert(small.name.res==15 && small.name.buffer[1]=='A' && !small.name.buffer[3]);
        failAt=calls+1;
        small.name.resize(20);
        assert(small.name.res==20 && small.name.ptr[1]=='A' && !small.name.ptr[20]);
        int before=used;
        failAt=calls+2;
        try { FUN_00aade20 failed(original); assert(false); }
        catch(const std::bad_alloc&) {}
        assert(used==before);
    }
    assert(!used);
    AAOwner owner={};
    Reader reader;
    unsigned dims[2][2]={{3,4},{5,6}};
    auto& list=owner.elems[0][0];
    void* back=&list;
    list.proxy=&back;
    assert(owner.FanLinCtlGrpS_readFromFile(&reader,dims) && reader.step==7);
    assert(list.size()==1 && list.first->columns==3 && list.first->rows==1);
    assert(list.first->values.first[2]==4.25f && list.first->name.size==16);
    assert(list.first->name.ptr[15]=='X' && !list.first->name.ptr[16]);
    const int liveBefore=used;
    // New temporary, storage, proxy, floats, name, first fill, second fill.
    failAt=calls+7;
    try { list.ProcessState_00aadde0(4); assert(false); }
    catch(const std::bad_alloc&) {}
    assert(used==liveBefore && list.size()==1 && list.first->name.ptr[15]=='X');
    list.ProcessState_00aadde0(4);
    assert(list.size()==4 && list.at(0).values.first[2]==4.25f);
    assert(list.at(0).name.ptr[15]=='X' && !list.at(1).name.size);
    list.ProcessState_00aadde0(5);
    auto allocated=list.first;
    assert(list.limit==allocated+6);
    list.ProcessState_00aadde0(1);
    list.ProcessState_00aadde0(3);
    assert(list.first==allocated && list.first->values.first[2]==4.25f);
    list.ProcessState_00aadde0(0);
    assert(used==1 && list.first==list.last);
    ::operator delete(list.first);
    assert(!used);
    tracking=false;
    FUN_00aade20 big;
    try { big.resize(1,0x40000000); assert(false); }
    catch(const std::length_error&) {}
    assert(!big.values.first);
    try { big.name.resize(0xffffffff); assert(false); }
    catch(const std::length_error& e) { assert(!strcmp(e.what(),"string too long")); }
}
'''


def run():
    assert '#include "fnv_win32_face_control.inl"' in source(MODEL)
    caller = source(POINTS)
    assert 'VecQ_aadf50 elems[2][2];' in caller
    code = ('#include <cassert>\n#include <cstring>\n#include <cstdlib>\n'
            '#include "fnv_win32_tree_vectors.inl"\n#include "fnv_win32_face_control.inl"\n'
            + definition(source(OWNER), 'namespace fnv_0065f640 {') + '\n'
            + definition(caller, 'inline void DA()') + '\n'
            + caller[caller.index('struct AAStream\n'):caller.index('struct EmptyBF\n')]
            + TREE_TEST.split('int main()', 1)[0] + MAIN)
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-matrix-') as tmp:
        work = Path(tmp)
        (work / 'check.cpp').write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            exe = work / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), 'check.cpp',
                            '/Fe' + str(exe)], cwd=work, env=env, check=True)
            try:
                subprocess.run([exe], cwd=work, check=True, timeout=15)
            finally:
                release_image(exe)
            print(opt, 'Win32 face matrix layout, row offsets, growth and lifetime passed')


if __name__ == '__main__':
    run()
