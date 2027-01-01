#pragma once
template<class T> T* NiTMallocInterface<T>::Allocate(unsigned count)
{
    auto* data = static_cast<T*>(_NiMalloc_00aa1070(count * sizeof(T)));
    for (unsigned i = 0; i < count; ++i)
        data[i] = nullptr;
    return data;
}
template<class T> void NiTMallocInterface<T>::Deallocate(T* items)
{
    _NiFree_00aa10f0(items);
}
