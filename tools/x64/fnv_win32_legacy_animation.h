#pragma once
#include "NiRTTI.h"
char* NiViewerStrings_NiGetViewerString_Title(const char* name);

struct NiStream;
class NiObject;
namespace FnvStartup {
    extern const NiRTTI NiObjectNETRTTI;
    extern const NiRTTI NiAVObjectRTTI;
}
namespace FnvLegacyAnimation {
    extern const NiRTTI FloatRTTI, RollRTTI, LookAtRTTI, PathRTTI;
}
void __cdecl NiOldAnimationConverter_Convert(NiStream& stream, NiObject* root);
