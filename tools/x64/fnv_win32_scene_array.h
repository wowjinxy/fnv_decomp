#pragma once

class NiAVObject;
template<class T> class NiPointer;

// 004AFC50 and 004B02D0. Prevent implicit instantiation in the
// collector and NiNode without changing any other element type.
template<> unsigned int NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::Add(
    const NiPointer<NiAVObject>&);
template<> unsigned int NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::SetAtGrow(
    unsigned int, const NiPointer<NiAVObject>&);
