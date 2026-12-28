"""Exercise the actual Win32 cell and lockpick reference scopes."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_reference_guards import CELL, LOCK


def run():
    cl, env = find_msvc('x86')
    cell = source(CELL)
    text = r'''
#include <cassert>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"

struct NiRefObject {
    int count, acquired, released;
    void IncRefCount() { ++count; ++acquired; }
    void DecRefCount() { assert(count==1); --count; ++released; }
} node;
NiRefObject* current;
bool locked;
int calls;
'''
    text += definition(cell, 'struct Guard : NiPointer<NiRefObject>') + ';\n'
    text += r'''
static_assert(sizeof(Guard)==4);
struct LockA {
    void Acquire(int i) { assert(!i && !locked && !node.count); locked=true; }
    void Release() { assert(locked && !node.count); locked=false; }
} DAT_011ca1a0;
struct Owner {
    void Method(Guard* g) {
        assert(locked && g->m_pObject==current && node.count==!!current);
        ++calls;
    }
} DAT_011ca174;
'''
    text += definition(cell, 'void __cdecl RunWithLock(') + '\n'
    text += r'''
int phase, camera, fallback;
bool useCamera;
float DAT_01030ff4;
struct SingletonGetter {
    void* p;
    void* Modelloader_GetReferencedThis() { return p; }
} DAT_011da24c, DAT_011da224;
struct ProcBase { void RendererClearBufferHook() {} } renderer;
struct ObjC {
    void BSCullingProcess_PushCullMode(int mode) { assert(mode==1 && phase==0); phase=1; }
    void BSCullingProcess_SetAccumulator(void* p) {
        assert(node.count==!!current);
        if (phase==1) { assert(p==current); phase=2; }
        else { assert(phase==4 && !p); phase=5; }
    }
    void BSCullingProcess_PopCullMode() { assert(phase==5 && !node.count); phase=6; }
} cull;
struct ObjB {
    void* FUN_008d80e0() { return &cull; }
    void* FUN_006629f0() { return &fallback; }
} scene;
struct ObjD { void* RaceSexMenu_GetProjectorFile() { return current; } } ui;
void* NiXenonRenderer_GetRenderer(int,int) { return &renderer; }
void* Main_GetWorldSceneGraph() { return &scene; }
void* InterfaceManager_GetSingleton() { return &ui; }
void UpdateCameraFrustum(void*,float) {}
int FUN_00450b80(int i) { return i; }
void BSShaderUtil_AccumulateScene(void* cam,int,void* c) {
    assert(phase==2 && cam==(useCamera?&camera:&fallback) && c==&cull);
    phase=3;
}
void FUN_00b6c0d0(void*,void* p,int) {
    assert(phase==3 && p==current && node.count==!!current);
    phase=4;
}
'''
    text += definition(source(LOCK), 'void __cdecl LockPickMenu_Draw3DElements(')
    text += r'''
int main() {
    LockPickMenu_Draw3DElements();
    assert(phase==0);
    DAT_011da24c.p=&node;
    for (int i=0;i<4;++i) {
        current=i%2?&node:nullptr;
        useCamera=i>=2;
        DAT_011da224.p=useCamera?&camera:nullptr;
        RunWithLock(current);
        assert(!locked && calls==i+1 && !node.count);
        phase=0;
        LockPickMenu_Draw3DElements();
        assert(phase==6 && !node.count);
        assert(node.acquired==2*((i+1)/2) && node.acquired==node.released);
    }
}
'''
    with TemporaryDirectory(prefix='fnv-reference-') as tmp:
        out = Path(tmp)
        (out / 'NiPointer.h').write_text(source('include/NiPointer.h'), encoding='latin1')
        cpp = out / 'reference.cpp'
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=20)
            finally:
                release_image(image)
            print(f'Win32 /{opt}: cell and lockpick ownership passed')


if __name__ == '__main__':
    run()
