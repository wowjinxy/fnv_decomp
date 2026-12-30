#include "fnv_win32_light_types.h"

namespace FnvStartup { extern const NiRTTI NiAVObjectRTTI; }

namespace FnvLightTypes {
// FB5930, FB5B30, FB5C00, FB5CB0, FB6300 and FB6590, respectively.
const NiRTTI DynamicEffect("NiDynamicEffect", &FnvStartup::NiAVObjectRTTI);
const NiRTTI Light("NiLight", &DynamicEffect);
const NiRTTI Directional("NiDirectionalLight", &Light);
const NiRTTI Point("NiPointLight", &Light);
const NiRTTI Spot("NiSpotLight", &Point);
const NiRTTI Ambient("NiAmbientLight", &Light);
}
