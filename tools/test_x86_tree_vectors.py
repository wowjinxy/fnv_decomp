"""Exercise the production Win32 tree vectors with allocation tracking."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_tree_vectors import OWNER, STAGING


MAIN = r'''
static void* live[256];
static int used, calls, failAt=-1;
static void* freed[512];
static int released;
static bool tracking;
void* operator new(size_t size) {
    if (tracking && ++calls == failAt) throw std::bad_alloc();
    void* p = malloc(size);
    if (!p) throw std::bad_alloc();
    if (tracking) {
        memset(p, 0xcd, size);
        assert(used < 256);
        live[used++] = p;
    }
    return p;
}
void operator delete(void* p) noexcept {
    if (tracking && p) {
        int i=0;
        while (i<used && live[i]!=p) ++i;
        assert(i<used && released<512);
        live[i]=live[--used];
        freed[released++]=p;
    }
    free(p);
}
void operator delete(void* p, size_t) noexcept { ::operator delete(p); }

int main() {
    tracking=true;
    {
        FUN_00b37590 s;
        assert(s.m_00==0 && s.m_04==1 && s.m_08==0);
        assert(used==5 && *s.m_3c.proxy==&s.m_3c);
        for(auto v : {&s.m_0c,&s.m_24,&s.m_54,&s.m_6c}) {
            assert(*v->proxy==v && !v->first && !v->last && !v->limit);
        }
        // Points must never be interpreted as vectors with embedded pointers.
        s.m_24.first=new vec_ctor::SplinePoint{{1,2,3,4,5,6}};
        s.m_24.last=s.m_24.limit=s.m_24.first+1;
        s.m_3c.PushBack(5);
        assert(used==7);
    }
    assert(!used);
    {
        FUN_00449fd0 v;
        v.PushBack(3.25f);
        v.PushBack(v[0]);
        assert(v[1]==3.25f && v.limit-v.first==2);
        int capacities[]={3,4,6,6,9};
        for(int i=0;i<5;++i) {
            v.PushBack(float(i));
            assert(v.limit-v.first==capacities[i]);
        }
        FUN_00b31270 rows;
        rows.AppendElementWithGrowth_00b1e640(v);
        auto proxy=rows.first->proxy;
        auto storage=rows.first->first;
        assert(storage!=v.first && rows.first->limit-storage==7);
        v[0]=99;
        for(int i=0;i<5;++i) rows.AppendElementWithGrowth_00b1e640(v);
        assert(rows.last-rows.first==6 && rows.first->first==storage);
        assert(rows.first->proxy==proxy && *proxy==rows.first);
        assert(rows.ProcessAndReturnValue_00b319a0(0)[0]==3.25f);
        assert(rows.ProcessAndReturnValue_00b319a0(5)[0]==99);
    }
    assert(!used);

    {
        FUN_00449fd0 row;
        row.PushBack(1);
        FUN_00b31270* v=new FUN_00b31270;
        v->AppendElementWithGrowth_00b1e640(row);
        v->AppendElementWithGrowth_00b1e640(row);
        void* order[]={v->first[0].first,v->first[0].proxy,v->first[1].first,
                       v->first[1].proxy,v->first,v->proxy,v};
        released=0;
        delete v;
        assert(released==7 && !memcmp(freed,order,sizeof(order)));
    }
    assert(!used);
    // Force failures during proxy construction, row relocation and copying.
    for (int i=1;i<=6;++i) {
        {
            FUN_00449fd0 row;
            row.PushBack(2);
            FUN_00b31270 v;
            v.AppendElementWithGrowth_00b1e640(row);
            failAt=calls+i;
            bool failed=false;
            try { v.AppendElementWithGrowth_00b1e640(row); }
            catch (const std::bad_alloc&) { failed=true; }
            assert(failed);
            failAt=-1;
        }
        assert(!used);
    }
    tracking=false;
}
'''


def run():
    cl, env = find_msvc('x86')
    text = source(STAGING[0])
    start = text.index('struct FUN_00b37590\n')
    end = text.index('struct FUN_00b3c660_cls', start)
    code = ('#include "fnv_win32_tree_vectors.h"\n#include <cassert>\n#include <cstdlib>\n'
            '#include <cstring>\n#include <new>\n#include <initializer_list>\n' + text[start:end] + MAIN)
    with TemporaryDirectory(prefix='fnv-tree-') as tmp:
        work = Path(tmp)
        (work / 'tree.cpp').write_text(source(OWNER), encoding='ascii')
        (work / 'check.cpp').write_text(code, encoding='latin1')
        for opt in ('Od', 'O2'):
            exe = work / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), 'tree.cpp', 'check.cpp',
                            '/Fe' + str(exe)], cwd=work, env=env, check=True)
            try:
                subprocess.run([exe], cwd=work, check=True, timeout=15)
            finally:
                release_image(exe)
            print(opt, 'Win32 spline layout, vector growth, copy, release order and unwind passed')


if __name__ == '__main__':
    run()
