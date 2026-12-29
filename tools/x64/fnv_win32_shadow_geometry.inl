#include "fnv_win32_shadow_entries.inl"

// B9EF7E / B9EF8C and B9F399 / B9F453: both lists own references.
template<> void NiTPointerListBase<NiTPointerAllocator<unsigned>, NiPointer<NiAVObject>>::RemoveAll()
{
    ClearShadowQueue<NiAVObject>(*this);
}

template<> void NiTPointerListBase<NiTPointerAllocator<unsigned>, NiPointer<NiTriBasedGeom>>::RemoveAll()
{
    ClearShadowQueue<NiTriBasedGeom>(*this);
}

NiTPointerList<NiPointer<NiAVObject>>::~NiTPointerList() { RemoveAll(); }
NiTPointerList<NiPointer<NiTriBasedGeom>>::~NiTPointerList() { RemoveAll(); }
