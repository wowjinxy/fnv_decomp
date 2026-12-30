#pragma once
#include "NiPSysModifier.h"
#include "NiPoint3.h"
#include <cstddef>
class NiAVObject;
struct StreamArray;

class NiPSysDragModifier : public NiPSysModifier
{
public:
    __declspec(noinline) __declspec(nothrow) NiPSysDragModifier();
    void LoadBinary(NiStream& kStream) override;
    void SaveBinary(NiStream& kStream) override;
    bool IsEqual(NiObject* pkObject) const override;
    void Update(float, NiPSysData*) override;
    NiObject* CloneDragModifier(CloningProcess* process);
    void GetDragViewerStrings(StreamArray& pkStrings);

    NiAVObject* m_pkDragObj;
    NiPoint3 m_kDragDirection;
    float m_fDragStrength;
    float m_fFirstLightParameter;
    float m_fSecondLightParameter;
};
static_assert(sizeof(NiPSysDragModifier) == 0x34);
static_assert(offsetof(NiPSysDragModifier, m_pkDragObj) == 0x18);
static_assert(offsetof(NiPSysDragModifier, m_fDragStrength) == 0x28);
