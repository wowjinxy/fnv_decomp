"""Exercise production inline strings and hkArrayUtil with a rounding allocator."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_inline_string import DISPATCH, REPLACE


def run():
    memory = (ROOT / 'tools/x64/fnv_native_havok_memory.cpp').read_text()
    reserve = memory[memory.index('struct ArrayHeader {'):memory.index('using ByteArray =')]
    reserve += method(memory, 'void hkArrayUtil::_reserve(')
    stream = method(source(DISPATCH), 'void hkOstream::InvokeFromRequest(')
    replace = method(source(REPLACE), 'int InlineStorageString::hkStringBuf_replace(')
    check('inline_string', r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include "fnv_win32_inline_string.h"
int hkString_strLen(const char* s) { return int(strlen(s)); }
struct hkMemoryAllocator {
    int last, allocs, frees;
    void* bufAlloc(int& n) {
        last=n; n+=8; ++allocs;
        auto p=static_cast<int*>(malloc(n+4));
        *p=n;
        return p+1;
    }
    void bufFree(void* p,int n) {
        auto stored=static_cast<int*>(p)-1;
        assert(*stored==n); ++frees; free(stored);
    }
    void* bufRealloc(void* p, int old, int& n) {
        assert(n>old);
        auto next=bufAlloc(n); memcpy(next,p,old); bufFree(p,old);
        return next;
    }
} heap;
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { static hkMemoryRouter r; return r; }
    hkMemoryAllocator& temp() { return heap; }
};
struct hkArrayUtil { static void _reserve(hkMemoryAllocator&,void*,int,int); };
struct ByteArray { enum { DONT_DEALLOCATE_FLAG=0x80000000u, CAPACITY_MASK=0x3fffffff }; };
struct Writer {
    const char* text;
    int size;
    void write(const char* p,int n) { text=p; size=n; }
};
struct hkOstream {
    Writer* m_writer;
    void InvokeFromRequest(const InlineStorageString&);
};
''' + reserve + '\n#include "fnv_win32_inline_string.inl"\n' + stream + '\n' + replace + r'''
int main() {
    {
        InlineStorageString a;
        assert(a.m_data==a.m_kStorage && a.m_iElementCount==1 && !*a.cString());
        InlineStorageString b("a","b","c","d","e","f"), c("abc",nullptr,"ignored");
        assert(!strcmp(b.cString(),"abcdef") && !strcmp(c.cString(),"abc"));
        b += "abcdef";
        assert(b.FindSubstring("def",4,5)==9 && b.FindSubstring("xx",0,0)==-1);
        Writer w{}; hkOstream stream{&w};
        stream.InvokeFromRequest(b);
        assert(w.size==12 && w.text==b.m_data);
        a.m_data=nullptr; stream.InvokeFromRequest(a);
        assert(w.size==6 && !strcmp(w.text,"(null)"));
        assert(!heap.allocs);
    }
    assert(!heap.frees);
    {
        char t[128]; memset(t,'z',127); t[127]=0;
        InlineStorageString z(t);
        assert(z.getLength()==127 && z.m_data==z.m_kStorage);
        z += "x";
        assert(heap.last==256 && z.getCapacity()==264 && z.m_data!=z.m_kStorage);
        assert(z.m_data[126]=='z' && z.m_data[127]=='x' && !z.m_data[128]);
        InlineStorageString copy(z);
        assert(heap.last==129 && copy.getCapacity()==137 && !strcmp(copy.cString(),z.cString()));
        assert(copy.m_data!=z.m_data);
        z.hkStringBuf_append(t,-1);
        z.hkStringBuf_append(t,20);
        assert(heap.last==528 && z.getLength()==275 && !z.m_data[275]);
        copy=z;
        assert(heap.last==276 && copy.getCapacity()==284 && !strcmp(copy.cString(),z.cString()));
        copy=copy;
        assert(copy.getLength()==275 && heap.frees==2);
        z=static_cast<const char*>(nullptr);
        assert(!z.getLength() && !z.m_data[0]);
        copy="xy xy";
        assert(copy.hkStringBuf_replace("xy","long",0)==1 && !strcmp(copy.cString(),"long xy"));
        assert(copy.hkStringBuf_replace("xy","long",1)==1 && !strcmp(copy.cString(),"long long"));
        // The PC short branch changes the text but does not set the result flag.
        assert(copy.hkStringBuf_replace("long","a",1)==0 && !strcmp(copy.cString(),"a a"));
    }
    assert(heap.allocs==4 && heap.frees==4);
}
''')


if __name__ == '__main__':
    run()
