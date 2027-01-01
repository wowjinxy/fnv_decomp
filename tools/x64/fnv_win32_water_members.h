#pragma once
#include "NiPoint2.h"
#include "NiPointer.h"
#include "NiTPointerList.h"
#include "NiTPointerMap.h"
#include "BSSoundHandle.h"

class NiRefObject;
class NiSourceTexture;
struct TESWaterForm;
class WaterSurface;
class WadingWaterData;

class WaterZoneList : public NiTPointerList<WaterSurface*>
{
public:
    WaterZoneList();
    ~WaterZoneList();
};
