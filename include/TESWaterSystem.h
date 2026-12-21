#pragma once

// TESWaterSystem: real name (was WaterZoneManager). All 5 bound methods are TESWaterSystem::* in the names DB; ctor 0x004e1650 is called after a 0xa0-byte allocation at 0x00450cb2 (this header covers only the first 72 bytes).

#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPointer.h"

class NiSourceTexture;

class TESObjectREFR;
class WaterSurface;
class BSFaceGenAnimationData;
class ShadowSceneNode;

// pdb: class TESWaterSystem, size 0xa0 (here 0x48), 23 members
class TESWaterSystem
{
  public:
    int m_uiPathPointIndex;
    char layoutPadding04[0x18];
    NiPointer<NiSourceTexture> spWaterNoiseTexture; // PC +1C, initialized at 004E1650
    char layoutPadding20[0x1C];
    NiTPointerList<WaterSurface*> m_kWaterZoneList;

    void SetWaterNoiseTexture(NiSourceTexture* texture);

    void UpdateWaterZone(TESObjectREFR*, TESObjectREFR*, float); // @ref 0x004e5df0 UpdateWaterZone@TESWaterSystem
    WaterSurface* GetWaterZone(TESObjectREFR*, TESObjectREFR*, float); // @ref 0x004e59f0
    void TESWaterSystem_UpdateWaterSystem(BSFaceGenAnimationData* apCamera, ShadowSceneNode* apNode);
    static void TESWaterSystem_SetIsUnderWater(int index);
    void AddTESObjectToWaterGroup(TESObjectREFR*, TESObjectREFR*, float); // @ref 0x004e5c80 SetWaterHeight@TESWaterSystem
    void AddWaterRipple(NiPoint3, float); // @ref 0x004e8510 AddWaterRipple@TESWaterSystem
    void RemoveTESObjectFromWaterGroup(TESObjectREFR*, WaterSurface*);
};
