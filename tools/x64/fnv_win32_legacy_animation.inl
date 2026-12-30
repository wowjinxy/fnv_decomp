// PC 00FB55C0, 00FB4FC0, 00FB50A0, 00FB5040. 011F49E4 already
// belongs to the native NiTimeController provider.
extern NiRTTI DAT_011f49e4;
namespace FnvLegacyAnimation {
    const NiRTTI FloatRTTI("NiFloatController", &DAT_011f49e4);
    const NiRTTI RollRTTI("NiRollController", &FloatRTTI);
    const NiRTTI LookAtRTTI("NiLookAtController", &DAT_011f49e4);
    const NiRTTI PathRTTI("NiPathController", &DAT_011f49e4);
}
