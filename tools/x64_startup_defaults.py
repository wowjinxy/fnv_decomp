"""Resolve the typed lists and default records used by TESDataHandler."""

from functools import lru_cache
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
SHARED = 'src/fallout_shared/'
# MSVC distinguishes class/struct in the decorated names of template arguments.
STRUCTS = {'BGSEncounterZone', 'BGSImpactDataSet', 'BGSMusicType', 'MediaLocationController',
           'TESWaterForm', 'TESWeather', 'TESImageSpace'}


@lru_cache(maxsize=1)
def form_lists():
    header = (ROOT / 'include/TESDataHandler.h').read_text(encoding='latin1')
    fields = re.findall(r'TESDataHandlerStorage::BSSimpleList<(\w+)\*> (\w+)\[1\];', header)
    # The typed list accessors return the address of the matching field, not a
    # pointer stored in it. In the PC image the run spans +008 through +1d0.
    forms = [(kind, field) for kind, field in fields if kind != 'TESFile']
    if len(forms) != 58 or len(dict(forms)) != len(forms):
        raise ValueError('Unexpected TESDataHandler form list layout')
    return forms


def list_implementations():
    result = []
    for kind, _ in form_lists():
        if kind == 'TESWorldSpace':
            continue  # already instantiated for the world loader
        tag = 'struct' if kind in STRUCTS else 'class'
        result.append(f'{tag} {kind};')
        result.append(f'template class BSSimpleList<{kind}*>;')
    return '\n'.join(result)


def list_header(source):
    # Return the actual lists, not a second template from a private namespace.
    start = source.index('#pragma push_macro("FNV64_BSSIMPLELIST_DEFINED")')
    end = source.index('#pragma pop_macro("FNV64_BSSIMPLELIST_DEFINED")', start)
    end = source.index('\n', end)
    source = source[:start] + '#include "BSSimpleList.h"' + source[end:]
    for kind in STRUCTS:
        source = source.replace(f'class {kind};', f'struct {kind};')
    return source.replace('TESDataHandlerStorage::BSSimpleList', 'BSSimpleList')


def default_storage(source):
    # The default record slots live in BSS; reference fields have pointer
    # width. Camera path, editor-ID map and water already have owners.
    header = (ROOT / SHARED / 'tesdatahandler_defaults.h').read_text(encoding='latin1')
    # The typed globals at 011cb298 and 011cb29c are the named default male/female voices.
    slots = re.findall(r'^extern (\w+)\* (DAT_011\w+|g_pLockpickItem|g_pDefaultMaleVoiceType|g_pDefaultFemaleVoiceType);',
                       header, re.M)
    voices = [pair for pair in slots if pair[1] in ('g_pDefaultMaleVoiceType', 'g_pDefaultFemaleVoiceType')]
    if voices != [('BGSVoiceType', 'g_pDefaultMaleVoiceType'), ('BGSVoiceType', 'g_pDefaultFemaleVoiceType')]:
        raise ValueError('Unexpected TESDataHandler default voice types')
    declarations = []
    for kind, name in slots:
        if name in ('DAT_011ca700', 'DAT_011c54c8'):
            continue
        if name != 'DAT_011ca53c':
            declarations.append(f'{kind}* {name} = nullptr;')
        alias = 'xDAT_011ca268' if name == 'g_pLockpickItem' else 'x' + name
        if f'extern void* {alias};' in source:
            source = source.replace(f'extern void* {alias};', '').replace(alias, name)
    if len(declarations) != 32:
        raise ValueError('Incomplete TESDataHandler defaults')
    return source + '\n' + '\n'.join(declarations) + '\n'


def handler(source):
    for kind, field in form_lists():
        if kind in ('TESTopicInfo', 'TESClass'):
            continue  # accessed directly / already defined in bssimplelist.inl
        if kind in ('MediaSet', 'MediaLocationController'):
            source = source.replace(f'return reinterpret_cast<BSSimpleList<{kind}*>*>({field});',
                                    f'return {field};')
            continue
        source += f'\nBSSimpleList<{kind}*>* TESDataHandler::Get{kind}List() {{ return {field}; }}\n'
    source = source.replace('DAT_011c54c8->SetAt(', 'TESForm::RegisterEditorID(')
    source = source.replace('void __cdecl TESTopic_AddTopicToSortedList(int, char*, int);',
        'void __cdecl TESTopic_AddTopicToSortedList(TESTopic*, BSSimpleList<TESTopic*>*, bool);')
    source = source.replace('TESTopic_AddTopicToSortedList((int)pNewTopic, (char*)this + 0x108, 1);',
                            'TESTopic_AddTopicToSortedList(pNewTopic, listTopics, true);')
    source = source.replace('void __cdecl Object_ProcessEntries_0061f360(TESTopicInfo*, void*);',
                            '#include "fnv_native_form_lists.h"')
    source = source.replace('Object_ProcessEntries_0061f360(pNewTopicInfo, (char*)this + 0x110);',
                            'FnvStartup::InsertByAddress(listTopicInfos, pNewTopicInfo);')
    return default_storage(source)


