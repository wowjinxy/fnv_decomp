// src/fallout/misc/saveload/bgssavegamebuffer.cpp - unit created 2026-10-16 from the whole-binary attribution (360 source path: d:/_fallout3/platforms/common/code/fallout/misc/saveload/bgssavegamebuffer.cpp).
// Functions are listed by their @fnv annotations; compile flags inferred from the PC code.

#include "../../../../include/BGSSaveFormBuffer.h"
#include "../../../../include/BGSSaveGameBuffer.h"
#include "../../../../include/BGSSaveLoadManager.h"
#include "../../../../include/NiQuaternion.h"
#include "../../../../include/TESForm.h"
#include "../../../../include/TESObjectREFR.h"
#include "../../../../include/FalloutRadio.h"
#include "../../../../include/DialogueResponse.h"
#include "../../../../include/TESIdleForm.h"
#include "../../../../include/TESSound.h"
#include "BGSNumericIDIndex.h"
#include "../../../../include/NiMatrix3.h"
#include "../../../../include/MemoryManager.h"
#include "bgssaveloadfile_types_BGSSaveLoadFile.h"
#include <cstring>
#include <new>

// All three base vtable entries share the PC null-return routine (0x00acbb70).
TESForm* BGSSaveGameBuffer::GetForm() { return nullptr; }
TESObjectREFR* BGSSaveGameBuffer::GetReference() { return nullptr; }
Actor* BGSSaveGameBuffer::GetActor() { return nullptr; }

struct FUN_0043aa40_shell
{
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    void __thiscall SaveFields_0043aa40(BGSSaveFormBuffer* apBuffer);
};

// Writes three ranges of this object (offsets 4, 0x10, 0x1c) and the form at m_00 into the save buffer.
// @fnv 0x0043aa40
// src: GUESS 0x0043aa40 (confidence: medium)
// pdb: DoorTeleportData::SaveGame | TeleportData.obj | debug, object-file gap fill, medium
// pdb params: apSaveGameBuffer
void FUN_0043aa40_shell::SaveFields_0043aa40(BGSSaveFormBuffer* apBuffer)
{
    apBuffer->SaveData((void*)((char*)this + 4), 0xc, 0);
    apBuffer->SaveData((void*)((char*)this + 0x10), 0xc, 0);
    apBuffer->SaveData((void*)((char*)this + 0x1c), 1, 0);
    apBuffer->SerializeFormData((void*)this->m_00, 0);
}

extern BGSSaveLoadManager* DAT_011de134;

// @fnv 0x00865c80
// pdb: BGSSaveGameBuffer::Save | BGSSaveGameBuffer.obj | debug, call graph, medium
// pdb params: apFile, aiSize
void BGSSaveGameBuffer::Save(SaveLoadFile* file, unsigned int size)
{
    const bool simulated = DAT_011de134->bSimulatedMode;
    if (size && (simulated || pBuffer))
        file->Write(simulated ? nullptr : pBuffer, size);
}

void __cdecl SaveGameWarning(const char* fmt, ...);

// @fnv 0x00865f60
// src: XBOX_PDB 0x00865f60
// pdb: BGSSaveGameBuffer::SaveVariableSizedValue | BGSSaveGameBuffer.obj | retail, call graph, high
// pdb params: aiVariableValue
// pdb locals: cvalue, svalue, ivalue
void BGSSaveGameBuffer::SaveVariableSizedValue(unsigned int aiVariableValue)
{
    unsigned char cvalue3;
    unsigned short svalue9;
    unsigned int ivalue;

    if (aiVariableValue < 0x40)
    {
        cvalue3 = (unsigned char)(aiVariableValue << 2);
        WriteAtOffset(&cvalue3, 1, 0);
    }
    else if (aiVariableValue < 0x4000)
    {
        svalue9 = (unsigned short)((aiVariableValue << 2) | 1);
        WriteAtOffset(&svalue9, 2, 0);
    }
    else if (aiVariableValue < 0x40000000)
    {
        ivalue = (aiVariableValue << 2) | 2;
        WriteAtOffset(&ivalue, 4, 0);
    }
    else
    {
        SaveGameWarning("SAVELOAD: Variable-sized value %08X is too large to be stored.", aiVariableValue);
    }
}

