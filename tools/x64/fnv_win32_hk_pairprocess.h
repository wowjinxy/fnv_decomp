#pragma once
#include "fnv_win32_hk_bvprocess.h"
class ShapeKeyCombination;
struct AgentSubtypeMarker;
struct WorldOperationEntry;
void __cdecl ProcessAgentSectorsAndChildren_00da5b80(AgentSectorPointerArray&, const AgentSubtypeMarker&,
    const hkpShapeContainer*, const hkpShapeContainer*, const ShapeKeyCombination*, WorldOperationEntry&);
