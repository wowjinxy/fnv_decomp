// E93AD0: 010F0F10 vertex and 010F0F30 pixel caches have the same pooled
// policy as the creator registry, but own neither their keys nor values.
#include "fnv_win32_program_cache.h"
#include "MemoryManagerGlobals.h"
using FnvPooledValue = FnvPooledValueType*;
#include "fnv_win32_pooled_string_map.inl"

namespace FnvProgramCache {
template<class T>
typename Cache<T>::Map* Cache<T>::Create()
{
    void* storage = g_memoryManager.Allocate(sizeof(Map));
    return storage ? ::new (storage) Map(59, false) : nullptr;
}

template<class T>
void Cache<T>::Destroy(Map* map)
{
    if (map) {
        map->RemoveAll();
        map->~Map();
        g_memoryManager.Deallocate(map);
    }
}

template<class T>
T* Cache<T>::Find(Map* map, const char* name)
{
    T* found = nullptr;
    return map && map->GetAt(name, found) ? found : nullptr;
}

template<class T>
void Cache<T>::Insert(Map* map, T* shader)
{
    if (shader && map)
        map->SetAt(shader->GetName(), shader);
}

template<class T>
void Cache<T>::Erase(Map* map, const char* name)
{
    if (map)
        map->RemoveAt(name);
}

template struct Cache<FnvPooledValueType>;
}