def topics(source):
    source = source.replace('extern DataHandlerEx* g_dataHandler;', '#include "TESDataHandler.h"\nextern TESDataHandler* g_dataHandler;')
    source = source.replace('DAT_011c54c8->SetAt(', 'TESForm::RegisterEditorID(').replace(
        '(TESGlobal*)DAT_0119a43c[i][j].topic', 'DAT_0119a43c[i][j].topic')
    source = source.replace('TESTopic_GetPriority_GetUnk28(apTopic2) - TESTopic_GetPriority_GetUnk28(apTopic1)',
                            'apTopic2->m_fPriority - apTopic1->m_fPriority')
    source = source.replace('fPriorityDiff > DAT_01030f28', 'fPriorityDiff > 0.0001')
    start = source.index('void __cdecl TESTopic_AddTopicToSortedList(TESTopic* apTopic,')
    end = source.index('int __cdecl _stricmp', start)
    return source[:start] + '''#include "fnv_native_form_lists.h"
void __cdecl TESTopic_AddTopicToSortedList(TESTopic* topic, BSSimpleList<TESTopic*>* list, bool priority)
{
    FnvStartup::InsertUnique(list, topic, [priority](TESTopic* incoming, TESTopic* current) {
        return TESTopic_CompareTopics(current, incoming, priority);
    });
}

''' + source[end:]


def effects(source):
    # 011c3400 is one owning BSSimpleList<EffectSetting*>, shared by the
    # default-effect factory, the master reader, post-load init and shutdown.
    source = source.replace('extern "C" EffectSetting* DAT_011c33f4;',
                            'extern "C" { EffectSetting* DAT_011c33f4 = nullptr; }')
    start = source.index('struct G2\n{')
    end = source.index('struct ChangedForm', start)
    source = source[:start] + '''
static BSSimpleList<EffectSetting*> g_011c3400;
void EffectSettingCollection_AddEffect(EffectSetting* effect)
{
    g_011c3400.AddHead(effect);
}

void EffectSettingCollection_InitItems()
{
    for (auto* node = &g_011c3400; node && node->m_item; node = node->m_pkNext)
        node->m_item->InitItem();
}

void EffectSettingCollection_Destroy()
{
    for (auto* node = &g_011c3400; node && node->m_item; node = node->m_pkNext)
        delete node->m_item;
    g_011c3400.RemoveAll();
    DAT_011c33f4 = nullptr;
}

''' + source[end:]
    source = source.replace('(BSSimpleList<EffectSetting*>*)&g_011c3400', '&g_011c3400')
    source = source.replace('mgef->IsFlagSet(0x200000)', 'mgef->data.iFlags & EffectSetting::PLAYER_KNOWS')
    source = source.replace('if (GetFormByID(aiFormID))', 'if (TESForm::GetFormByID(aiFormID))')
    # PC setters write +58, +5c, +64 and +68. Their "owners" in the
    # matching units are unrelated classes sharing identical field offsets.
    start = source.index('    ((LowProcess*)effect)')
    end = source.index('    effect->SetEffectID', start)
    return source[:start] + '''    effect->data.iFlags = aiFlags;
    effect->UpdateEffectName(apEffectName);
    effect->data.m_fBaseCost = afBaseCost;
    effect->SetAssociatedActorValue(aeAssociatedActorVaue);
    effect->data.m_iAssociatedSkill = aiAssociatedSkill;
    effect->data.m_iResistanceActorValue = aiResistVariable;
''' + source[end:]


