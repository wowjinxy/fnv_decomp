#pragma once
#include "TESObjectLIGH.h"

struct LightRecordAccess : TESObjectLIGH
{
    void TESForm_LoadData(TESFile*, void*, unsigned short);
    LightSourceData* GetLightData();
    unsigned short GetSize(unsigned int flags);
    void MarkChanged(unsigned int flags);
    void MarkUnchanged(unsigned int aiFlags, unsigned int aiCurrentFlags);
    void SaveChanged(unsigned int apSaveGameBuffer);
    void LoadLightGame(BGSLoadFormBuffer* apLoadGameBuffer);
    void* DestroyIfFlagged(unsigned int flags);
    void CopyFromLight(TESForm* form);
    void SaveLight();
    bool LoadLight(TESFile* apFile);
    bool CompareLight(TESForm* apCompare);
    void SetLightFlag(bool value);
    TESSound* GetSound();
    void SetFadeAmount(float value);
};
struct LightValueEntry {
    unsigned short SaveSize(unsigned);
    void Save(unsigned);
    void Load(unsigned, unsigned);
};
struct LightModelEntry {
    void* Destroy(unsigned);
};
