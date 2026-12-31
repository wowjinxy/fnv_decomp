#pragma once

class BGSLoadGameBuffer;

// The game uses 0084C270 for both partial and full global reset. 0084C2A0
// owns the temporary buffer; 0084C330 handles a single data type.
class BGSSaveLoadGlobalData
{
public:
    static void LoadGameData(BGSLoadGameBuffer*);
    static void FreeChangeData();
    static void UnloadGameData();
    static bool FinishLoadGlobalDataRange(unsigned int, BGSLoadGameBuffer*);
    static void LoadEffects(BGSLoadGameBuffer*);
    static bool RevertGlobalDataRange(unsigned int, BGSLoadGameBuffer*, bool);
    static bool LoadGlobalData(unsigned int, BGSLoadGameBuffer*);
    static bool LoadGlobalDataType(unsigned int, BGSLoadGameBuffer*);
    static void RevertGlobalData(unsigned char flags);
};

void BGSSaveLoadGlobalData_RevertGlobalDataRange(unsigned first, unsigned end, unsigned char flags);