// Each byte has its own stream delimiter; neither sound handle is persisted.
// @fnv 0x00835f10
// src: COMMUNITY 0x00835f10
// pdb: FalloutRadio::FORadioReceiver::SaveGame | FalloutRadio.obj | debug, object-file gap fill, medium
// pdb params: apSaveGameBuffer
void FalloutRadio::RadioReceiver::SaveGame(BGSSaveGameBuffer* apBuffer)
{
    apBuffer->SerializeFormData(form, 0u);
    apBuffer->SaveData(&active, 1u, 0u);
    apBuffer->SaveData(&playing, 1u, 0u);
    apBuffer->SaveData(&unk1e, 1u, 0u);
    apBuffer->SaveData(&changed, 1u, 0u);
}

struct FUN_009f3850_shell
{
    void* m_00;
    int m_04;
    int m_08;
    int m_0c;
    void __thiscall SandBoxChoiceListItem_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// @fnv 0x009f3850
// src: XBOX_PDB 0x009f3850
// pdb: SandBoxChoiceListItem::SaveGame | SandBoxPackage.obj | debug, upstream name already matches, high
// pdb params: apSaveGameBuffer
void __thiscall FUN_009f3850_shell::SandBoxChoiceListItem_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveData(&m_04, 4, 0);
    apSaveGameBuffer->SaveData(&m_08, 4, 0);
    apSaveGameBuffer->SaveData(&m_0c, 4, 0);
    apSaveGameBuffer->SerializeFormData(m_00, 0);
}

struct FUN_006e2350_shell
{
    void __thiscall SaveState_006e2350(BGSSaveFormBuffer* apBuffer);
};

// @fnv 0x006e2350
// src: GUESS 0x006e2350 (confidence: medium)
// pdb: PathingNode::SaveGame | PathingNode.obj | retail, object-file run extension, low
// pdb params: apSaveGameBuffer
void __thiscall FUN_006e2350_shell::SaveState_006e2350(BGSSaveFormBuffer* apBuffer)
{
    apBuffer->SaveData(this, 4, 0);
    apBuffer->SaveData((char*)this + 0x2c, 12, 0);
    apBuffer->SerializeFormData(*(void**)((char*)this + 0x38), 0);
    ((void(__thiscall*)(void*, BGSSaveFormBuffer*))(*(void***)(*(void***)((char*)this + 4))))((char*)this + 4,
                                                                                              apBuffer);
}

struct FUN_006f50b0_shell
{
    int m_00;
    int m_04;
    void __thiscall VirtualPathingNode_Save(BGSSaveFormBuffer* apBuffer);
};

// Saves 4 bytes of this object, saves the pointer at offset 0x2c, then calls the virtual save on the sub-object at offset 4.
// @fnv 0x006f50b0
// src: COMMUNITY 0x006f50b0
// pdb: VirtualPathingNode::SaveGame | VirtualPathingNode.obj | retail, object-file run extension, low
// pdb params: apSaveGameBuffer
void __thiscall FUN_006f50b0_shell::VirtualPathingNode_Save(BGSSaveFormBuffer* apBuffer)
{
    apBuffer->SaveData(this, 4, 0);
    apBuffer->SerializeFormData(*(void**)((char*)this + 0x2c), 0);
    ((void(__thiscall*)(FUN_006f50b0_shell*, BGSSaveFormBuffer*))(*(void**)(*(void**)((char*)this + 4))))(
        (FUN_006f50b0_shell*)((char*)this + 4), apBuffer);
}

struct Flt
{
    operator unsigned int();
};

