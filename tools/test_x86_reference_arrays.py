"""Win32 borrowed cell-array slots: signed forwarding, size and write-through."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_trivial_arrays import SIMPLE


def run():
    assert '#include "fnv_win32_reference_arrays.inl"' in source(SIMPLE)
    check('reference_arrays', r'''
#include <cassert>
#include <cstdlib>
#include "fnv_win32_reference_arrays.inl"

// Borrow stack storage. Reads must not touch the allocation hooks.
template<class T, unsigned N> BSSimpleArray<T,N>::BSSimpleArray()
    : pBuffer(nullptr), iSize(0), SimpleArrayStorage(0) {}
template<class T, unsigned N> BSSimpleArray<T,N>::~BSSimpleArray() {}
template<class T, unsigned N> T* BSSimpleArray<T,N>::_Allocate(unsigned) { abort(); }
template<class T, unsigned N> void BSSimpleArray<T,N>::_Deallocate(T*) { abort(); }
template<class T, unsigned N> T* BSSimpleArray<T,N>::_Reallocate(T*, unsigned) { abort(); }

class NavMeshInfo { public: int id; };
int main()
{
    FormWordArray words;
    CellMeshArray meshes;
    assert(words.GetSize() == 0 && meshes.GetSize() == 0);
    unsigned data[] = {9, 8, 7, 6};
    NavMeshInfo a{10}, b{11};
    NavMeshInfo* refs[] = {&a, nullptr, &b, nullptr};
    words.pBuffer = data;
    meshes.pBuffer = refs;
    words.iSize = meshes.iSize = 3;
    words.SimpleArrayStorage = meshes.SimpleArrayStorage = 4;
    for (int i=0; i<3; ++i) {
        assert(words.GetAtPointer(i) == &data[i]);
        assert(&words.GetAt(i) == &data[i] && &words.GetAt(unsigned(i)) == &data[i]);
        assert(&meshes.GetAt(i) == &refs[i] && &meshes.GetAt(unsigned(i)) == &refs[i]);
    }
    assert(meshes.GetAt(1) == nullptr);
    words.GetAt(1) = 0x80000004u;
    meshes.GetAt(1u) = &b;
    assert(words.GetSize() == 3 && meshes.GetSize() == 3);
    assert(data[0] == 9 && data[1] == 0x80000004u && data[2] == 7 && data[3] == 6);
    assert(refs[0] == &a && refs[1] == &b && refs[2] == &b && !refs[3]);
    assert(a.id == 10 && b.id == 11);
}
''', headers=('include/BSSimpleArray.h',))


if __name__ == '__main__':
    run()
