#pragma once
#include "NiNode.h"
#include "NiTListItem.h"
#include <cstddef>

// Only the accessed prefix of BSMasterParticleSystem, not its allocation size.
struct MasterParticleFields : NiNode {
    using Cell = NiTListItem<NiAVObject*>;
    Cell* head;
    Cell* tail;
    unsigned sizeOfList;
    unsigned short activeCount;
    unsigned short maxCount;
    unsigned short addonIndex;
    unsigned char unknownBE[2];
    Cell* cursor;
    unsigned id;
    unsigned index;
    unsigned char unknownCC[4];
    unsigned char** systems;
    unsigned short maxSize;
    unsigned short size;

    NiAVObject* NextEmitter();
};
static_assert(offsetof(MasterParticleFields::Cell, m_pkNext) == 0);
static_assert(offsetof(MasterParticleFields::Cell, m_element) == 8);
static_assert(offsetof(MasterParticleFields, head) == 0xac);
static_assert(offsetof(MasterParticleFields, activeCount) == 0xb8);
static_assert(offsetof(MasterParticleFields, addonIndex) == 0xbc);
static_assert(offsetof(MasterParticleFields, cursor) == 0xc0);
static_assert(offsetof(MasterParticleFields, id) == 0xc4);
static_assert(offsetof(MasterParticleFields, index) == 0xc8);
static_assert(offsetof(MasterParticleFields, systems) == 0xd0);
static_assert(offsetof(MasterParticleFields, size) == 0xd6);