def record_bodies(source, path):
    if path == 'src/generated/global_object_initializers.cpp':
        return source.replace('GlobalObject_00680890 g_011c3400;', '')
    if path == 'include/original_global_object_initializers.h':
        return source.replace('extern GlobalObject_00680890 g_011c3400;', '')
    if path == SHARED + 'tesfile.cpp':
        start = source.index('struct GlobalObject_00680890;')
        end = source.index('// Retrieves extra data of type 0x8c', start)
        return source[:start] + source[end:]
    if path == SHARED + 'magic/effectsettingcollection.cpp':
        return effects(source)
    if path == SHARED + 'tesobjectweap.cpp':
        return source + '''
void TESObjectWEAP::SetByteAtOffsetF4(int value) { data.eType = static_cast<char>(value); }
'''
    if path == SHARED + 'tesglobal.cpp':
        # The matched constructor here was renamed to avoid the global's
        # deleting destructor at 005a63c0. The actual constructor is 0052b310.
        source = source.replace('#define TESImageSpace TESImageSpace_005a63c0', '')
        source = source.replace('reinterpret_cast<BSFaceGenModelMap*>(pCopy)->HasModels()', 'pCopy->cType')
        source = source.replace('((char)((BSFaceGenModelMap*)this)->HasModels())', 'cType')
        source = source.replace('((char)((BSFaceGenModelMap*)pComp)->HasModels())', 'pComp->cType')
        source = source.replace('if ((apFile->*reinterpret_cast<unsigned int (TESFile::*)()>(&TESFile::GetTESForm))() != 6)',
                                'if (apFile->GetTESForm() != 6)')
        source = source.replace('apFile->GetChunkData((unsigned int*)&fValue);',
                                'apFile->GetChunkData(&fValue, sizeof(fValue));')
        return source + '''
void TESGlobal::SetValue(float value) { fValue = value; }
float TESGlobal::GetValue() { return fValue; }
bool TESGlobal::LoadForm(TESFile* file) { return Load(file); }
char* TESGlobal::GetName() const
{
    static char empty[] = "";
    return cFormEditorID.pString ? cFormEditorID.pString : empty;
}
'''
    if path == SHARED + 'tesimagespace.cpp':
        return source + '''
#include "fnv_native_form_defaults.h"
void TESImageSpace::InitDefaults() { FnvStartup::InitImageSpace(Data); }
void TESImageSpace::InitializeComponent() { ResetFormData(); }
bool TESImageSpace::LoadForm(TESFile* file) { return Load(file); }
void TESImageSpace::SaveForm() { Save(); }
void TESImageSpace::CopyFrom(const TESForm* form) { Copy(const_cast<TESForm*>(form)); }
'''
    if path == 'include/BGSVoiceType.h':
        # The PC constructor and destructor at 005effc0/005f00d0 initialize
        # and destroy the string at +1c. It cannot be a 12-byte union on x64.
        source = source.replace('#include "TESForm.h"', '''#include "TESForm.h"
#if !defined(FNV_LAYOUT_SUPPORT_H) && !defined(FNV64_BSSTRINGT_DEFINED)
#include "BSStringT.h"
#endif''')
        source = source[:source.index('    struct VoiceTypeString')] + source[source.index('    BGSVoiceType();'):]
        source = source.replace('    virtual void ClearData();', '''    char* GetName() const override;
    bool SetEditorID_AtRuntime(const char*) override;''').replace('virtual bool LoadForm2(', 'virtual bool LoadForm(')
        return source[:source.index('    union')] + '''    char Data;
    BSStringT<char> editorID;
};
'''
    if path == SHARED + 'bgsvoicetype.cpp':
        source = source.replace('(apFile->*reinterpret_cast<int (__thiscall TESFile::*)()>(&TESFile::GetTESForm))()',
                                'apFile->GetTESForm()')
        source = source.replace('(BGSVoiceType*)FUN_00ec43fb(apCopy, 0, &DAT_01183028, &DAT_01186318, 0)',
                                'dynamic_cast<BGSVoiceType*>(apCopy)')
        return source + '''
BGSVoiceType::BGSVoiceType() : Data(0) { SetFormType(static_cast<ENUM_FORM_ID>(0x5d)); }
bool BGSVoiceType::LoadForm(TESFile* file) { return Load(file); }
void BGSVoiceType::SaveForm() { Save_005f0140(); }
void BGSVoiceType::CopyFrom(const TESForm* other) { Copy_005f02a0(const_cast<TESForm*>(other)); }
bool BGSVoiceType::Compare(TESForm* other) { return Compare_005f02f0(other); }
char* BGSVoiceType::GetName() const
{
    static char empty[] = "";
    return editorID.pString ? editorID.pString : empty;
}
bool BGSVoiceType::SetEditorID_AtRuntime(const char* id)
{
    editorID.Set(id, 0);
    return true;
}
'''
    if path == SHARED + 'tesobjectacti.cpp':
        # ACTI vtable 01029d5c slot 80 uses the folded +80 getter at
        # 004fb070. The matching unit names it for a different owner.
        return source + '''
TESWaterForm* TESObjectACTI::GetAssociatedWaterForm() const { return m_pWaterForm; }
'''
    if path == SHARED + 'tesfaction.cpp':
        return source.replace('int FactionAccess::AddRank()', 'int TESFaction::InitializeFaction()') + '''
BSSimpleList<FactionRankPresentation*>* TESFaction::GetRankDataList() { return &m_rankDataList; }
'''
    return source
