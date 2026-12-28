"""Exercise the generated Gamebryo smart-pointer operations with observed ownership."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_pointer_lifetime import GRASS, MOVER, SHADER, SMART


def shader_test():
    smart = source(SMART)
    ops = source(SMART.replace('.h', '_decls.h'))
    return r'''
#include <cassert>
#include "fnv_x64.h"
#include "NiPointer.h"
struct Lifetime {
    virtual ~Lifetime() {}
    virtual void DeleteThis() { assert(!m_uiRefCount); ++deleted; }
    unsigned m_uiRefCount = 0, deleted = 0;
};
struct NiD3DPixelShader : Lifetime {};
struct NiGPUProgram : Lifetime {};
static_assert(offsetof(Lifetime, m_uiRefCount)==4);
template <class T> NiPointer<T>::NiPointer() : m_pObject(nullptr) {}
''' + definition(ops, 'template <class T> struct NiPointerRefOps') + ';\n' + \
        definition(smart, 'template <class T> inline NiPointer<T>::~NiPointer()') + '\n' + \
        definition(smart, 'template <class T> inline NiPointer<T>& NiPointer<T>::operator=(T* pkNew)') + r'''
void CheckGPU() {
    NiD3DPixelShader shader;
    shader.m_uiRefCount = 2;
    { NiPointer<NiD3DPixelShader> p; p.m_pObject = &shader; }
    assert(!shader.deleted && shader.m_uiRefCount==1);
    { NiPointer<NiD3DPixelShader> p; p.m_pObject = &shader; }
    assert(shader.deleted==1 && !shader.m_uiRefCount);
    NiGPUProgram a, b;
    {
        NiPointer<NiGPUProgram> p;
        assert(&(p = &a)==&p);
        p = &a;
        assert(!a.deleted && a.m_uiRefCount==1);
        p = &b;
        assert(a.deleted==1 && !a.m_uiRefCount && b.m_uiRefCount==1);
        p = nullptr;
        assert(!p.m_pObject && b.deleted==1 && !b.m_uiRefCount);
    }
    assert(a.deleted==1 && b.deleted==1);
}
'''


def run():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-pointer-') as tmp:
        out = Path(tmp)
        (out / 'NiPointer.h').write_text(source('include/NiPointer.h'), encoding='latin1')
        text = r'''
void CheckGPU();
#include <cassert>
#define FNV_X86_POINTER_DTOR
#define FNV_X86_POINTER_ASSIGN
#define FNV_X86_POINTER_COPY
#include "NiPointer.h"
struct NiRefObject {
    int refs;
    NiPointer<NiRefObject>* source;
    NiRefObject* replacement;
    void DecRefCount() {
        assert(refs>0);
        if (!--refs && source) source->m_pObject = replacement;
    }
    void IncRefCount() { ++refs; }
};
struct NiAVObject {
    NiPointer<NiAVObject>* slot;
    int refs, calls;
    void DecRefCount() { ++calls; assert(slot->m_pObject==this && refs>0); --refs; }
    void IncRefCount() { ++calls; assert(slot->m_pObject==this); ++refs; }
};
struct NiNode {
    int refs;
    void DecRefCount() { assert(refs>0); --refs; }
};
template <class T> NiPointer<T>::NiPointer() : m_pObject(nullptr) {}
static_assert(sizeof(NiPointer<NiNode>)==4 && sizeof(NiPointer<NiAVObject>)==4);
'''
        for path, start in ((MOVER, 'template NiPointer<NiNode>::~NiPointer();'),
                            (SHADER, 'template NiPointer<NiAVObject>& NiPointer<NiAVObject>::operator=(NiAVObject*);')):
            assert source(path).count(start) == 1
            text += start + '\n'
        text += definition(source(GRASS), 'static void ClearGrassReference(')
        text += r'''
int main() {
    CheckGPU();
    {
        NiRefObject original{1}, replacement{1};
        NiPointer<NiRefObject> src, dst;
        NiRefObject old{1, &src, &replacement};
        src.m_pObject = &original;
        dst.m_pObject = &old;
        assert(&(dst = src)==&dst && !old.refs && original.refs==1);
        assert(dst.m_pObject==&replacement && replacement.refs==2);
        dst = src;
        assert(replacement.refs==2);
        dst = dst;
        assert(replacement.refs==2);
    }
    NiNode node{2};
    { NiPointer<NiNode> p; p.m_pObject = &node; }
    { NiPointer<NiNode> empty; }
    assert(node.refs==1);
    NiAVObject a{}, b{};
    {
        NiPointer<NiAVObject> p;
        a.slot = b.slot = &p;
        assert(&(p = &a)==&p && a.refs==1 && a.calls==1);
        p = &a;
        assert(a.refs==1 && a.calls==1);
        p = &b;
        assert(a.refs==0 && a.calls==2 && b.refs==1 && b.calls==1);
        p = nullptr;
        assert(!p.m_pObject && b.refs==0 && b.calls==2);
        p = &a;
        ClearGrassReference(p);
        ClearGrassReference(p);
        assert(!p.m_pObject && !a.refs && a.calls==4);
        p = &b;
    }
    assert(!b.refs && b.calls==4);
}
'''
        gpu = out / 'gpu.cpp'
        gpu.write_text(shader_test(), encoding='ascii')
        cpp = out / 'pointer.cpp'
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'),
                            str(cpp), str(gpu), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=20)
            finally:
                release_image(image)
            print(f'Win32 /{opt}: scene and shader ownership, copy reload and cleanup passed')


if __name__ == '__main__':
    run()
