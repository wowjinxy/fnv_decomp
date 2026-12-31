"""Win32 light controller metadata, inherited comparison and NIF version gates."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_light_controllers import ANIM


def run():
    color = source(ANIM + 'nilightcolorcontroller.cpp')
    functions = [method(color, signature) for signature in (
        'const char* NiLightColorController::GetControllerID(',
        'bool NiLightColorController::IsEqual(',
        'bool NiLightColorController::RegisterStreamables(',
        'void NiLightColorController::LoadBinary(',
        'void NiLightColorController::SaveBinary(',
    )]
    check('light_controllers', r'''
#include <cassert>
#include <cstring>
#include "fnv_native_nirtti.inl"
NiRTTI DAT_011f49e4("NiTimeController", nullptr);
#include "fnv_win32_light_controller_types.inl"

// Record the stream operations independently of the parent controller payload.
struct NiStream {
    unsigned m_uiNifFileVersion;
    unsigned short m_usNiTimeControllerFlags;
    unsigned short word;
    int order = 0;
    void ReadLinkID() { order = 10 * order + 3; }
};
namespace FnvStartup {
    void ReadStreamValue(NiStream& s, unsigned short& v) {
        v = s.word;
        s.order = 10 * s.order + 2;
    }
    void WriteStreamValue(NiStream& s, unsigned short v) {
        s.word = v;
        s.order = 10 * s.order + 5;
    }
}
struct NiObject {};
struct NiSingleInterpController : NiObject {
    void LoadBinary(NiStream& s) { s.order = 10 * s.order + 1; }
    void SaveBinary(NiStream& s) { s.order = 10 * s.order + 4; }
    bool IsEqual(NiObject* object) const { return object != nullptr; }
    bool RegisterStreamables(NiStream& s) { return s.order == 1; }
};
struct NiLightColorController : NiSingleInterpController {
    unsigned short m_usLightFlags, guard;
    const char* GetControllerID() const;
    void LoadBinary(NiStream&);
    void SaveBinary(NiStream&);
    bool IsEqual(NiObject*) const;
    bool RegisterStreamables(NiStream&);
};
''' + '\n'.join(functions) + r'''
int main() {
    using namespace FnvControllerTypes;
    assert(Interp.m_pkBaseRTTI == &DAT_011f49e4 && Single.m_pkBaseRTTI == &Interp);
    assert(Dimmer.m_pkBaseRTTI == &Float && Float.m_pkBaseRTTI == &Single);
    assert(Color.m_pkBaseRTTI == &Point3 && Point3.m_pkBaseRTTI == &Single);
    assert(!strcmp(Color.m_pcName, "NiLightColorController"));
    NiLightColorController c{}, other{};
    c.guard = 0xcafe;
    assert(!c.IsEqual(nullptr));
    for (unsigned value = 0; value <= 0xffff; ++value) {
        const auto bits = static_cast<unsigned short>(value);
        NiStream legacy{0x0a000101, bits, 0xbeef};
        c.LoadBinary(legacy);
        assert(c.m_usLightFlags == ((value >> 5) & 63) && legacy.order == 13);
        NiStream saved{0x0a000102, 0, bits};
        c.LoadBinary(saved);
        assert(c.m_usLightFlags == bits && saved.order == 123);
        assert(!strcmp(c.GetControllerID(), (bits & 1) ? "Ambient" : "Diffuse"));
        other.m_usLightFlags = bits ^ 0xfffe;
        assert(c.IsEqual(&other));
        other.m_usLightFlags ^= 1;
        assert(!c.IsEqual(&other));
        NiStream current{0x0a010068, 0, 0};
        c.SaveBinary(current);
        assert(current.order == 45 && current.word == bits);
        c.m_usLightFlags = ~bits;
        current.order = 0;
        c.LoadBinary(current);
        assert(current.order == 12 && c.m_usLightFlags == bits && c.guard == 0xcafe);
    }
    NiStream before{0x0a010067, 0, 0};
    c.LoadBinary(before);
    assert(before.order == 123 && !c.RegisterStreamables(before));
    before.order = 1;
    assert(c.RegisterStreamables(before));
}
''')


if __name__ == '__main__':
    run()
