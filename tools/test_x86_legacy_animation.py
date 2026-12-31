"""Check the loaded legacy NIF gate and controller dispatch without converting real assets."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_legacy_animation import SDM, SHELL


def run():
    converter, sdm = source(SHELL), source(SDM)
    # Stop at the converter's closing brace, independent of nearby controllers.
    end = converter.index('\n}', converter.index('void __cdecl NiOldAnimationConverter_Convert(NiStream& stream, NiObject* root)\n{')) + 2
    init, shutdown = [
        next(line for line in sdm.splitlines() if f'NiStream::{op}PostProcess(' in line)
        for op in ('Register', 'Remove')]
    assert all('(NiOldAnimationConverter_Convert);' in line for line in (init, shutdown))
    check('legacy_animation', r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include "fnv_win32_legacy_animation.h"
#include "fnv_native_nirtti.inl"
NiRTTI DAT_011f49e4("NiTimeController", nullptr);
const NiRTTI FnvStartup::NiObjectNETRTTI("NiObjectNET",nullptr);
const NiRTTI FnvStartup::NiAVObjectRTTI("NiAVObject",&FnvStartup::NiObjectNETRTTI);
struct NiStream {
    unsigned char pad[0xd8];
    unsigned m_uiNifFileVersion;
    using Callback=void (__cdecl*)(NiStream&,NiObject*);
    inline static Callback callback=nullptr;
    static void RegisterPostProcess(Callback cb) { assert(!callback); callback=cb; }
    static void RemovePostProcess(Callback cb) { assert(callback==cb); callback=nullptr; }
};
class NiObject {
public:
    const NiRTTI* type=nullptr;
    virtual const NiRTTI* GetRTTI() const { return type; }
    virtual void* IsSceneNode() const { return nullptr; }
};
''' + converter[converter.index('#include "fnv_win32_legacy_animation.inl"'):end] + r'''
struct Scene : StubAVObject {
    void* IsSceneNode() const override { return const_cast<Scene*>(this); }
};
static unsigned calls;
void __cdecl NiOldAnimationConverter_ConvertRollController(StubController* c) {
    assert(calls++==0);
    c->m_pkNext=nullptr;
}
extern "C" void __cdecl CreateInterpolator(LcOld* c) {
    assert(calls++==1);
    reinterpret_cast<StubController*>(c)->m_pkNext=nullptr;
}
void __cdecl NiOldAnimationConverter_ConvertPathController(StubController*) {
    assert(calls++==2);
}
int main() {
''' + init + r'''
    using namespace FnvLegacyAnimation;
    assert(FloatRTTI.m_pkBaseRTTI==&DAT_011f49e4 && RollRTTI.m_pkBaseRTTI==&FloatRTTI);
    assert(LookAtRTTI.m_pkBaseRTTI==&DAT_011f49e4 && PathRTTI.m_pkBaseRTTI==&DAT_011f49e4);
    NiRTTI derived("Derived",&RollRTTI), sameName("NiRollController",&FloatRTTI);
    StubController roll{},look{},path{},decoy{};
    roll.type=&derived; roll.m_pkNext=&look;
    look.type=&LookAtRTTI; look.m_pkNext=&decoy;
    decoy.type=&sameName;
    path.type=&PathRTTI;
    Scene scene{};
    StubAVObject leaf{};
    StubAVObject* children[]={nullptr,&leaf};
    leaf.type=&FnvStartup::NiAVObjectRTTI;
    leaf.m_pControllers=&path;
    scene.type=&FnvStartup::NiAVObjectRTTI;
    scene.m_pControllers=&roll;
    scene.m_kChildList={nullptr,children,2,2};
    NiStream s{};
    auto cb=NiStream::callback;
    s.m_uiNifFileVersion=0x0a010068;
    cb(s,&scene);
    s.m_uiNifFileVersion--;
    cb(s,nullptr);
    cb(s,&decoy);
    scene.type=&FnvStartup::NiObjectNETRTTI;
    cb(s,&scene);
    assert(!calls);
    scene.type=&FnvStartup::NiAVObjectRTTI;
    cb(s,&scene);
    assert(calls==3 && !roll.m_pkNext && !look.m_pkNext);
''' + shutdown + r'''
    assert(!NiStream::callback);
}
''')


if __name__ == '__main__':
    run()
