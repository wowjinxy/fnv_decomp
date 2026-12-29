"""Split the 008D7DC0 folded setter by the type that owns offset 34."""
from x86_doors import block, edit, SHARED


def field_owners(s, path):
    if path == 'include/TES.h':
        return edit(s, '    void SetDawnSound(TESSound*);\n', '')
    if path == SHARED + 'tesdatahandler.cpp':
        # 00463113 is outside the conditional worldspace reset at 00463106.
        return edit(s, 'g_TES->SetDawnSound(0);', 'g_TES->SetInterior(nullptr);')
    if path == SHARED + 'tes.cpp':
        s = edit(s, '    void FUN_008d7dc0(ReloadScene*);\n', '')
        s = edit(s, '    void FUN_008d7dc0(int);\n', '', 2)
        s = edit(s, 'FUN_008d7dc0(destination);',
                 'reinterpret_cast<TES*>(this)->SetInterior(reinterpret_cast<TESObjectCELL*>(destination));')
        s = edit(s, 'FUN_008d7dc0(0);', 'reinterpret_cast<TES*>(this)->SetInterior(nullptr);')
        return s + '''
static_assert(offsetof(TES, pInteriorCell) == 0x34);
void TES::SetInterior(TESObjectCELL* cell)
{
    pInteriorCell = cell;
}
'''
    if path == 'include/EnchantmentItem.h':
        return edit(s, '    virtual ~EnchantmentItem();', '''    virtual ~EnchantmentItem();
    bool IsMagicItemEqual(MagicItem*) override;
    void CopyMagicItemData(MagicItem*) override;''')
    if path == SHARED + 'magic/enchantmentitem.cpp':
        s = block(s, 'struct EP_008c48d0\n{\n    MagicItem* GetEntryPoint();',
                  'namespace fnv_004094a0 {', '#include "fnv_win32_enchantment_data.inl"\n\n')
        start = s.index('struct EnchantmentComparison : PrimaryBase, MagicItem\n')
        end = s.index('\n}', s.index('bool EnchantmentComparison::IsMagicItemEqual(', start))
        return s[:start] + s[end + 2:]
    if path == 'include/BGSCameraPath.h':
        return edit(s, '    void RemoveChild(BGSCameraPath* apChild);', '''    unsigned GetIndexForChild(BGSCameraPath*);
    void RemoveChildAtIndex(unsigned);
    void RemoveChild(BGSCameraPath* apChild);''')
    if path == 'src/staging/blk_00580000_od.cpp':
        return block(s, 'struct FUN_0058b680_Class\n', 'class BGSCameraPath;\n\nnamespace fnv_0058b770',
                     '#include "BGSCameraPath.h"\n#include "fnv_win32_camera_children.inl"\n\n')
    if path == SHARED + 'bgsacousticspace.cpp':
        s = edit(s, 'SetDawnSound(reinterpret_cast<TESSound*>(((BGSCameraPath*)pcopy)->GetPrevPath()));',
                 'SetDawnSound(pcopy->pDawnSound);')
        s = edit(s, 'SetNoonSound(reinterpret_cast<TESSound*>(((TESTopicInfo*)pcopy)->GetConversationData()));',
                 'SetNoonSound(pcopy->pNoonSound);')
        return s + '''
static_assert(offsetof(BGSAcousticSpace, pDawnSound) == 0x34);
static_assert(offsetof(BGSAcousticSpace, pNoonSound) == 0x38);
void BGSAcousticSpace::SetDawnSound(TESSound* sound)
{
    pDawnSound = sound;
}

void BGSAcousticSpace::SetNoonSound(TESSound* sound)
{
    pNoonSound = sound;
}
'''
    if path != SHARED + 'bgscamerapath.cpp':
        return s
    s = block(s, 'class DataHandlerStub\n', '// @fnv 0x0058a450',
              '#include "TESDataHandler.h"\nextern TESDataHandler* g_dataHandler;\n\n')
    s = edit(s, 'g_dataHandler->IsLoading()', 'g_dataHandler->TESDataHandler_GetClearingData()')
    s = edit(s, '((BGSAcousticSpace*)this)->SetDawnSound((TESSound*)locals.previous);',
             'pPrevPath = locals.previous;')
    s = edit(s, 'pNextPath->SetPrevPathStub(GetPrevPathStub());', 'pNextPath->pPrevPath = GetPrevPath();')
    s = edit(s, '((NiTLargeArray<TESTopicInfo*, NiTMallocInterface<TESTopicInfo*> >*)pArray)->RemoveAt(uiPathIndex);',
             'pArray->RemoveAt(uiPathIndex);')
    s = edit(s, 'pChildPath->SetParentStub(0);', 'pChildPath->AssignParentPath(nullptr);')
    s = edit(s, 'pClone_->SetParentPath(pParent3);', 'pClone_->AssignParentPath(pParent3);')
    return edit(s, 'pClone_->SetPrevPathForm(pPrev);', 'pClone_->pPrevPath = pPrev;')
