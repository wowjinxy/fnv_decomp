"""Bright-pass shader ownership, observing the renderer and allocator edges."""
from test_x86_pair_map import check
from test_x86_actor_stop import source
from x86_blur_entries import BRIGHT


def run():
    shared = source(BRIGHT + '_blur_reload_support.h')
    shared = shared[shared.index('class ImageSpaceTexture;'):shared.rindex('#endif')]
    variants = source(BRIGHT + '.h')
    variants = variants[variants.index('class ImageSpaceBlurShader '):variants.rindex('#endif')]
    owner = source(BRIGHT + '_h_unit.cpp')
    owner = owner[owner.index('static_assert'):]
    check('bright', SUPPORT + shared + variants + owner + TEST, ['include/NiPointer.h'])


SUPPORT = r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include <new>
#include <intrin.h>
#include "fnv_native_nirefobject.inl"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
static int step;
static unsigned char* storage;
void NiMemObject::operator delete(void* p, size_t size) {
    assert(p==storage && size==0xd0 && ++step==5);
}
struct BSShader : NiMemObject {
    unsigned fields[26];
    virtual ~BSShader() { assert(++step==4); }
};
template<class T> struct NiTPrimitiveArray {
    unsigned fields[4]{};
    void SetSize(unsigned n) {
        assert(n==3 && reinterpret_cast<unsigned char*>(this)==storage+0x94);
        fields[0]=n;
    }
};
struct BSShaderManager {
    struct BSShaderMacro {
        const char* pcPath;
        struct { const char *Name, *Definition; } kMacros[9];
    };
};
namespace INISettingCollection { namespace Display {
    struct { struct { bool b; } uValue; } bDoTestHDR;
}}
#define fnv_zlib_memset memset
'''

TEST = r'''
ImageSpaceEffect::~ImageSpaceEffect() {
    assert(++step==3 && reinterpret_cast<unsigned char*>(this)==storage+0x6c);
}
ImageSpaceEffectShader::ImageSpaceEffectShader() {}
static const char* expected;
using Macro = BSShaderManager::BSShaderMacro;
void ImageSpaceEffectShader::InitShaders(const Macro&, const Macro& pixel, const char*,
                                        const char*, const char*) {
    assert(!strcmp(pixel.kMacros[1].Definition, expected));
    expected=nullptr;
}
void ImageSpaceEffectShader::SetupShaderDeclaration() { assert(false); }
void ImageSpaceEffectShader::Func_81() { assert(false); }
void ImageSpaceEffectShader::SetParameters() { assert(false); }
bool ImageSpaceEffectShader::SetupPasses() { return true; }
struct Watch : NiRefObject {
    int order;
    void DeleteThis() override { assert(++step==order); }
};
template<class T> void exercise(const char* taps) {
    static_assert(sizeof(T)==0xd0);
    alignas(16) unsigned char buf[0xe0] = {};
    storage=buf;
    for (int mode=0; mode<2; ++mode) {
        buf[0xd0]=42;
        step=0;
        Watch vertex,pixel;
        vertex.order=2; pixel.order=1;
        T* obj=::new (storage) T;
        assert(obj->pTextures.fields[0]==3);
        expected=taps;
        INISettingCollection::Display::bDoTestHDR.uValue.b=!!mode;
        obj->SetupShader();
        assert(!expected);
        obj->vertexRef=&vertex;
        obj->pixelRef=&pixel;
        if (mode) delete static_cast<ImageSpaceEffect*>(obj);
        else delete static_cast<BSShader*>(obj);
        assert(step==5 && !vertex.GetRefCount() && !pixel.GetRefCount() && buf[0xd0]==42);
    }
}
int main() {
    exercise<ImageSpaceBlurShader>("3");
    exercise<ImageSpaceShaderVariant4>("5");
    exercise<ImageSpaceShaderVariant5>("7");
    exercise<ImageSpaceShaderVariant6>("9");
    exercise<ImageSpaceShaderVariant1>("11");
    exercise<ImageSpaceShaderVariant2>("13");
    exercise<ImageSpaceShaderVariant3>("15");
}
'''

if __name__ == '__main__':
    run()
