"""Restore Win32's 011C95C8 owner and its eight embedded reference maps."""
from x86_doors import block, edit

OWNER = 'src/staging/blk_00520000_od.cpp'
MAPS = 'src/fallout_shared/bgsloadedreferencecollection.cpp'
CELL = 'src/fallout_shared/tesobjectcell.cpp'
LEVEL = 'src/fallout/misc/memorylevelmanager.cpp'
API = 'include/BGSLoadedReferenceCollection.h'
BUCKET = 'include/LoadedReferenceMap.h'
STORAGE = 'include/NiTMapStorage.inl'

MEMBERS = '''    BGSLoadedReferenceCollection();
    ~BGSLoadedReferenceCollection();
    static void* operator new(size_t) noexcept;
    static void operator delete(void*) noexcept;

    LoadedReferenceMap member00, member18, member30, member48;
    LoadedReferenceMap member60, member78, member90, memberA8;

    LoadedReferenceMap* GetFieldByType(unsigned type);
'''

LIFETIME = '''// 00526C90 / 00526D50: construct low to high; destroy in reverse order.
static_assert(sizeof(LoadedReferenceMap) == 0x18);
static_assert(offsetof(LoadedReferenceMap, iCount) == 0x10);
static_assert(offsetof(LoadedReferenceMap, iLastChangedTimeStamp) == 0x14);
static_assert(sizeof(BGSLoadedReferenceCollection) == 0xC0);
static_assert(offsetof(BGSLoadedReferenceCollection, member18) == 0x18);
static_assert(offsetof(BGSLoadedReferenceCollection, member90) == 0x90);
static_assert(offsetof(BGSLoadedReferenceCollection, memberA8) == 0xA8);
BGSLoadedReferenceCollection::BGSLoadedReferenceCollection() = default;
BGSLoadedReferenceCollection::~BGSLoadedReferenceCollection() = default;

// 00401000 / 00401030. The outer allocation can return null before
// any map constructors run. The CRT's throwing global new cannot do that.
void* BGSLoadedReferenceCollection::operator new(size_t size) noexcept
{
    return FnvMemory::Allocate(size);
}
void BGSLoadedReferenceCollection::operator delete(void* p) noexcept
{
    FnvMemory::Free(p);
}

BGSLoadedReferenceCollection* DAT_011c95c8 = nullptr;

// 00526EB0 / 00526EF0
void BGSLoadedReferenceCollection_Destroy()
{
    delete DAT_011c95c8;
    DAT_011c95c8 = nullptr;
}

// 005271B0
LoadedReferenceMap* BGSLoadedReferenceCollection::GetFieldByType(unsigned type)
{
    switch (type)
    {
    case 0x28: return &member30;
    case 0x29: return &member48;
    default: return nullptr;
    }
}

'''


def owner(text):
    text = block(text, 'struct FUN_00526ef0_Class\n', 'struct FUN_005277a0_Class\n', '')
    text = block(text, 'extern GameTimerRecord g_timeGlobal;', 'struct FUN_00527270 :', LIFETIME)
    text = block(text, 'class BGSLoadedReferenceCollection;\nnamespace fnv_00527350',
                 'struct FUN_00527350\n', 'namespace fnv_00527350 {\n')
    text = block(text, 'struct FUN_00527350\n', '    int f10;', '''struct FUN_00527350
{
    unsigned formType;
    int f4;
    int f8;
    LoadedReferenceMap* fc;
''')
    text = block(text, '    fc = (int)((FUN_005271b0_Class*)', '\n}', '''    fc = DAT_011c95c8->GetFieldByType(formType);
    if (!fc)
        fc = &DAT_011c95c8->member18; // 00500940
    f18 = (int)fc->GetFirstPos();''')
    text = block(text, 'struct FUN_00526c90\n{\n    unsigned char', '// @fnv 0x00526e10', '')
    text = edit(text, 'reinterpret_cast<BGSLoadedReferenceCollection*>(new FUN_00526c90)',
                'new BGSLoadedReferenceCollection')
    text = block(text, 'class Sub24_b5481\n', 'struct C5271F0Change\n', '')
    text = block(text, 'namespace fnv_00526c90 {', 'struct Ref;', '')
    return '#include "BGSLoadedReferenceCollection.h"\n#include "NiTMapIteration.inl"\n#include "fnv_native_allocator.h"\n' + text


MAP_METHODS = '''// 00526B00 / 00527770. DFALL, not a pooled NiTPointerMap.
// 0102CF0C and 0102CF80 share all six non-destructor policy slots.
LoadedReferenceMap::LoadedReferenceMap()
    : NiTMap(37), iCount(0), iLastChangedTimeStamp(0) {}

// 00526C40. Remove the node, never the reference or its base form.
bool LoadedReferenceMap::RemoveReference(TESObjectREFR* apRef)
{
    if (!RemoveAt(apRef->GetFormID()))
        return false;
    --iCount;
    iLastChangedTimeStamp = g_timeGlobal.GetTimeStamp();
    return true;
}

'''


