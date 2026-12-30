#pragma once
#include <cstddef>

struct BGSLoadFormBuffer;
struct BGSSaveFormBuffer;

class ActorValueUtility_gameplayformulas
{
public:
    static int __cdecl GamePlayFormulas_GetRequiredExperiencePoints(int);
};

struct PlayerProgressionData
{
    PlayerProgressionData();
    void Initialize();
    bool CheckCanLevelUp(int);
    void SaveGame(BGSSaveFormBuffer*);
    void LoadGame(BGSLoadFormBuffer*);
    void Revert(BGSLoadFormBuffer*);
    bool m_bFirstProgressionFlag;
    char _pad_1[3];
    int m_iProgressionValue;
    bool m_bSecondProgressionFlag;
    char _pad_9[3];
};

// The existing PlayerCharacter accessor returns the single pointer slot at
// +878, not the pointed-to data. Only construction allocates that data.
class PlayerBase
{
public:
    PlayerProgressionData* data;
    void AllocateData();
    void DeleteData();
    void CharacterProgression_InitializeData();
};

static_assert(sizeof(PlayerBase) == 4 && offsetof(PlayerBase, data) == 0);
static_assert(sizeof(PlayerProgressionData) == 12 &&
              offsetof(PlayerProgressionData, m_bFirstProgressionFlag) == 0 &&
              offsetof(PlayerProgressionData, m_iProgressionValue) == 4 &&
              offsetof(PlayerProgressionData, m_bSecondProgressionFlag) == 8);