// @fnv 0x0083d690
void DialogueResponse::SaveGame(BGSSaveGameBuffer* buffer)
{
    buffer->SaveString(cText.String(), 0);
    buffer->SaveString(cVoice.String(), 0);
    buffer->SaveData(static_cast<void*>(&eEmotion), 4u, 0u);
    buffer->SaveData(static_cast<void*>(&uiEmotion), 4u, 0u);
    buffer->SaveData(&bUseEmotion, 1u, 0u);
    buffer->SerializeFormData(pSpeakerIdle, 0u);
    buffer->SerializeFormData(pListenIdle, 0u);
    buffer->SerializeFormData(pVoiceSound, 0u);
}

struct FUN_00857bd0
{
    void __thiscall Init(unsigned int);
};
struct FUN_008579b0_shell
{
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    void __thiscall TESSaveLoadGame_SaveGameDataOLD(void* apData, unsigned int aiSize);
};
// Copies a2 bytes from a1 into the buffer at this+0x14, then calls Init with a2.
// @fnv 0x008579b0
// src: XBOX_PDB 0x008579b0
// pdb: TESSaveLoadGame::SaveGameDataOLD | TESSaveLoadGame.obj | retail, upstream name already matches, high
// pdb params: apData, aiSize
void __thiscall FUN_008579b0_shell::TESSaveLoadGame_SaveGameDataOLD(void* apData, unsigned int aiSize)
{
    std::memmove(*(void**)((char*)this + 0x14), apData, aiSize);
    ((FUN_00857bd0*)this)->Init(aiSize);
}

// Appends at the current position. Direct writes omit the debug separator.
// @fnv 0x00865570
// pdb: BGSSaveGameBuffer::SaveDataToBuffer | BGSLoadGameSubBuffer.obj | debug, call graph, medium
// pdb params: apData, aiSize, abDirectSave
void BGSSaveGameBuffer::WriteAtOffset(void* data, unsigned int size, unsigned int directSave)
{
    SaveData(data, size, iBufferPosition, directSave);
}

// Restores the base vtable and deallocates pBuffer.
// @fnv 0x00865c10
// pdb: BGSSaveGameBuffer::~BGSSaveGameBuffer | BGSSaveGameBuffer.obj | debug, upstream name already matches, high
BGSSaveGameBuffer::~BGSSaveGameBuffer()
{
    MemoryManager::Instance().Deallocate(pBuffer);
}

// @fnv 0x00865c40
// pdb: BGSSaveGameBuffer::Save | BGSSaveGameBuffer.obj | retail, upstream name already matches, high
// pdb params: apFile
void BGSSaveGameBuffer::Save(SaveLoadFile* apFile)
{
    WriteSaveBytes(apFile, &iBufferPosition, sizeof(iBufferPosition));
    Save(apFile, iBufferPosition);
}

void BGSSaveGameBuffer::FUN_00865c40(void* file)
{
    Save(static_cast<SaveLoadFile*>(file));
}

// @fnv 0x00865db0
// pdb: BGSSaveGameBuffer::SaveFormID | BGSSaveGameBuffer.obj | retail, call graph, high
// pdb params: aiFormID, aiUnusuedMetaDataArg
// pdb locals: formIDIndex
void BGSSaveGameBuffer::SerializeFormData(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg)
{
    BGSNumericIDIndex index;
    index.SetNumericID(aiFormID);
    WriteAtOffset(&index, sizeof(index), 0);
}

// @fnv 0x00865df0
// pdb: BGSSaveGameBuffer::SaveFormID | BGSSaveGameBuffer.obj | retail, call graph, high
// pdb params: aiFormID, aiUnusuedMetaDataArg
// pdb locals: formIDIndex
void BGSSaveGameBuffer::SerializeFormData(TESForm* apForm, unsigned aiUnusuedMetaDataArg)
{
    unsigned int formID = apForm ? apForm->GetFormID() : 0;
    BGSNumericIDIndex index;
    index.SetNumericID(formID);
    WriteAtOffset(&index, sizeof(index), 0);
}

void BGSSaveGameBuffer::SaveData(void* data, int size, int flags)
{
    if (size < 0)
        return;
    SaveData(data, static_cast<unsigned int>(size), static_cast<unsigned int>(flags));
}

