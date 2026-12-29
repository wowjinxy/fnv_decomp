#pragma once
#include "NiTMap.h"
#include "NiTStringTemplateMap.h"

template <class V> class NiTStringMap : public NiTStringTemplateMap<NiTMap<const char*, V>, V>
{
  public:
    NiTStringMap(unsigned int hashSize, bool copyStrings);
};

template <class V> class BSTCaseInsensitiveStringMap : public NiTStringMap<V>
{
  public:
    BSTCaseInsensitiveStringMap(unsigned int hashSize, bool copyStrings);
    virtual unsigned int KeyToHashIndex(const char* key) const;
    virtual bool IsKeysEqual(const char* first, const char* second) const;
};
