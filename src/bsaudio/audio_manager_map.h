#pragma once

#include "../bscore/bs_uint_pointer_map.h"

class NiAVObject;
template <class T> class NiPointer;

// Win32 010A3348 / 010A3328 / 010A3308. Same three read slots as
// BSUIntPointerMap, followed by the four policies below. Only the last
// instance takes an owning NiPointer by value in the SetValue slot.
template<class T> class BSAudioMap : public BSUIntPointerMap
{
public:
    BSAudioMap();
    BSAudioMap(const BSAudioMap&) = delete;
    BSAudioMap& operator=(const BSAudioMap&) = delete;
    ~BSAudioMap() override;

    virtual void SetValue(Entry* item, unsigned key, T value);
    virtual void ClearValue(Entry*) {} // 00AA4A50
    virtual Entry* NewItem();
    virtual void DeleteItem(Entry* item);

    void SetAt(unsigned key, T value);
    bool RemoveAt(unsigned key);
    void RemoveAll();
    using BSUIntPointerMap::GetNext;
    bool GetAt(unsigned key, T& value) const;
    Entry* GetFirst() const { return GetFirstPos(); }
    void GetNext(Entry*& pos, unsigned& key, T& value) const;
};

struct AudioSoundInfo;
class BSGameSound;
using AudioSoundMap = BSAudioMap<BSGameSound*>;
using AudioStateMap = BSAudioMap<AudioSoundInfo*>;
using AudioRefMap = BSAudioMap<NiPointer<NiAVObject>>;