// @fnv 0x00865e50
void BGSSaveGameBuffer::SaveData(void* data, unsigned int size, unsigned int /*unusedMetadata*/)
{
    WriteAtOffset(data, size, 0);
}

// Builds a NiQuaternion from aMatrix and writes its 16 bytes into the save buffer.
// @fnv 0x00865ee0
// pdb: BGSSaveGameBuffer::SaveData | BGSSaveGameBuffer.obj | debug, object-file run extension, low
// pdb params: apData, aiSize, aiUnusuedMetaDataArg
// pdb locals: quat, apSaveGameBuffer
void BGSSaveGameBuffer::SaveData(NiMatrix3* aMatrix, unsigned int aiUnused1, unsigned int aiUnused2)
{
    NiQuaternion quat;
    BGSSaveFormBuffer* pkBuffer;
    quat.FromRotationMatrix(*aMatrix);
    pkBuffer = (BGSSaveFormBuffer*)this;
    pkBuffer->SaveData(&quat, 16, 0);
}

// Appends a single '#' character at iBufferPosition and returns the previous position.
// @fnv 0x00865f20
// src: XBOX_PDB 0x00865f20
// pdb: BGSSaveGameBuffer::StartVariableSizedValue | BGSSaveGameBuffer.obj | retail, upstream name already matches, high
// pdb locals: cvalue, iposition
unsigned int BGSSaveGameBuffer::StartVariableSizedValue()
{
    char cvalue;
    unsigned int iposition;
    iposition = iBufferPosition;
    cvalue = 0x23;
    SaveData(&cvalue, 1, iBufferPosition, 0);
    return iposition;
}

struct FUN_0083fb10_shell
{
    void __thiscall MenuTopic_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// @fnv 0x0083fb10
// src: XBOX_DEBUG_PDB 0x0083fb10
// pdb: MenuTopic::SaveGame | MenuTopic.obj | debug, call graph, high
// pdb params: apSaveGameBuffer
void __thiscall FUN_0083fb10_shell::MenuTopic_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveString((const char*)(unsigned int)*(Flt*)this, 0);
    apSaveGameBuffer->SaveData((char*)this + 8, 1, 0);
    apSaveGameBuffer->SaveData((char*)this + 0x24, 1, 0);
    apSaveGameBuffer->SaveData((char*)this + 0x25, 1, 0);
    apSaveGameBuffer->SaveData((char*)this + 9, 1, 0);
    apSaveGameBuffer->SaveData((char*)this + 0xa, 1, 0);
    apSaveGameBuffer->SerializeFormData(*(void**)((char*)this + 0x14), 0);
    apSaveGameBuffer->SerializeFormData(*(void**)((char*)this + 0x28), 0);
    apSaveGameBuffer->SerializeFormData(*(void**)((char*)this + 0x1c), 0);
    apSaveGameBuffer->SerializeFormData(*(void**)((char*)this + 0x18), 0);
}

// Writes a string to the save buffer: computes its length, writes the 2-byte length, then the string bytes if non-empty.
// @fnv 0x00865e70
// src: XBOX_RETAIL_PDB 0x00865e70
// pdb: BGSSaveGameBuffer::SaveString | BGSSaveGameBuffer.obj | retail, call graph, high
// pdb params: apString, aiUnusuedMetaDataArg
// pdb locals: stempLength, slength
void BGSSaveGameBuffer::SaveString(const char* apString, int aiUnusuedMetaDataArg)
{
    unsigned short usLength = apString ? static_cast<unsigned short>(std::strlen(apString)) : 0;
    unsigned short usSavedLength = usLength;
    WriteAtOffset(&usLength, 2, 0);
    if (usSavedLength)
        WriteAtOffset((void*)apString, usSavedLength, 0);
}

