"""Run the native Win32 portal attachment, including array growth and releases."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_nitarray_owner import MAIN
from x86_scene_owners import OB1


def fixture():
    node = source(MAIN + 'ninode.cpp')
    scene = source(OB1)
    array = source(MAIN + 'nitarray.inl')
    writer = source('src/staging/blk_00c00000_o2.cpp')
    native = (ROOT / 'tools/x64/fnv_native_node.inl').read_text()
    code = r'''
#include <cassert>
#include <intrin.h>
#include "fnv_native_allocator.h"
#include "fnv_native_nirefobject.inl"
// Only the NiRefObject base is used in the PC attachment and array code.
static int destroyed;
class NiAVObject final : public NiRefObject {
public:
    ~NiAVObject() override { ++destroyed; }
};
#define FNV64_NIPOINTER_INLINE_BODIES
#include "fnv_win32_portal_children.h"
#include "fnv_win32_scene_array.h"
using ChildPointer = NiPointer<NiAVObject>;
using ChildArrayBase = NiTArray<ChildPointer, NiTNewInterface<ChildPointer>>;
'''
    code += native[native.index('template<> ChildArrayBase::NiTArray'):native.index('NiNode::NiNode')]
    code += definition(native, 'template<> void ChildArrayBase::SetSize(') + '\n'
    code += definition(writer, 'template <> void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::SetAt(') + '\n'
    code += array[array.index('// @fnv 0x004afc50'):array.index('// @fnv 0x00a1e680')]
    code += definition(node, 'template<> unsigned int NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::AddFirstEmpty(') + '\n'
    code += definition(scene, 'namespace fnv5b5f0 {') + '\n'
    return code + r'''
int main() {
    {
        fnv5b5f0::Owner_c5b5f0 portal;
        auto& items = portal.m_kArray;
        auto attach = [&](NiAVObject* p) { portal.BSPortalGraph_AttachQAlwaysRenderChild(p); };
        items.m_usGrowBy = 2;
        attach(nullptr);
        assert(items.AddFirstEmpty(ChildPointer()) == ~0u);
        assert(!items.m_usSize && !items.m_usESize && !items.m_pBase);
        auto* first = new NiAVObject;
        auto* second = new NiAVObject;
        attach(first);
        assert(items.m_usMaxSize == 2 && first->GetRefCount() == 1);
        attach(second);
        attach(first);
        assert(first->GetRefCount() == 1 && second->GetRefCount() == 1);
        assert(items.m_usESize == 2 && items.m_usSize == 2);
        items.m_pBase[0] = static_cast<NiAVObject*>(nullptr);
        --items.m_usESize;
        assert(destroyed == 1);
        auto* third = new NiAVObject;
        attach(third);
        assert(items.m_pBase[0].m_pObject == third && third->GetRefCount() == 1);
        assert(items.m_usMaxSize == 2 && items.m_usESize == 2 && items.m_usSize == 2);
        attach(new NiAVObject);
        assert(items.m_usMaxSize == 4 && items.m_usESize == 3 && items.m_usSize == 3);
        assert(items.m_pBase[1].m_pObject == second && items.m_pBase[0].m_pObject == third);
        for (unsigned i = 0; i < 3; ++i)
            assert(items.m_pBase[i].m_pObject->GetRefCount() == 1);
    }
    assert(destroyed == 4 && NiRefObject::ms_lObjectCount == 0);
}
'''


def run():
    cl, env = find_msvc('x86')
    native = ROOT / 'tools/x64'
    with TemporaryDirectory(prefix='portal-children-') as tmp:
        work = Path(tmp)
        for header in ('NiFixedString.h', 'NiGlobalStringTable.h'):
            (work / header).write_text(source('include/' + header), encoding='latin1')
        (work / 'portal.cpp').write_text(fixture(), encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/std:c++17', '/EHsc', '/Zc:sizedDealloc-', '/' + mode,
                            '/I' + str(work), '/I' + str(ROOT / 'include'), '/I' + str(native), 'portal.cpp',
                            str(native / 'fnv_native_allocator.cpp'), str(native / 'fnv_native_global_new.cpp'),
                            '/Fe:' + str(exe)], cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, check=True, timeout=10)
            release_image(exe)
            print(mode, 'Win32 portal children, duplicate/hole, growth and ownership passed')


if __name__ == '__main__':
    run()
