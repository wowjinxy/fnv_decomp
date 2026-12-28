#pragma once
#include "NiTObjectArray.h"
#include "NiPointer.h"
class NiAVObject;

// A5EB20 in NiNode, called by BSPortalGraph::AttachQAlwaysRenderChild.
template<> unsigned int NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::AddFirstEmpty(
    const NiPointer<NiAVObject>&);
