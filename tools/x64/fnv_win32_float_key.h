#pragma once
// Shared prefix of the float key records used by A26B40.

class NiFloatKey
{
  public:
    enum KeyType
    {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY
    };

    float GetTime() const
    {
        return m_fTime;
    }
    float GetValue() const
    {
        return m_fValue;
    }

    NiFloatKey* GetKeyPointerByIndex(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return (NiFloatKey*)((char*)this + uiIndex * ucKeySize);
    }

    static float InterpolatePosition(float fTime, NiFloatKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                                     unsigned int& uiLastIdx, unsigned char ucSize);
    static float GetValueAtTime(float fTime, NiFloatKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                                unsigned char ucSize);

    float m_fTime;
    float m_fValue;
};
static_assert(sizeof(NiFloatKey) == 8);
