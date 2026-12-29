"""Win32 shader startup/shutdown against the native string table and pointer bodies."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition


def run():
    cl, env = find_msvc('x86')
    fade = source('src/bsshader/bsfadenode.cpp')
    util = source('src/bsshader/bsshaderutil.cpp')
    init = source('src/bsshader/bsshadersdm.cpp')
    release = source('src/staging/blk_00b60000_o2.cpp')
    kill = source('src/staging/blk_00bc0000_o2.cpp')
    with TemporaryDirectory(prefix='fnv-shader-sdm-') as tmp:
        for name in ('NiFixedString.h', 'NiGlobalStringTable.h', 'NiPointer.h'):
            (Path(tmp) / name).write_text(source('include/' + name), encoding='latin1')
        cpp = Path(tmp) / 'sdm.cpp'
        text = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#define FNV_X86_POINTER_DEFAULT
#define FNV_X86_POINTER_DTOR
#include "NiPointer.h"
#include "NiFixedString.h"
#include "fnv_native_string_table.inl"
#include "fnv_win32_shader_sdm.h"

int records, wrappers, properties;
void* _NiMalloc_00aa1070(unsigned n) { ++records; return malloc(n); }
void _NiFree_00aa10f0(void* p) { --records; free(p); }
void* NiFixedString::operator new(size_t n) {
    assert(!FnvShader::Initialized && n == 4);
    ++wrappers;
    return malloc(n);
}
struct NiAlphaProperty {
    unsigned m_uiRefCount;
    unsigned short m_uFlags;
    unsigned char m_ucAlphaTestRef;
    NiAlphaProperty() : m_uiRefCount(0), m_uFlags(0xec), m_ucAlphaTestRef(0) { ++properties; }
    void IncRefCount() { ++m_uiRefCount; }
    void DecRefCount() {
        assert(m_uiRefCount);
        if (!--m_uiRefCount) { --properties; delete this; }
    }
};
struct BSFadeNode {
    static NiPointer<NiAlphaProperty> ms_pAlphaProperty;
    static NiFixedString* ms_pFadeNodeAnimationName;
    static void InitializeMultiBounds();
};
struct BSShaderInitializer { static void InitializeMultiBounds(); };
void NiFixedString::operator delete(void* p) {
    assert(FnvShader::Initialized && !BSFadeNode::ms_pAlphaProperty.m_pObject);
    if (wrappers == 3) assert(p == BSFadeNode::ms_pFadeNodeAnimationName);
    if (wrappers == 2) assert(p == FnvShader::ConvertedTexture);
    if (wrappers == 1) assert(p == FnvShader::BackgroundConvertedTexture);
    --wrappers;
    free(p);
}
void NiFixedString::operator delete(void* p, size_t) { NiFixedString::operator delete(p); }
struct ListHeap {
    int calls = 0;
    bool succeed = false;
    void* Allocate(unsigned size) {
        assert(size == 8);
        ++calls;
        return succeed ? malloc(size) : nullptr;
    }
} g_memoryManager;
'''
        text += definition(release, 'struct FUN_00b63bf0_cls') + ';\n'
        text += definition(release, 'void FUN_00b63bf0_cls::AppendItem(') + '\n'
        for unit, prefix in [(init, 'bool FnvShader::Initialized'), (util, 'NiFixedString* FnvShader::'),
                             (fade, 'NiPointer<NiAlphaProperty> BSFadeNode::'),
                             (fade, 'NiFixedString* BSFadeNode::')]:
            text += '\n'.join(l for l in unit.splitlines() if l.startswith(prefix)) + '\n'
        for unit, signature in (
            (fade, 'template <class T> inline NiPointer<T>& NiPointer<T>::operator=(T* pkNew)'),
            (fade, 'template <class T> inline T* NiPointer<T>::operator->() const'),
            (fade, 'void BSFadeNode::InitializeMultiBounds()'),
            (util, 'void BSShaderUtil::InitSDM()'),
            (init, 'void BSShaderInitializer::InitializeMultiBounds()'),
            (fade, 'void __cdecl BSFadeNode_KillSDM()'),
            (release, 'void __cdecl ReleaseStringHolders()'),
            (kill, 'void __cdecl Object_UpdateFields_00bc2960()'),
        ):
            text += definition(unit, signature) + '\n'
        text += r'''
int main() {
    FUN_00b63bf0_cls root{};
    unsigned short zero = 0, value = 42;
    root.AppendItem(&zero);
    root.AppendItem(&value);
    assert(root.item == value && !root.next && !g_memoryManager.calls);
    root.AppendItem(&value);
    assert(!root.next && g_memoryManager.calls == 1);
    g_memoryManager.succeed = true;
    for (unsigned short i : {4, 7}) root.AppendItem(&i);
    root.AppendItem(&zero);
    assert(root.next->item == 4 && root.next->next->item == 7);
    assert(!root.next->next->next && g_memoryManager.calls == 3);
    free(root.next->next);
    free(root.next);
    using namespace FnvShader;
    auto& alpha = BSFadeNode::ms_pAlphaProperty;
    auto& anim = BSFadeNode::ms_pFadeNodeAnimationName;
    Object_UpdateFields_00bc2960();
    for (int cycle = 0; cycle < 4; ++cycle) {
        assert(!Initialized && !alpha.m_pObject && !anim && !ConvertedTexture && !BackgroundConvertedTexture);
        BSShaderInitializer::InitializeMultiBounds();
        auto* property = alpha.m_pObject;
        BSShaderInitializer::InitializeMultiBounds();
        assert(Initialized && properties == 1 && wrappers == 3 && records == 3);
        assert(property && property == alpha.m_pObject && property->m_uiRefCount == 1);
        assert(property->m_uFlags == 0xed && property->m_ucAlphaTestRef == 0);
        assert(!strcmp(anim->m_kHandle, "FadeNode Anim"));
        assert(!strcmp(ConvertedTexture->m_kHandle, "ConvertedTexture"));
        assert(!strcmp(BackgroundConvertedTexture->m_kHandle, "BackgroundConvertedTexture"));
        const bool keep = cycle % 2;
        if (keep) property->IncRefCount();
        NiFixedString retained("ConvertedTexture");
        assert(StringRecord(retained.m_kHandle)->refs == 2);
        Object_UpdateFields_00bc2960();
        Object_UpdateFields_00bc2960();
        assert(!Initialized && !alpha.m_pObject && !anim && !ConvertedTexture && !BackgroundConvertedTexture);
        assert(!wrappers && properties == int(keep));
        if (keep) { assert(property->m_uiRefCount == 1); property->DecRefCount(); }
        assert(StringRecord(retained.m_kHandle)->refs == 1);
        NiGlobalStringTable_FreeUnusedStrings();
        assert(records == 1);
    }
    NiGlobalStringTable_FreeUnusedStrings();
    assert(!records && !properties && !wrappers);
}
'''
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + tmp, '/I' + str(ROOT / 'tools/x64'),
                            '/FI' + str(ROOT / 'tools/x64/fnv_x64.h'), str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 shader lifetime test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: four shader cycles, release order and retained references passed')


if __name__ == '__main__':
    run()
