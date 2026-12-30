#include "fnv_win32_light_controller_types.h"

extern NiRTTI DAT_011f49e4; // the existing NiTimeController
namespace FnvControllerTypes {
// FB4AA0, FB4B90, FB5580, FB55E0, FB50C0, FB50E0.
const NiRTTI Interp("NiInterpController", &DAT_011f49e4);
const NiRTTI Single("NiSingleInterpController", &Interp);
const NiRTTI Float("NiFloatInterpController", &Single);
const NiRTTI Point3("NiPoint3InterpController", &Single);
const NiRTTI Dimmer("NiLightDimmerController", &Float);
const NiRTTI Color("NiLightColorController", &Point3);
}