def maps(text):
    text = block(text, 'TESObjectREFR* __fastcall _FNV_GetObjectReference(', '#include "../../include/BGSLoaded',
                 MAP_METHODS)
    text = edit(text, 'and adds apRef to', 'and removes apRef from')
    text = edit(text, '_FNV_GetFormType(_FNV_GetObjectReference(apRef))',
                'static_cast<const TESForm*>(apRef->GetObjectReference())->GetFormType()')
    text = edit(text, '_FNV_GetObjectReference(apRef) ==', 'apRef->GetObjectReference() ==')
    text = edit(text, 'reinterpret_cast<LoadedReferenceMap*>(GetFieldByType(eformType))',
                'GetFieldByType(eformType)')
    text = edit(text, 'reinterpret_cast<BGSLoadedReferenceCollection::ReferenceBucket*>(prefMap)', 'prefMap')
    text = edit(text, 'RemoveSound(reinterpret_cast<TESSound*>(apRef))', 'RemoveReference(apRef)', 7)
    return '#include "NiTMapStorage.inl"\n#include "TESBoundObject.h"\n' + text


def cell(text):
    # 00526F20 performs seven insertions, not seven removals. Only insertion
    # checks extra 5D on 51. Preserve both independent member90 conditions.
    text = block(text, 'struct TypeForm\n{', '// @fnv 0x00526f20',
                 'struct TESObjectSTAT;\nextern TESObjectSTAT* DAT_011ca264;\n')
    text = edit(text, 'AddReference_00526f20(BGSPerkEntry* apRef)', 'AddReference_00526f20(TESObjectREFR* apRef)')
    text = edit(text, 'AddReference_00526f20(reference);',
                'AddReference_00526f20(reinterpret_cast<TESObjectREFR*>(reference));')
    text = edit(text, 'DAT_0102cf28, 104',
                r'"D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\BGSLoadedReferenceCollection.cpp", 104')
    text = edit(text, 'reinterpret_cast<ReferenceView*>(apRef)->BGSSaveFormBuffer_GetForm()->FUN_00401170()',
                'static_cast<const TESForm*>(apRef->GetObjectReference())->GetFormType()')
    text = edit(text, 'FUN_00481f30((unsigned char)a)', 'TESContainer::IsValidContainerType((unsigned char)a)')
    text = edit(text, 'ReferenceBucket* bucket = reinterpret_cast<ReferenceBucket*>(GetFieldByType(a));',
                'LoadedReferenceMap* bucket = GetFieldByType(a);')
    text = edit(text, 'reinterpret_cast<ReferenceView*>(apRef)->BGSSaveFormBuffer_GetForm() == DAT_011ca264',
                'apRef->GetObjectReference() == reinterpret_cast<void*>(DAT_011ca264)')
    text = edit(text, 'reinterpret_cast<ReferenceView*>(apRef)->FUN_00527080(0x5d)', 'apRef->GetExtraData(0x5d)')
    text = edit(text, 'reinterpret_cast<ReferenceView*>(apRef)->FUN_00568e50()', 'apRef->GetTeleport()')
    text = edit(text, 'RemoveSound(reinterpret_cast<TESSound*>(apRef))', 'AddReference(apRef)', 7)
    text = edit(text, 'namespace fnv_005574d0 {\n\n\nextern BGSLoadedReferenceCollection* DAT_011c95c8;',
                'namespace fnv_005574d0 {')
    return '#include "TESBoundObject.h"\n#include "TESContainer.h"\n' + text


def loaded_references(text, path):
    if path == API:
        text = block(text, 'class BGSPerkEntry;', 'class BGSLoadedReferenceCollection\n',
                     '#include "LoadedReferenceMap.h"\n#include <stddef.h>\n\n')
        text = block(text, '    class ReferenceBucket\n', '    void RemoveReference_005270b0', MEMBERS)
        text = edit(text, '    char* GetFieldByType(unsigned int type);\n', '')
        return edit(text, 'BGSPerkEntry* apRef', 'TESObjectREFR* apRef')
    if path == BUCKET:
        return edit(text, '    virtual ~LoadedReferenceMap();', '''    LoadedReferenceMap();
    virtual ~LoadedReferenceMap();
    bool RemoveReference(TESObjectREFR*);''')
    if path == STORAGE:
        return 'class TESObjectREFR;\n' + edit(text, '&& std::is_integral<V>::value,',
            '''&&
                  (std::is_integral<V>::value ||
                   (std::is_same<K, unsigned>::value && std::is_same<V, TESObjectREFR*>::value)),''')
    if path == OWNER:
        return owner(text)
    if path == MAPS:
        return maps(text)
    if path == CELL:
        return cell(text)
    if path == LEVEL:
        text = edit(text, '        TESFile* key;', '        unsigned key;')
        text = edit(text, 'BGSReconstructFormsInAllFilesMap* map;', 'LoadedReferenceMap* map;')
        text = block(text, '    local.map = reinterpret_cast<BGSReconstructFormsInAllFilesMap*>(',
                     '    if (local.map)', '    local.map = &DAT_011c95c8->member90; // 009C1A50\n')
        text = edit(text, 'reinterpret_cast<BGSReconstructFormsInFileMap*&>(local.source)', 'local.source')
        return '#include "BGSLoadedReferenceCollection.h"\n#include "NiTMapIteration.inl"\n' + text
    return text
