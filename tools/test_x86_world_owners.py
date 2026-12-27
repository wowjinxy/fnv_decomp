"""Test Win32 collision flags and the spring controller list lifetime."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_variant_helpers import WORLD, LAYER, SUB_DTOR, definition


def run():
    src = source(WORLD + '.cpp')
    aux = source(WORLD + '_gs_nogs_rtm_variant.cpp')
    code = r'''
#include <cassert>
#include <cstdlib>
#include <new>
int frees, released[12], events;
struct IdleController {
    int id, refs;
    void IncRefCount() { ++refs; }
    void DecRefCount() {
        assert(refs>0);
        if (!--refs) released[events++]=id;
    }
};
struct Heap {
    void Deallocate(void* p) { ++frees; free(p); }
} _g_memoryManager;
'''
    code += src[src.index('struct ControllerPtr\n'):src.index('struct ControllerCollection\n')]
    code += src[src.index('static_assert(sizeof(ControllerPtr)==4'):]
    code += src[src.index('struct B0\n{'):src.index('extern volatile unsigned long DAT_0126fd98;', src.index('struct B0\n{'))]
    code += definition(aux, 'struct C00624070\n{') + ';\n'
    code += definition(aux, LAYER) + '\n'
    code += definition(aux, 'struct SubObject_c9ad60\n{') + ';\n'
    code += 'int freed; void _NiFree_00aa10f0(int n) { assert(!freed); freed=n; }\n'
    code += definition(aux, SUB_DTOR) + r'''
ControllerList* node(IdleController& item, ControllerList* next=nullptr) {
    return new (malloc(sizeof(ControllerList))) ControllerList{ControllerPtr(&item),next};
}
int updates;
C* receiver;
void __fastcall updated(C* self, void*) { assert(self==receiver); ++updates; }
int main() {
    IdleController a{1}, b{2}, c{3}, d{4};
    {
        ControllerList list{ControllerPtr(&a),node(b,node(c))};
        list.item=list.item;
        list.RemoveNode(ControllerPtr(&d));
        assert(frees==0 && events==1 && released[0]==4);
        list.RemoveNode(ControllerPtr(&a));
        assert(list.item.m_pObject==&b && b.refs==1 && !a.refs);
        assert(list.next->item.m_pObject==&c && frees==1 && released[1]==1);

        list.RemoveNode(ControllerPtr(&c));
        assert(!list.next && !c.refs && frees==2 && released[2]==3);
        list.RemoveNode(ControllerPtr(&b));
        assert(!list.item.m_pObject && !b.refs && frees==2 && released[3]==2);
    }
    assert(events==4);
    {
        ControllerList list{ControllerPtr(&a),node(b,node(c))};
        list.RemoveNode(ControllerPtr(nullptr));
        assert(events==4 && frees==2 && a.refs==1 && b.refs==1 && c.refs==1);
    }
    assert(events==7 && frees==4);
    assert(released[4]==2 && released[5]==3 && released[6]==1);
    void* table[50]{};
    table[49]=reinterpret_cast<void*>(&updated);
    O obj{};
    C wrapper{table,0,&obj};
    receiver=&wrapper;
    obj.bits=0x1234;
    wrapper.bhkWorldObject_EnableCollision(0);
    assert(obj.bits==0x5234 && updates==1);
    wrapper.bhkWorldObject_EnableCollision(1);
    assert(obj.bits==0x1234 && updates==2);
    wrapper.object=nullptr;
    wrapper.bhkWorldObject_EnableCollision(0);
    assert(updates==3);
    for (unsigned i=0;i<128;++i) {
        C00624070 v{i|0xffffff80u};
        assert(v.CFilter_QBipLayer()==(i==8 || i==29));
    }
    { SubObject_c9ad60 sub; sub.m_00=42; }
    assert(freed==42);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-world-') as tmp:
        cpp = Path(tmp) / 'world.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            finally:
                release_image(image)
            print(f'Win32 /{opt}: controller lifetime, collision flags, layers, and cleanup passed')


if __name__ == '__main__':
    run()
