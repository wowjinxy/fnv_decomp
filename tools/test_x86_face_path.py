"""PC FaceGen filename lifetime, constructor retry, and embedded cleanup order."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_face_path import MANAGER, STAGE


def run():
    stage, manager = source(STAGE), source(MANAGER)
    def region(s, start, end):
        i = s.index(start)
        return s[i:s.index(end, i)]
    assert manager.count('fanReadCtlFile("FACEGEN\\\\SI.CTL",') == 2
    check('face_path', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <cstdlib>
#include "fnv_win32_tree_vectors.inl"
#include "fnv_win32_face_control.inl"
using FnvFace::NarrowString;
namespace fnv_0065f640 { void ThrowVectorTooLong() { throw std::length_error("vector too long"); } }
namespace fnv_00650ea0 {
''', region(manager, 'struct NarrowString : FnvFace::NarrowString', '}  // namespace fnv_00650ea0'), r'''
int reads;
bool read(const NarrowString& s) {
    assert(s.size==14 && s.res==15 && !strcmp(s.data(),"FACEGEN\\SI.CTL"));
    return ++reads==2;
}
}
''', region(stage, 'struct FUN_0065ed30_class {', 'struct FUN_0065ecd0_class\n'),
        method(stage, 'void __thiscall FUN_0065ed30_class::NarrowString_Thunk()'),
        method(stage, 'void FUN_0065ed50_Class::Dtor_Thunk()'),
        region(stage, 'namespace fnv_0065ed70 {', 'void FUN_0065f060();'),
        region(stage, 'namespace fnv_0065ec40 {', '}  // namespace fnv_0065ec70') + '}', r'''
static void* buffer;
static void* owner;
static void* expectedField;
static int sequence;
static void field(void* p) {
    assert(p==expectedField && sequence==0 && buffer);
    ++sequence;
}
fnv_0065ed70::S_0065c6a0::~S_0065c6a0() { field(this); }
void fnv_0065edd0::FUN_0065edd0_t::FUN_0044a040() { field(this); }
void* operator new(size_t n) {
    if (void* p=malloc(n)) return p;
    throw std::bad_alloc();
}
void operator delete(void* p) noexcept {
    if (p && p==buffer) {
        assert(sequence==(expectedField ? 1 : 0));
        buffer=nullptr;
        ++sequence;
    } else if (p && p==owner) {
        assert(!buffer && sequence>0);
        owner=nullptr;
        ++sequence;
    }
    free(p);
}
int main() {
    assert(!fnv_00650ea0::read("FACEGEN\\SI.CTL"));
    assert(fnv_00650ea0::read("FACEGEN\\SI.CTL"));
    for (auto path : {"", "123456789012345", "1234567890123456", "meshes\\characters\\head\\human.egt"}) {
        sequence=0;
        const bool heap=strlen(path)>=16;
        {
            NarrowString s(path);
            assert(s.size==strlen(path) && !strcmp(s.data(),path));
            assert(heap==(s.res>=16) && heap==(s.data()!=s.buffer));
            if (heap) buffer=s.data();
        }
        assert(!buffer && sequence==heap);
    }
    for (int variant=0;variant<4;++variant) for (unsigned flags=0;flags<4;++flags) {
        unsigned pos[]={4,16,0,0};
        unsigned offset=pos[variant];
        auto bytes=static_cast<unsigned char*>(::operator new(64));
        memset(bytes,0x5C,64);
        owner=bytes;
        sequence=0;
        expectedField=variant<2 ? nullptr : bytes+(variant==2 ? 28 : 32);
        auto s=new(bytes+offset) NarrowString("meshes\\characters\\_male\\headhuman.tri");
        buffer=s->data();
        void* result;
        switch(variant) {
            case 0: result=reinterpret_cast<fnv_0065ec10::FUN_0065ec10_class*>(bytes)->FUN_0065ec10(flags); break;
            case 1: result=reinterpret_cast<fnv_0065ec40::FUN_0065ec40_Class*>(bytes)->FUN_0065ec40(flags); break;
            case 2: result=reinterpret_cast<fnv_0065ec70::FUN_0065ec70_class*>(bytes)->FUN_0065ec70(flags); break;
            default: result=reinterpret_cast<FUN_0065eca0_class*>(bytes)->FUN_0065eca0(flags); break;
        }
        assert(result==bytes && !buffer && !owner==bool(flags&1));
        assert(sequence==1+(variant>=2)+(flags&1));
        if (owner) {
            for (unsigned i=0;i<64;++i) if (i<offset || i>=offset+28) assert(bytes[i]==0x5C);
            ::operator delete(bytes);
        }
    }
}
''']))


if __name__ == '__main__':
    run()