// @fnv 0x00865ff0
// src: XBOX_PDB 0x00865ff0
// pdb: BGSSaveGameBuffer::SaveVariableSizedValue | BGSSaveGameBuffer.obj | retail, call graph, high
// pdb params: aiVariableValue
// pdb locals: cvalue, svalue, ivalue
void BGSSaveGameBuffer::SaveVariableSizedValue_00865ff0(unsigned int aiVariableValue, unsigned int aiPosition)
{
    if (aiVariableValue < 0x40)
    {
        char value8 = static_cast<char>(aiVariableValue << 2);
        this->SaveData(&value8, 1, aiPosition, 0);
    }
    else if (aiVariableValue < 0x4000)
    {
        this->ShiftBuffer(aiPosition, 1);
        unsigned short value16 = static_cast<unsigned short>((aiVariableValue << 2) | 1);
        this->SaveData(reinterpret_cast<char*>(&value16), 2, aiPosition, 0);
    }
    else if (aiVariableValue < 0x40000000)
    {
        this->ShiftBuffer(aiPosition, 3);
        unsigned int value32 = (aiVariableValue << 2) | 2;
        this->SaveData(reinterpret_cast<char*>(&value32), 4, aiPosition, 0);
    }
    else
    {
        SaveGameWarning("SAVELOAD: Variable-sized value %08X is too large to be stored.", aiVariableValue);
    }
}

// @fnv 0x00847dd0
// src: XBOX_DEBUG_PDB 0x00847dd0
// pdb: BGSSaveFormBuffer::~BGSSaveFormBuffer | BGSSaveLoadGame.obj | debug, call graph, high
BGSSaveFormBuffer::~BGSSaveFormBuffer()
{
    // The base destructor owns the allocation.
}

// Grows the buffer to fit the data and optional terminator, then updates its position and debug overhead.
// @fnv 0x00865ce0
// pdb: BGSSaveGameBuffer::SaveData | BGSSaveGameBuffer.obj | retail, upstream name already matches, medium
// pdb note: debug build links it to BGSSaveGameBuffer::SaveDataToBuffer
void BGSSaveGameBuffer::SaveData(void* source, unsigned int length, unsigned int position, unsigned int directSave)
{
    const bool separator = static_cast<unsigned char>(directSave) == 0;
    const unsigned long long end = static_cast<unsigned long long>(position) + length + separator;
    if (end > 0xffffffffu)
        throw std::bad_alloc();
    while (end > iBufferSize)
        ExpandBuffer();

    if (!DAT_011de134->bSimulatedMode)
    {
        if (length)
            std::memmove(pBuffer + position, source, length);
        if (separator)
            pBuffer[position + length] = 0x7c;
    }

    if (separator && position == iBufferPosition)
        ++iDebugOverhead;
    if (end > iBufferPosition)
        iBufferPosition = static_cast<unsigned int>(end);
}

// Interface dispatch: when owned by a menu item, refresh it directly; otherwise refresh the item its owner reports.

class F54C0Item;

class F54C0Interface
{
  public:
    virtual void Unk00();
    virtual F54C0Item* GetItem();
    virtual void Unk08();
    virtual bool IsItem();

    void RefreshItem();
};

class F54C0ItemBase
{
  public:
    virtual ~F54C0ItemBase();
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
};

class F54C0Item : public F54C0ItemBase, public F54C0Interface
{
  public:
    void Refresh();
};

class F54C0OwnerBase
{
  public:
    virtual ~F54C0OwnerBase();
    int unk04;
    int unk08;
};

class F54C0Owner : public F54C0OwnerBase, public F54C0Interface
{
};

// If this is an item, refreshes it directly; otherwise gets the owner's item and refreshes that.
// @fnv 0x008254c0
// pdb: MagicTarget::GetMagicTargetFormID | MagicTarget.obj | retail, call graph, high
// pdb locals: pnonactorTarget, pactor
void F54C0Interface::RefreshItem()
{
    F54C0Owner* pkOwner;
    F54C0Item* pkItem;

    if (IsItem())
    {
        pkItem = static_cast<F54C0Item*>(this);
        pkItem->Refresh();
    }
    else
    {
        pkOwner = static_cast<F54C0Owner*>(this);
        pkOwner->GetItem()->Refresh();
    }
}
