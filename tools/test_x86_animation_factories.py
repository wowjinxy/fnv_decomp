"""Win32: exercise the manager, sequence, texture, visibility and FOV loaders."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_controller_loaders import ANIM, PARTICLE, SDM


def run():
    test_texture_maps()
    sdm = source(SDM)
    vis = source(ANIM + 'niviscontroller.cpp')
    emitter = source(PARTICLE + 'nipsysemitterctlr.cpp')
    base = source(ANIM + 'nisingleinterpcontroller.cpp')
    bodies = [
        method(base, 'void* __fastcall NiInterpController_NiInterpController('),
        method(emitter, 'NiSingleInterpController* __fastcall ConstructSingleInterpController('),
        method(vis, 'NiInterpController* __fastcall ConstructInterpController('),
        method(vis, 'NiBoolInterpController* __fastcall ConstructBoolInterpController(NiBoolInterpController* controller, void*)\n{'),
        method(vis, '__forceinline NiVisController* InitializeVisController(void* memory)'),
    ]
    registrations = []
    for index, name in ((25, 'NiControllerManager'), (26, 'NiControllerSequence'),
                        (55, 'NiTextureTransformController'), (61, 'NiVisController'),
                        (69, 'BSFrustumFOVController')):
        unit = source(ANIM + name.lower() + '.cpp')
        decl = f'NiObject* __cdecl {name}_CreateObject()'
        assert decl + ';' in sdm
        bodies.append(method(unit, decl))
        label = f'static const char s_sz{index}[] = "{name}";'
        registration = f'NiStream::RegisterObjectLoader(s_sz{index}, {name}_CreateObject);'
        assert sdm.count(label) == sdm.count(registration) == 1
        registrations.extend([label, registration])
    check('animation_factories', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <new>
alignas(16) static unsigned char bytes[0x80];
static bool fail;
static size_t requested;
static int stage;
struct NiMemObject {
    static void* operator new(size_t size) noexcept {
        requested=size; return fail ? nullptr : bytes;
    }
};
struct NiObject { void* table; unsigned refs; };
struct NiInterpController : NiObject { unsigned short flags; char clock[0x2a]; };
struct NiSingleInterpController : NiInterpController { struct { void* m_pObject; } m_spInterpolator; };
struct NiBoolInterpController : NiSingleInterpController {};
struct NiVisController : NiBoolInterpController {};
struct NiFloatInterpController : NiSingleInterpController {};
struct BSFrustumFOVController : NiFloatInterpController {};
struct NiControllerManager : NiObject { char tail[0x74]; };
NiControllerManager* ConstructControllerManager(NiControllerManager* p) {
    assert(p==(void*)bytes); stage=1; return p;
}
struct NiControllerSequence : NiObject {
    char tail[0x6c];
    NiControllerSequence() { stage=2; }
};
enum { NiTextureTransformController__TransformMember_TT_TRANSLATE_U=0 };
struct NiTextureTransformController : NiFloatInterpController {
    char tail[0x18];
    NiTextureTransformController(void* target,void* map,int member) {
        assert(!target && !map && !member); stage=3;
    }
};
int DAT_0109632c, DAT_0109ac54, DAT_0109780c;
void* kVtbl_NiSingleInterpController;
void* DAT_0109ab44;
void* DAT_01097e8c;
void FnvConstructTimeController(void* p) {
    assert(p==(void*)bytes); stage=4;
    static_cast<NiInterpController*>(p)->flags=0x7c;
}
struct NiStream {
    using Loader = NiObject* (__cdecl*)();
    static inline Loader loaders[5];
    static inline int count;
    static void RegisterObjectLoader(const char* name, Loader factory) {
        const char* expected[]={"NiControllerManager","NiControllerSequence",
            "NiTextureTransformController","NiVisController","BSFrustumFOVController"};
        assert(count<5 && !strcmp(name,expected[count]));
        loaders[count++]=factory;
    }
};
''', *bodies, 'int main() {', *registrations, r'''
    const size_t sizes[]={0x7c,0x74,0x50,0x38,0x38};
    assert(NiStream::count==5);
    for(int i=0; i<5; ++i) {
        stage=0;
        fail=true;
        assert(!NiStream::loaders[i]() && !stage && requested==sizes[i]);
        fail=false;
        memset(bytes,0xa5,sizeof bytes);
        auto* p=NiStream::loaders[i]();
        assert(p==(void*)bytes && requested==sizes[i] && stage==(i<3?i+1:4));
        for(size_t j=sizes[i]; j<sizeof bytes; ++j) assert(bytes[j]==0xa5);
        if (i>=3) {
            auto* s=static_cast<NiSingleInterpController*>(p);
            assert(s->flags==0x5c && !s->m_spInterpolator.m_pObject);
            assert(p->table==(i==3 ? (void*)&DAT_01097e8c : (void*)&DAT_0109780c));
        }
    }
}
''']))


def test_texture_maps():
    unit = source(ANIM + 'nitexturetransformcontroller.cpp')
    check('texture_controller_maps', '\n'.join([r'''
#include <cassert>
#include <cstddef>
struct NiTexturingProperty__Map {};
struct NiTextureTransformController {
    char pad[0x2c];
    void* m_pkTarget;
    char tail[0xc];
    NiTexturingProperty__Map* m_pkMap;
    bool m_bShaderMap;
    unsigned m_uiMapIndex;
    bool IsTextureMapValid();
};
''', method(unit, 'struct TextureShaderMaps') + ';',
        method(unit, 'struct TexturePropertyLayout') + ';',
        method(unit, 'unsigned int TexturePropertyLayout::UpdateState_00a46410()'),
        method(unit, 'bool NiTextureTransformController::IsTextureMapValid()'), r'''
int main() {
    NiTexturingProperty__Map regular, shader;
    NiTexturingProperty__Map* maps[]={nullptr,&regular};
    NiTexturingProperty__Map* list[]={&shader,nullptr,&regular};
    TextureShaderMaps shaders{0,list,3,2};
    TexturePropertyLayout property{};
    property.maps=maps;
    NiTextureTransformController c{};
    assert(!c.IsTextureMapValid());
    c.m_pkTarget=&property;
    c.m_uiMapIndex=1;
    assert(c.IsTextureMapValid() && c.m_pkMap==&regular);
    c.m_pkTarget=nullptr;
    c.m_bShaderMap=true;
    assert(c.IsTextureMapValid() && c.m_pkMap==&regular);
    c.m_pkTarget=&property;
    c.m_pkMap=nullptr;
    assert(!property.UpdateState_00a46410() && !c.IsTextureMapValid());
    property.shaders=&shaders;
    assert(property.UpdateState_00a46410()==2 && !c.IsTextureMapValid());
    c.m_uiMapIndex=2;
    assert(!c.IsTextureMapValid() && !c.m_pkMap);
    c.m_uiMapIndex=0;
    assert(c.IsTextureMapValid() && c.m_pkMap==&shader);
}
''']))


if __name__ == '__main__':
    run()
