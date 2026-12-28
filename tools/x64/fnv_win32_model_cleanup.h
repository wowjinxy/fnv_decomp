#pragma once
#include <new>

// 401030 is ordinary global delete. Destruction is unconditional;
// the caller owns storage unless the low bit is set.
template<class T>
void* destroyFormModelOwner(T* form, unsigned flags) {
    form->T::~T();
    if (flags & 1)
        ::operator delete(form);
    return form;
}

struct WaterModelEntry { void* destroy(unsigned flags); };
struct CardModelEntry { void* destroy(unsigned flags); };
struct MoneyModelEntry { void* destroy(unsigned flags); };
struct StaticModelEntry { void* destroy(unsigned flags); };
struct GrassModelEntry { void* destroy(unsigned flags); };
struct FurnitureModelEntry { void* destroy(unsigned flags); };
struct AnimModelEntry { void* destroy(unsigned flags); };
struct FloraModelEntry { void* destroy(unsigned flags); };
struct FloraActivatorEntry { void* destroy(unsigned flags); };
struct LevCharacterModelEntry { void* destroy(unsigned flags); };
struct LevCreatureModelEntry { void* destroy(unsigned flags); };
struct MiscModelEntry { void* destroy(unsigned flags); };
