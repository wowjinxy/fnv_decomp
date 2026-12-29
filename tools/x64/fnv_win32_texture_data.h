#pragma once
#include "NiExtraData.h"
#include "BSSimpleArray.h"

class NiAVObject;
using TextureObjectArray = BSSimpleArray<NiAVObject*, 1024>;
template<> TextureObjectArray::BSSimpleArray();
template<> TextureObjectArray::~BSSimpleArray();
template<> NiAVObject** TextureObjectArray::_Allocate(unsigned);
template<> void TextureObjectArray::_Deallocate(NiAVObject**);
template<> NiAVObject** TextureObjectArray::_Reallocate(NiAVObject**, unsigned);

struct BSTextureData : NiExtraData {
    TextureObjectArray pObjects;
    BSTextureData();
    ~BSTextureData() override;
};
static_assert(offsetof(BSTextureData, pObjects) == 0x0c);
static_assert(sizeof(BSTextureData) == 0x1c);
static_assert(sizeof(TextureObjectArray) == 16 && offsetof(TextureObjectArray, pBuffer) == 4);
static_assert(offsetof(TextureObjectArray, iSize) == 8 && offsetof(TextureObjectArray, SimpleArrayStorage) == 12);
