#pragma once

#include "TESBoundObject.h"
#include "BSTextureSet.h"
#include "TESTexture.h"

class BSFileEntry;
class BSShaderTextureSet;
class DecalData;
class QueuedFile;



// pdb: class BGSTextureSet, size 0xb0 (here 0xa0), bases: TESBoundObject, BSTextureSet, 4 members
class BGSTextureSet : public TESBoundObject, public BSTextureSet
{
public:
    BGSTextureSet();
    virtual ~BGSTextureSet();

    virtual bool LoadForm(TESFile* apFile);
    virtual void ClearData();
    const char* GetTexture(BSShaderProperty::TextureTypeEnum textureType) override;
    void GetTexture(BSShaderProperty::TextureTypeEnum textureType, NiPointer<NiTexture>& texture) override;
    void SetTexture(BSShaderProperty::TextureTypeEnum textureType, const char* textureName) override;

    void ResetFormData();
    void QueueTextureSet(int aePriority, QueuedFile* apParent, bool abNoSpecular);
    void LoadTextures(int aePriority, void* apQueuedFile, bool abLoad);
    void SetHasSpecular(bool hasSpecular);
    BSShaderTextureSet* BuildShaderTextureSet();

    static void operator delete(void*, size_t);
    static BGSTextureSet* GetEmptyTextureSet();
    static void CreateNullTextureSet();
    static BGSTextureSet* s_pNullTextureSet;

    // Exe ctor/dtor 0x0048e270/0x0048e2e0: six ordinary 12-byte TESTexture slots.
    TESTexture pTextures[6];
    DecalData* m_pDecalData;
    unsigned short iFlags;
    unsigned char layoutPadding86[2];
    BSFileEntry* m_ppTextureFileEntries[6];
};
