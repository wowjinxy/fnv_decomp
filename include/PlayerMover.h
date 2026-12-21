#pragma once

#include "ActorMover.h"
#include "NiPoint3.h"

class BGSLoadFormBuffer;

// pdb: class PlayerMover, size 0xa0, bases: ActorMover, 4 members
class PlayerMover : public ActorMover
{
public:
    ~PlayerMover();

    void* DestroyIfFlagged(unsigned int auFlags) override;
    void SetMoveModePreference(unsigned int auiPreferredMoveMode) override;
    void ClearMoveModePreference(unsigned int auiPreferredMoveMode) override;
    void ForceMoveMode(unsigned int auMode) override;
    void Update(float fdeltaT) override;
    void UpdateTurnTimer(float fdeltaT) override;
    unsigned int GetPreferredMoveMode() override { return GetActorStateFlags(); }
    unsigned int GetMoveMode() override { return GetActorStateFlags(); }
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) override;
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) override;
    void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer) override;
    void Revert(BGSLoadFormBuffer* apLoadGameBuffer) override;

    void UpdatePlayerStatus(unsigned int auMode, bool abSet);
    void SetSideVec(const NiPoint3& arSideVec);
    void ClearMode(unsigned int auMode);
    // The PC also folds unrelated, nonvirtual +0x94 reads into this getter.
    unsigned int GetActorStateFlags();

    NiPoint3 SideVec; // src: XBOX_RETAIL_PDB +0x88 (old: m_kSideVec)
    unsigned int MoveMode; // src: XBOX_RETAIL_PDB +0x94 (old: ByteAndFlagState)
    unsigned int LastTurnDir; // src: XBOX_RETAIL_PDB +0x98 (old: m_uiMode)
    float fMinTurnTime; // src: XBOX_RETAIL_PDB +0x9c (old: m_fValue)
};
