#pragma once
#include "NiPointer.h"

class NiCamera;
class NiNode;
class NiTexture;

// PC 00F416C0 and 00F41820 construct three consecutive slots each.
extern NiPointer<NiTexture> DAT_011c7804[3];
extern NiPointer<NiTexture> DAT_011c7860[3];
extern unsigned char DAT_011c77e8;
extern unsigned char DAT_011c7834;
extern NiPointer<NiNode> DAT_011c7810;
extern NiPointer<NiNode> DAT_011c786c;
extern NiPointer<NiCamera> DAT_011c781c;
extern NiPointer<NiCamera> DAT_011c7840;

void Object_ProcessEntries_004def20();
void ScreenSplatter_Shutdown();
