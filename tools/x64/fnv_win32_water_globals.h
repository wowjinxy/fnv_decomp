#pragma once
#include "NiPointer.h"
#include "NiTPointerList.h"

class NiRefObject;
class BSRenderedTexture;

class WaterRenderList : public NiTPointerList<void*>
{
public:
    WaterRenderList();
    ~WaterRenderList();
    void RemoveAll();
};
static_assert(sizeof(WaterRenderList) == 12);
extern WaterRenderList g_011c7bcc, g_011c7c30, g_011c7ce4, g_011c7b80;
extern NiPointer<NiRefObject> g_011c7be8, g_011c7cb8, g_011c7b68, g_011c7b64;
extern NiPointer<BSRenderedTexture> g_011c7c2c, g_011c7ad4;
