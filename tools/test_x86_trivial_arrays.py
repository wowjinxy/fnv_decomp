"""Exercise all four Win32 secondary array operations at the heap boundary."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_trivial_arrays import FOLLOWER, RECIPE, HIGH, IDLE, SIMPLE


def entry_points():
    simple = source(SIMPLE)
    text = definition(simple, 'namespace fnv_008454f0 {') + '\n'
    for path, classes, methods in (
        (FOLLOWER, ('GlobalObject_00869f00', 'FUN_006442b0_class', 'FUN_006443d0'),
         ('void* FUN_006442b0_class::BSSimpleArray_FollowerDist_1024_',
          'void GlobalObject_00869f00::ResetPointer()', 'void* FUN_006443d0::Destroy(')),
        (RECIPE, ('StandIn', 'GlobalObject_0072ce30'),
         ('StandIn* StandIn::Initialize()', 'void GlobalObject_00869f00::InitFromGlobal()',
          'void* GlobalObject_0072ce30::DestroyAndFree(')),
        (HIGH, ('Y0042f7d0',), ('Y0042f7d0* Y0042f7d0::BSSimpleArray_TESIdleForm_1024_',)),
        (IDLE, ('FUN_00905960_Class',),
         ('void GlobalObject_00869f00::InitFromGlobal_fnv_00905910()',
          'void* FUN_00905960_Class::FUN_00905960(')),
    ):
        unit = source(path)
        for name in classes:
            text += definition(unit, 'struct ' + name + '\n' if name in (
                'FUN_006443d0', 'GlobalObject_0072ce30', 'FUN_00905960_Class')
                else 'struct ' + name + ' :') + ';\n'
        for method in methods:
            text += definition(unit, method) + '\n'
    text += definition(simple, 'void GlobalObject_00869f00::Clear(bool freeStorage)') + '\n'
    return text

HARNESS = r'''
#include "fnv_win32_trivial_array.h"
#include <cassert>
#include <cstring>

using namespace FnvArray;
alignas(16) static unsigned char memory[128];
static unsigned allocated, resized, freed;
static Storage* current;
void* __cdecl FormHeap_Allocate(unsigned bytes) {
    assert(bytes && !allocated);
    allocated=bytes;
    return memory;
}
void* __cdecl Reallocate(void* p, unsigned bytes) {
    assert(p==memory && !resized);
    resized=bytes;
    return memory+64;
}
void __cdecl FormHeapFreeAndLog_00401030(void* p) {
    if (!freed) {
        assert(current->buffer==p && p==memory+64);
        assert(current->capacity==4 && current->size==2);
    } else {
        assert(freed==1 && current==p);
        assert(!current->buffer && !current->capacity && !current->size);
    }
    ++freed;
}

template<Kind K> void check(unsigned stride) {
    Array<K> value;
    current=&value;
    for (unsigned flags=0;flags<4;++flags) {
        allocated=resized=freed=0;
        std::memset(memory,0x73,sizeof memory);
        value.InitializeArray(0);
        assert(!allocated && !value.buffer && !value.size && !value.capacity);
        value.size=11; value.capacity=12;
        value.Clear(true);
        assert(value.size==11 && value.capacity==12 && !freed);
        value.InitializeArray(2);
        assert(allocated==stride*2 && value.buffer==memory && value.size==2 && value.capacity==2);
        for (unsigned i=0;i<allocated;++i) assert(memory[i]==0x73);
        const auto* table=value.methods;
        value.Clear(false);
        assert(!value.size && value.buffer==memory && value.capacity==2 && !freed);
        value.buffer=table->resize(&value,value.buffer,4);
        assert(resized==stride*4);
        value.capacity=4; value.size=2;
        assert(table->destroy(&value,flags)==&value);
        assert(freed==1+(flags&1) && value.methods==table);
        value.Clear(true);
        assert(freed==1+(flags&1));
    }
}
// Generated entries
template<class A> void checkClear() {
    allocated=resized=freed=0;
    A value;
    current=&value;
    value.methods=Array<Idle>::Table();
    value.buffer=memory+64;
    value.capacity=4;
    value.size=2;
    value.Clear(false);
    assert(!freed && !value.size && value.capacity==4 && value.buffer==memory+64);
    value.size=2;
    value.Clear(true);
    value.Clear(true);
    assert(freed==1 && !value.size && !value.capacity && !value.buffer);
}
int main() {
    checkClear<GlobalObject_00869f00>();
    checkClear<fnv_008454f0::FUN_008454f0>();
    assert(Array<Recipe>::Table()!=Array<Idle>::Table());
    check<Follower>(16);
    check<Recipe>(4);
    check<Idle>(4);
    for (unsigned k=0;k<3;++k) {
        allocated=resized=freed=0;
        FUN_006442b0_class follower;
        StandIn recipe;
        Y0042f7d0 idle;
        if (k==0) {
            current=&follower;
            assert(follower.BSSimpleArray_FollowerDist_1024_BSSimpleArray_FollowerDist_1024(2)==current);
            assert(allocated==32 && current->methods==Array<Follower>::Table());
        } else if (k==1) {
            current=&recipe;
            assert(recipe.Initialize()==current && !allocated);
            assert(current->methods==Array<Recipe>::Table());
            current->buffer=current->methods->allocate(current,2);
            current->size=2;
        } else {
            current=&idle;
            assert(idle.BSSimpleArray_TESIdleForm_1024_BSSimpleArray_TESIdleForm_1024(2)==current);
            assert(allocated==8 && current->methods==Array<Idle>::Table());
        }
        current->buffer=current->methods->resize(current,current->buffer,4);
        current->capacity=4;
        auto* table=current->methods;
        current->methods=nullptr;
        void* out=k==0 ? reinterpret_cast<FUN_006443d0*>(current)->Destroy(1) :
                  k==1 ? reinterpret_cast<GlobalObject_0072ce30*>(current)->DestroyAndFree(1) :
                         reinterpret_cast<FUN_00905960_Class*>(current)->FUN_00905960(1);
        assert(out==current && freed==2 && current->methods==table);
    }
}
'''


def run():
    cl, env = find_msvc('x86')
    include = Path(__file__).resolve().with_name('x64')
    with TemporaryDirectory(prefix='fnv-array-slots-') as tmp:
        cpp = Path(tmp) / 'slots.cpp'
        cpp.write_text(HARNESS.replace('// Generated entries', entry_points()), encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(include), str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: array strides, slots, flags and free order passed')


if __name__ == '__main__':
    run()
