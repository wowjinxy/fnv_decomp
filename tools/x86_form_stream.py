"""Win32 legacy form transfers. Raw bytes and remapped form IDs are distinct."""
import re

from x86_doors import AI, SHARED, block, edit


# 009F9570/660, 00814870, 0081E8C0/980, 005FB1E0, 00608E00/E80,
# 00609D60/F60. These local views all pass the original receiver.
ID_CALLERS = {
    AI + 'trespasspackage.cpp': (2, 2),
    'src/fallout/magic/magicboltprojectile.cpp': (0, 2),
    'src/fallout/magic/magicprojectile.cpp': (2, 2),
    SHARED + 'tescreature.cpp': (1, 0),
    SHARED + 'tesnpc.cpp': (4, 1),
    SHARED + 'tesnpc_ctx_variant.cpp': (0, 3),
}


def form_id_callers(text, path):
    for (host, old, new), expected in zip((
            ('FUN_00484d20_Class', 'ForwardToSaveLoadGame', 'SaveNumericID'),
            ('FUN_00484d40_Host', 'TESForm_LoadNumericID', 'LoadNumericID')), ID_CALLERS[path]):
        if not expected:
            continue
        receiver = rf'(?:\(\({host}\*\)this\)|reinterpret_cast<{host}\*>\(this\))'
        text, hits = re.subn(receiver + '->' + old + r'\(', 'reinterpret_cast<::TESForm*>(this)->' + new + '(', text)
        if hits != expected:
            raise ValueError(f'{path}: expected {expected} {old} calls, got {hits}')
        text, decls = re.subn(r'(?:class|struct) ' + host + r'\n\{[^{}]*\n\};\n', '', text)
        if decls != 1 or host in text:
            raise ValueError(f'{path}: unexpected {host} declaration')
    return re.sub(r'->SaveNumericID\(reinterpret_cast<int>\((&\w+)\), 4\)', r'->SaveNumericID(\1, 4)', text)


def numeric_ids(text):
    # World-space records carry a 16-bit index into the other array.
    text = block(text, 'struct Collection_00861c60\n', 'extern "C" char DAT_01081cf0[];', '')
    text = edit(text, '    unsigned int GetArrayValueChecked(unsigned short);\n', '')
    text = edit(text, 'GetArrayValueChecked(cell.world)',
                'reinterpret_cast<::TESSaveLoadGame*>(this)->GetWorldSpaceIDFromArray(cell.world)', 2)
    text = edit(text, '    unsigned short ProcessEntries_00861c60(unsigned int);\n', '')
    text = edit(text, 'ProcessEntries_00861c60(',
                'reinterpret_cast<::TESSaveLoadGame*>(this)->AddWorldSpaceIDToArray(', 2)
    # Replace the disconnected storage views in the Win32 port only.
    for begin, end in (
            ('struct S00863d90\n', 'extern "C" __declspec(dllimport) void __stdcall Sleep'),
            ('extern int DAT_01081ef0;', 'namespace fnv_008637a0 {'),
            ('struct FUN_00857aa0 : FUN_00857bd0', 'namespace fnv_00858570 {'),
            ('struct FUN_00861c00\n', 'void __cdecl memset(void*, int, size_t);'),
            ('class C857A10Buffer\n', 'namespace ChangeValidation {'),
            ('struct NumericArray\n', 'struct FUN_004fd380_shell')):
        text = block(text, begin, end, '')
    text = edit(text, '    unsigned int FindOrAddValue(unsigned int);\n', '')
    text = edit(text, 'FindOrAddValue(', 'reinterpret_cast<::TESSaveLoadGame*>(this)->AddNumericIDToArray(', 11)
    return text


def manager_tables(text):
    # 00856380 and 00856870: only these two fields are large scalar arrays.
    text = block(text, 'struct Array\n', 'struct Scope\n',
                 'using Array = ::NiTLargePrimitiveArray<unsigned>;\n')
    text = edit(text, 'extern FUN_00856380* DAT_011de45c;\n', '')
    text = edit(text, '    DAT_011de45c = this;',
                '    ::g_TESSaveLoadGame = reinterpret_cast<::TESSaveLoadGame*>(this);')
    text = edit(text, '->FUN_00864240(0, 0);', '->SetAtGrow(0, 0);', 2)
    text = edit(text, '    void ClearItems();\n', '')
    for offset in ('78', '7c'):
        text = edit(text, f'OwnedObject856870* field{offset};',
                    f'::NiTLargePrimitiveArray<unsigned>* field{offset};')
        text = edit(text, f'field{offset}->ClearItems();', f'field{offset}->ClearSaveIDs();')
    return text + '''
static_assert(offsetof(SaveManager::FUN_00856380, a78) == 0x78);
static_assert(offsetof(SaveManager::FUN_00856380, a7c) == 0x7c);
static_assert(offsetof(SaveManager::FUN_00856380, b81) == 0x81);
static_assert(offsetof(fnv_00856870::FUN_00856870, field78) == 0x78);
static_assert(offsetof(fnv_00856870::FUN_00856870, field7c) == 0x7c);
'''


def file_writes(text):
    # 00857B50: use the shared void* overload. The typed overloads are
    # separate methods; a pointer to an unsigned word must not select one.
    text = block(text, 'struct FUN_00857b50_slg : TESSaveLoadGame\n', 'extern TESDataHandler* g_dataHandler;', '''// @fnv 0x00857b50
unsigned TESSaveLoadGame::WriteFile(BSFile* file, void* data, unsigned size)
{
    if (GetLoading())
    {
        m_iSimulationFileSize += size;
        return size;
    }
    unsigned written = file->NiBinaryStream_Write(static_cast<const char*>(data), size);
    return written;
}

''')
    text = block(text, 'struct FUN_008586a0_class\n{\n    void TESSaveLoadGame_WriteFile(int, int, int);',
                 'struct FUN_00862370_class\n', '''// @fnv 0x008586a0
void TESSaveLoadGame::SaveBuffer(BSFile* file, void* buffer, unsigned size)
{
    WriteFile(file, buffer, size);
}

''')
    text = block(text, 'struct FUN_008586a0_class\n', 'struct FUN_00858600_class\n', '')
    text = block(text, 'class FUN_008586a0_class\n{\n  public:\n    void TESSaveLoadGame_SaveBuffer',
                 'extern TESDataHandler* g_dataHandler;', '')
    text = block(text, 'class SaveLoadFormArrayAccess : public TESForm\n', 'class FUN_008558a0\n', '')
    text = block(text, 'class FUN_008586a0_class\n', 'int(_sprintf_s)', '')
    for table in ('m_pNumericIDArray', 'm_pWorldSpaceIDArray'):
        text = edit(text, f'((SaveLoadFormArrayAccess*){table})->GetFormID()', f'{table}->m_uiSize')
        text = edit(text, f'*((SaveLoadFormArrayAccess*){table})->GetAt(i)', f'{table}->m_pBase[i]')
    for var, count in (('isize', 1), ('uiCount2', 1), ('iformID', 2)):
        text = edit(text, '((FUN_008586a0_class*)this)->TESSaveLoadGame_WriteFile('
                    f'reinterpret_cast<int>(apFile), reinterpret_cast<int>(&{var}), 4);',
                    f'WriteFile(apFile, static_cast<void*>(&{var}), 4);', count)

    manager = 'reinterpret_cast<::TESSaveLoadGame*>(this)->'
    file = 'reinterpret_cast<::BSFile*>(apFile)'
    # SaveFinalData, SaveGlobals and SaveGlobalData (00858570 / 00858480 / 00858030).
    text = edit(text, '((FUN_008586a0_class*)this)->TESSaveLoadGame_WriteFile(apFile, &ptempBuffer, 4);',
                f'{manager}WriteFile({file}, &ptempBuffer, 4);')
    text = edit(text, '((FUN_008586a0_class*)this)->TESSaveLoadGame_SaveBuffer(apFile, ptempBuffer2, (int)ptempBuffer);',
                f'{manager}SaveBuffer({file}, ptempBuffer2, (int)ptempBuffer);')
    text = block(text, 'reinterpret_cast<fnv_anon_00858480::FUN_008586a0_class*>(this)->',
                 'isize9);', 'SaveBuffer(apFile, ptempBuffer2, ')
    for decl in ('void TESSaveLoadGame_WriteFile(void* a, void* b, int c);',
                 'void TESSaveLoadGame_WriteFile(BufX* pBuf, void* p, unsigned int n);',
                 'void __thiscall TESSaveLoadGame_WriteFile(int a, void* p, int n);',
                 'void __thiscall TESSaveLoadGame_SaveBuffer(int apFile, int apBuffer, int aiSize);',
                 'void Write(void*, const void*, unsigned int);'):
        text = edit(text, '    ' + decl + '\n', '')
    for var in ('v34', 'v38', 'v3c4', 'v405', 'v444', 'v48'):
        text = edit(text, f'TESSaveLoadGame_SaveBuffer(apFile, {var}, w4);',
                    f'{manager}SaveBuffer({file}, reinterpret_cast<void*>({var}), w4);')

    # SavePluginList, SaveCreatedBaseObjects, SaveGlobalData and SaveHeader.
    def direct(m):
        arg = m[1]
        ptr = f'const_cast<char*>({arg})' if arg in ('_c', '_h') else f'static_cast<void*>({arg})'
        return f'{manager}WriteFile({file}, {ptr}, '
    for name, count in (('TESSaveLoadGame_WriteFile', 19), ('Write', 20)):
        text, hits = re.subn(r'\b' + name + r'\(apFile, (.*), (?=[^,;]*;)', direct, text)
        if hits != count:
            raise ValueError(f'Unexpected {name} calls: {hits}')
    # SaveGame 00856CA0: writes 3 and 6 use the singleton at 011DE45C.
    dest = 'reinterpret_cast<::BSFile*>(pForm)'
    for who, target, count in (('this', manager, 7), ('g_TESSaveLoadGame', '::g_TESSaveLoadGame->', 2)):
        text = edit(text, f'((::FUN_008586a0_class*){who})->TESSaveLoadGame_WriteFile((int)pForm, ',
                    f'{target}WriteFile({dest}, ', count)
    text = text.replace(f'WriteFile({dest}, (int)&', f'WriteFile({dest}, (void*)&')
    text = edit(text, f'WriteFile({dest}, m_14, ', f'WriteFile({dest}, reinterpret_cast<void*>(m_14), ')
    return edit(text, '((::FUN_008586a0_class*)this)->TESSaveLoadGame_SaveBuffer((int)pForm, (int)tempObj, soundVal);',
                f'{manager}SaveBuffer({dest}, reinterpret_cast<void*>(tempObj), soundVal);')


def file_reads(text):
    manager = 'reinterpret_cast<::TESSaveLoadGame*>(this)->'
    # 00860390 owns the cursor but asks the singleton for the version.
    i = text.index('namespace SaveThumbnail {')
    j = text.index('namespace fnv_008607e0 {', i)
    thumb = block(text[i:j], 'struct Game\n', 'void FUN_00406d30', '')
    for decl in ('ReadFromStream_Thunk(File*, void*, unsigned int)',
                 'TESSaveLoadGame_LoadGameDataOLD(void*, unsigned int)', 'FUN_00857bd0(unsigned int)'):
        thumb = edit(thumb, f'    void {decl};\n', '')
    thumb = edit(thumb, 'ReadFromStream_Thunk(apFile, buffer5, aiSize);',
                 manager + 'LoadBuffer(reinterpret_cast<::BSFile*>(apFile), buffer5, aiSize);')
    thumb = edit(thumb, 'TESSaveLoadGame_LoadGameDataOLD(', manager + 'TESSaveLoadGame_LoadGameDataOLD(', 13)
    thumb = edit(thumb, 'FUN_00857bd0(', manager + 'AdvanceBuffer(', 4)
    thumb = edit(thumb, 'DAT_011de45c->FUN_008df040()', '::g_TESSaveLoadGame->GetCurrentVersion()', 7)
    text = text[:i] + thumb + text[j:]

    # 00860E20. Do not change NiBinaryStream virtual seek dispatch.
    text = edit(text, '    unsigned int ReadFromStream(NiBinaryStream*, void*, unsigned int);\n', '')
    text = edit(text, 'reinterpret_cast<SaveLoadManager*>(::g_TESSaveLoadGame)->FUN_008df040()',
                '::g_TESSaveLoadGame->GetCurrentVersion()', 2)
    text = edit(text, 'struct SaveLoadManager\n{\n    unsigned char FUN_008df040();',
                'struct SaveLoadManager\n{')
    for field, hits in (('header', 2), ('&majorVersion', 1), ('&minorVersion', 1),
                        ('identifier', 1), ('&identifierTail', 1), ('&result', 1)):
        text = edit(text, f'ReadFromStream(apFile, {field}, ',
                    manager + f'ReadFile(static_cast<::BSFile*>(apFile), static_cast<void*>({field}), ', hits)
    return text


def reset_versions(text):
    text = block(text, '// @fnv 0x00856850\n', 'struct ArgItem_00863840\n', '''// @fnv 0x00856850
void TESSaveLoadGame::ResetCurrentVersion()
{
    m_cCurrentVersion = m_cMinorVersion;
}

''')
    text = block(text, 'struct FUN_008620f0\n', 'struct FUN_008634e0\n', '''// @fnv 0x008620f0
void TESSaveLoadGame::ResetVersions()
{
    m_cMajorVersion = 0;
    m_cMinorVersion = 0x7d;
}

''')
    manager = 'reinterpret_cast<::TESSaveLoadGame*>(this)->'
    text = edit(text, 'void __fastcall CopyByteToOffset80(char*);\n', '', 2)
    for decl in ('void FUN_008620f0();', 'void CopyByteToOffset80();', 'void Init();', 'void Reset();'):
        text = edit(text, '    ' + decl + '\n', '')
    for call in ('FUN_008620f0();', 'Init();', '((FUN_008620f0*)this)->Init();', '((::FUN_008620f0*)this)->Init();'):
        text = edit(text, '    ' + call, '    ' + manager + 'ResetVersions();')
    for call, count in (('Reset();', 1), ('CopyByteToOffset80();', 1), ('CopyByteToOffset80((char*)this);', 2),
                        ('::CopyByteToOffset80((char*)this);', 1), ('CopyByteToOffset80(reinterpret_cast<char*>(this));', 1)):
        text = edit(text, '    ' + call, '    ' + manager + 'ResetCurrentVersion();', count)
    text = edit(text, 'struct FUN_008df040_shell\n{\n    unsigned char FUN_008df040(void);\n};\n', '')
    text = edit(text, 'struct FUN_008df040_shell\n{\n    char FUN_008df040();\n};\n', '')
    text = edit(text, '((FUN_008df040_shell*)g_TESSaveLoadGame)->FUN_008df040()',
                '::g_TESSaveLoadGame->GetCurrentVersion()')
    return edit(text, '((FUN_008df040_shell*)this)->FUN_008df040()', manager + 'GetCurrentVersion()')


# 008579E0: legacy manager reads only. Do not change BGSLoadGameBuffer
# methods with the same spelling, or the book's TESFile helper.
RAW_READS = {
    AI + 'modifierlist.cpp': 3,
    'src/fallout/dialogue/conversation.cpp': 4,
    **{'src/fallout/magic/' + name + '.cpp': count for name, count in (
        ('frenzyeffect', 1), ('limbconditioneffect', 1), ('magichiteffect', 3),
        ('magicshaderhiteffect', 2), ('reanimateeffect', 4), ('shieldeffect', 1),
        ('summoncreatureeffect', 4), ('sundamageeffect', 1), ('valueandconditionseffect', 1))},
    'src/fallout/misc/saveload/bgssaveloadgame.cpp': 1,
    'src/fallout/misc/seendata.cpp': 4,
    SHARED + 'bsanimgroupsequence.cpp': 6,
    SHARED + 'tesaiform.cpp': 5,
    SHARED + 'tesattributes.cpp': 1,
    SHARED + 'tesobjectbook.cpp': 1,
    SHARED + 'tesvalueform_od_variant.cpp': 1,
    'src/staging/blk_00420000_od.cpp': 2,
    'src/staging/blk_00840000_od.cpp': 2,
}


def raw_readers(text, path):
    load = 'TESSaveLoadGame_LoadGameDataOLD('
    if path == 'src/staging/blk_00840000_od.cpp':
        # QueueBufferLoad 0085EFC0 uses this, not the singleton.
        text = edit(text, '    ReadTypedData((void*)p, aiSize);', '    ' + load + '(void*)p, aiSize);')
        text = edit(text, '((TESSaveLoadGame*)DAT_011de45c)->ReadTypedData(', 'g_TESSaveLoadGame->ReadTypedData(')
    if path == 'src/fallout/misc/seendata.cpp':
        text = edit(text, 'reinterpret_cast<TESSaveLoadGame*>(fnv_0087a3e0::DAT_011de45c)->ReadTypedData(',
                    'g_TESSaveLoadGame->ReadTypedData(', 3)
    pattern = r'(?m)^([ \t]*)(?:fnv_(?:0085f3d0|0048ea10|005152e0)::)?g_TESSaveLoadGame->ReadTypedData\('
    text, hits = re.subn(pattern, r'\1::g_TESSaveLoadGame->' + load, text)
    if hits != RAW_READS[path]:
        raise ValueError(f'{path}: unexpected legacy raw read count {hits}')
    return '#include "TESSaveLoadGameGlobals.h"\n' + text


# PC 008DF040 calls in the linked objects. The same spelling on a
# different receiver is not proof of a global version check.
VERSION_READS = {
    'src/fallout/ai/backuppackage.cpp': 3,
    'src/fallout/ai/dialoguepackage.cpp': 10,
    'src/fallout/ai/lowprocess.cpp': 8,
    'src/fallout/ai/middlehighprocess.cpp': 35,
    'src/fallout/ai/middlelowprocess.cpp': 3,
    'src/fallout/ai/trespasspackage.cpp': 3,
    'src/fallout/dialogue/conversation.cpp': 3,
    'src/fallout/magic/activeeffect.cpp': 16,
    'src/fallout/magic/activeeffect_decl_variant.cpp': 1,
    'src/fallout/magic/bounditemeffect.cpp': 11,
    'src/fallout/magic/disintegratearmoreffect.cpp': 3,
    'src/fallout/magic/magicballprojectile.cpp': 11,
    'src/fallout/magic/magicboltprojectile.cpp': 7,
    'src/fallout/magic/magicfogprojectile.cpp': 4,
    'src/fallout/magic/magichiteffect.cpp': 3,
    'src/fallout/magic/magicprojectile.cpp': 6,
    'src/fallout/magic/magicshaderhiteffect.cpp': 3,
    'src/fallout/magic/scripteffect.cpp': 5,
    'src/fallout/magic/shieldeffect.cpp': 3,
    'src/fallout/magic/sundamageeffect.cpp': 3,
    'src/fallout/magic/telekinesiseffect.cpp': 3,
    'src/fallout_shared/bsanimgroupsequence.cpp': 3,
    'src/fallout_shared/package.cpp': 6,
    'src/fallout_shared/sky/sky.cpp': 4,
    'src/fallout_shared/tesactorbase.cpp': 6,
    'src/fallout_shared/tesactorbasedata.cpp': 3,
    'src/fallout_shared/tesobjectrefr.cpp': 12,
    'src/fallout_shared/tesspelllist.cpp': 4,
    'src/staging/blk_00840000_od.cpp': 2,
}


def version_readers(text, path):
    glob = r'(?:(?:fnv_[0-9a-f]{8})?::)?(?:g_TESSaveLoadGame|DAT_011de45c|g_pkSaveManager_011de45c)'
    view = r'DialogueSaveGameWriter|Buffer86|S00926350_SaveLoadGame|SaveState|SaveMgrExt'
    receiver = rf'(?:\(\((?:{view})\*\){glob}\)|{glob})'
    text, hits = re.subn(r'(?<![\w:])' + receiver + r'->FUN_008df040\(\)',
                         '::g_TESSaveLoadGame->GetCurrentVersion()', text)
    if hits != VERSION_READS[path]:
        raise ValueError(f'{path}: unexpected global version count {hits}')
    # 00809A00, 00809BD0 and 0047E6F0 also use the singleton for all
    # non-version transfers. Do not import second pointers via using-directives.
    if path in ('src/fallout/magic/bounditemeffect.cpp', SHARED + 'tesactorbasedata.cpp'):
        text = edit(text, 'extern TESSaveLoadGame* g_TESSaveLoadGame;\n', '',
                    2 if path.endswith('bounditemeffect.cpp') else 1)
    return text


REVERT_READS = {
    AI + 'actor.cpp': 2, AI + 'character.cpp': 1, AI + 'highprocess.cpp': 1,
    AI + 'lowprocess.cpp': 2, AI + 'middlehighprocess.cpp': 1, AI + 'mobileobject.cpp': 1,
    AI + 'playercharacter.cpp': 1, 'src/fallout/magic/magicballprojectile.cpp': 1,
    'src/fallout/magic/nighteyeeffect.cpp': 1, SHARED + 'extradatalist.cpp': 1,
    SHARED + 'tesobjectcell.cpp': 1, SHARED + 'tesobjectrefr.cpp': 3,
}


def revert_readers(text, path):
    if path == AI + 'actor.cpp':
        # The local 0089FB80 prototype also supplied the singleton to
        # 008AA4C0 (actor, not its 008D3380 character wrapper).
        text = edit(text, 'extern fnv_0089fb80::TESSaveLoadGameApi* g_TESSaveLoadGame;\n', '')
        text = edit(text, '::fnv_008a2ed0::g_TESSaveLoadGame->GetLoading()', '::g_TESSaveLoadGame->GetLoading()')
        text = edit(text, '((FUN_008df040_shell*)::g_TESSaveLoadGame)->FUN_008df040()',
                    '::g_TESSaveLoadGame->GetCurrentVersion()', 4)
        for view in ('TESSaveLoadGameApi', 'BipedLoadingView'):
            text = edit(text, f'(({view}*)::g_TESSaveLoadGame)->FUN_0047c850()', '::g_TESSaveLoadGame->GetLoading()')
        text = edit(text, 'reinterpret_cast<ReferenceItemCountEntry*>(g_TESSaveLoadGame)->FUN_0047c850()',
                    '::g_TESSaveLoadGame->GetLoading()')
    if path == SHARED + 'tesobjectrefr.cpp':
        text = block(text, 'struct FUN_0055f5b0_Class\n', 'struct Rec5604\n', '''// @fnv 0x0055f5b0
static_assert(offsetof(TESSaveLoadGame, m_iRevertState) == 0x48);
bool TESSaveLoadGame::GetRevertBefore()
{
    return m_iRevertState == 0 || m_iRevertState == 0;
}

''')
    if path == AI + 'highprocess.cpp':
        text = block(text, 'class TESSaveLoadGameApi\n', 'struct ResetProcessBase\n', '')
    if path == AI + 'middlehighprocess.cpp':
        # 00926000 uses 0055F5B0, not the loading query at 0047C850.
        text = block(text, 'struct ResetLoader\n', 'void ClearEffects(void*, Actor*);', '')
        return edit(text, 'g_TESSaveLoadGame->IsLoading()', '::g_TESSaveLoadGame->GetRevertBefore()')
    receiver = (r'(?:(?:fnv_00825950::)?g_TESSaveLoadGame|g_pLoadRefSaveLoadGame|'
                r'DAT_011de45c|reinterpret_cast<TESSaveLoadGame\*>\(DAT_011de45c\))')
    text, hits = re.subn(r'(?<![\w:])' + receiver + r'->TESSaveLoadGame_GetRevertBefore\(\)',
                         '::g_TESSaveLoadGame->GetRevertBefore()', text)
    if hits != REVERT_READS[path]:
        raise ValueError(f'{path}: unexpected revert state reads: {hits}')
    return text


def temporary_buffers(text):
    # The cursor at +14h advances during I/O; free the original argument.
    # 0085EF80 queued buffers instead carry a length prefix and map ownership.
    text = block(text, 'namespace fnv_00858700 {', 'extern "C" void __cdecl FUN_00ecbf20', '''// @fnv 0x00858700
static_assert(offsetof(TESSaveLoadGame, m_pBuffer) == 0x14);
void TESSaveLoadGame::DestroyBuffer(void* apBuffer)
{
    ::operator delete(apBuffer);
    m_pBuffer = nullptr;
}

''')
    text = block(text, 'struct SaveMemory\n', '// Allocates size bytes with operator new', '')
    text = edit(text, 'void* SaveMemory::TESSaveLoadGame_CreateBuffer(unsigned int aiSize)',
                'void* TESSaveLoadGame::CreateBuffer(unsigned int aiSize)')
    text = edit(text, '    buffer = operator new(aiSize);\n    if (!buffer)',
                '    m_pBuffer = static_cast<char*>(::operator new(aiSize));\n    if (!m_pBuffer)')
    text = edit(text, '    ProgramFlow(DAT_01080750);\n    return buffer;',
                '    ProgramFlow(DAT_01080750);\n    return m_pBuffer;')
    manager = 'reinterpret_cast<::TESSaveLoadGame*>(this)->'
    text = block(text, 'struct FUN_00858600_class\n', 'struct FUN_009755b0_class\n', '')
    text = edit(text, '((FUN_00858600_class*)this)->TESSaveLoadGame_CreateBuffer(ptempBuffer)',
                manager + 'CreateBuffer(reinterpret_cast<unsigned>(ptempBuffer))')
    text = edit(text, '((FUN_00858700_class*)this)->FUN_00858700(ptempBuffer2)', manager + 'DestroyBuffer(ptempBuffer2)')
    text = edit(text, '((SLGStub*)this)->FUN_00858700(ptempbuffer)', manager + 'DestroyBuffer(ptempbuffer)')
    text = edit(text, 'this->TESSaveLoadGame_CreateBuffer(isize9)', 'CreateBuffer(isize9)')
    text = edit(text, 'this->FUN_00858700(ptempBuffer2)', 'DestroyBuffer(ptempBuffer2)')
    for decl, count in (('void* TESSaveLoadGame_CreateBuffer(unsigned int);', 2),
                        ('void* TESSaveLoadGame_CreateBuffer(int);', 1),
                        ('void FUN_00858700(void*);', 3),
                        ('int __thiscall TESSaveLoadGame_CreateBuffer(int aiSize);', 1),
                        ('void __thiscall FUN_00858700(int apBuffer);', 1)):
        text = edit(text, '    ' + decl + '\n', '', count)
    for var in ('v34', 'v38', 'v3c4', 'v405', 'v444', 'v48'):
        text = edit(text, f'    int {var};', f'    void* {var};')
        text = edit(text, f', reinterpret_cast<void*>({var}), w4);', f', {var}, w4);')
    text = edit(text, 'TESSaveLoadGame_CreateBuffer(', manager + 'CreateBuffer(', 9)
    return edit(text, 'FUN_00858700(', manager + 'DestroyBuffer(', 8)


CURSOR_READS = {
    AI + 'actor.cpp': 2, AI + 'backuppackage.cpp': 8, AI + 'highprocess.cpp': 8,
    AI + 'lowprocess.cpp': 5, AI + 'middlehighprocess.cpp': 8, AI + 'middlelowprocess.cpp': 7,
    'src/fallout/dialogue/menutopic.cpp': 5, 'src/fallout/magic/activeeffect.cpp': 9,
    'src/fallout/magic/bounditemeffect.cpp': 5, SHARED + 'package.cpp': 9,
    SHARED + 'tesactorbase.cpp': 2, SHARED + 'tesactorbasedata.cpp': 2, SHARED + 'tesobjectrefr.cpp': 7,
}


def cursor_readers(text, path):
    # 00825C00 is also used for unrelated +14h fields. Only these calls
    # load ECX from 011DE45C. Keep 32-bit offset arithmetic in the callers.
    glob = r'(?:(?:fnv_(?:0090fa70|0083f3e0|005f1b30))?::)?(?:DAT_011de45c|g_TESSaveLoadGame|g_SaveLoadMgr)'
    view = r'\(\((?:Buffer86|TESSaveLoadGameApi)\*\)DAT_011de45c\)'
    receiver = rf'(?<![\w:])(?:{glob}|{view})'
    getter = '::g_TESSaveLoadGame->GetCurrentPosition()'

    def position(m):
        if m[1]:
            return f'reinterpret_cast<unsigned short*>({getter})'
        if path == AI + 'highprocess.cpp' and m[2] == 'DAT_011de45c':
            return f'reinterpret_cast<unsigned char*>({getter})'
        if path in (AI + 'backuppackage.cpp', 'src/fallout/dialogue/menutopic.cpp'):
            return getter
        if path == 'src/fallout/magic/activeeffect.cpp' and m[2] != 'g_TESSaveLoadGame':
            return getter
        return f'reinterpret_cast<unsigned>({getter})'

    text, hits = re.subn(rf'(?:\((unsigned short)\*\)|\(char\*\))?({receiver})->FUN_00825c00\(\)',
                         position, text)
    if hits != CURSOR_READS[path]:
        raise ValueError(f'{path}: unexpected save cursor reads: {hits}')
    return '#include "TESSaveLoadGameGlobals.h"\n' + text


# These PC calls pass a four-byte ID destination to 00857AA0. In particular
# 008C6320, 00829850 and 004977E0 use AL to distinguish a lost ID from zero.
NUMERIC_READS = {
    AI + 'actor.cpp': 2, AI + 'actorpackage.cpp': 1, AI + 'highprocess.cpp': 9,
    AI + 'middlehighprocess.cpp': 6, 'src/fallout/dialogue/dialogueitem.cpp': 4,
    **{'src/fallout/magic/' + name + '.cpp': count for name, count in (
        ('activeeffect', 3), ('activeeffect_decl_variant', 1), ('associateditemeffect', 1),
        ('magicshaderhiteffect', 3), ('summoncreatureeffect', 1), ('telekinesiseffect', 1))},
    SHARED + 'animation.cpp': 1, SHARED + 'extradatalist.cpp': 22,
    SHARED + 'inventorychanges.cpp': 1, SHARED + 'packagelocation.cpp': 1,
    SHARED + 'packagetarget.cpp': 1, SHARED + 'tempeffects/bstempeffect.cpp': 1,
    SHARED + 'tesactorbasedata.cpp': 1, SHARED + 'tesscript.cpp': 1,
    SHARED + 'tesspelllist.cpp': 1, 'src/staging/blk_00420000_od.cpp': 1,
}


def numeric_readers(text, path):
    # The global declarations here would hide the real manager. 004972A0
    # reads five fields then skips a sequence; it never sets the version.
    if path == SHARED + 'animation.cpp':
        text = block(text, 'struct SaveLoadStub\n', 'unsigned short BSAnimGroupSequence_GetSequenceSaveSize();', '')
        text = edit(text, 'g_TESSaveLoadGame->Read(', '::g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(', 5)
        text = edit(text, 'g_TESSaveLoadGame->SetVersion(', '::g_TESSaveLoadGame->AdvanceBuffer(')
    if path == SHARED + 'inventorychanges.cpp':
        # 0049A1C0: the folded +84h getter returns the loading record.
        text = block(text, 'struct Load90\n', 'TESForm* TESForm_GetFormByNumericID(unsigned int);', '')
        begin = text.index('TESForm* TESForm_GetFormByNumericID(unsigned int);\nvoid FNV_Warning(')
        end = text.index('namespace fnv_004be5a0 {', begin)
        part = text[begin:end]
        part = edit(part, 'g_TESSaveLoadGame->FUN_008df040()', '::g_TESSaveLoadGame->GetCurrentVersion()', 6)
        part = edit(part, 'g_TESSaveLoadGame->FUN_00857bd0(', '::g_TESSaveLoadGame->AdvanceBuffer(', 2)
        part = edit(part, 'g_TESSaveLoadGame->FUN_00825c00()',
                    'reinterpret_cast<unsigned>(::g_TESSaveLoadGame->GetCurrentPosition())', 2)
        text = text[:begin] + part + text[end:]
    # Drop the local void-member casts; the manager returns bool directly.
    load = '::g_TESSaveLoadGame->LoadNumericID('
    if path == AI + 'actorpackage.cpp':
        return block(text, '    // The legacy caller consumes AL from LoadNumericID',
                     '    Clear();', '    bool bRead = ' + load + '&auiFormId, 4);\n')
    if path == 'src/fallout/magic/summoncreatureeffect.cpp':
        return block(text, '    typedef void (__thiscall TESSaveLoadGame::*LoadNumericID)',
                     '    pSummonedCreature =', '    bforcedToZero = ' + load + '&id, 4);\n')
    manager = r'(?:fnv_00822130::)?(?:DAT_011de45c|g_TESSaveLoadGame|g_saveLoad_011de45c)'
    view = rf'\(\((?:IdleStream|TESSaveLoadGameApi|ScriptSaveReader)\*\){manager}\)'
    pattern = rf'(?<![\w:])(?:{manager}|{view})->FUN_00857aa0\('
    text, hits = re.subn(pattern, load, text)
    if hits != NUMERIC_READS[path]:
        raise ValueError(f'{path}: unexpected numeric ID reads: {hits}')
    return text


# 004FD3C0 reads +84h. Only these receivers load the manager at 011DE45C.
HEADER_READS = {
    AI + 'backuppackage.cpp': 2, AI + 'dialoguepackage.cpp': 2,
    AI + 'middlehighprocess.cpp': 2, AI + 'middlelowprocess.cpp': 2,
    'src/fallout/dialogue/conversation.cpp': 2, 'src/fallout/magic/activeeffect.cpp': 2,
    'src/fallout/magic/bounditemeffect.cpp': 2, SHARED + 'inventorychanges.cpp': 4,
    SHARED + 'package.cpp': 4, SHARED + 'tesactorbase.cpp': 2,
    SHARED + 'tesactorbasedata.cpp': 2, SHARED + 'tesscript.cpp': 3, SHARED + 'tesspelllist.cpp': 2,
}


def header_readers(text, path):
    receiver = (r'(?<![\w:])(?:(?:fnv_005f1b30::)?g_TESSaveLoadGame|(?:::)?DAT_011de45c'
                r'|\(\(ScriptSaveReader\*\)g_TESSaveLoadGame\))')
    getter = '::g_TESSaveLoadGame->GetLoadingFormHeader()'
    if path == SHARED + 'inventorychanges.cpp':
        text = edit(text, 'Record90* record = g_TESSaveLoadGame->BGSProjectile_GetExplosion();',
                    'Record90* record = static_cast<Record90*>(' + getter + ');', 2)
        getter = 'static_cast<FUN_004fd3c0_info*>(' + getter + ')'
    if path == SHARED + 'tesscript.cpp':
        text = edit(text, '((ScriptSaveReader*)g_TESSaveLoadGame)->BGSProjectile_GetExplosion()',
                    'static_cast<SavedFormHeader*>(' + getter + ')', 2)
    text = re.sub(receiver + r'->BGSProjectile_GetExplosion\(\)', getter, text)
    if text.count('::g_TESSaveLoadGame->GetLoadingFormHeader()') != HEADER_READS[path]:
        raise ValueError(f'{path}: unexpected loading form header reads')
    return text


# The same source files also access +84h on unrelated actors, projectiles
# and sounds. Match the original save-manager expression, not the method.
TYPED_HEADERS = {
    AI + 'actor.cpp': ('DAT_011de45c', 'HdrS'),
    AI + 'baseprocess.cpp': ('(*(Reader8d**)&DAT_011de45c)', 'Record8d'),
    AI + 'highprocess.cpp': ('((TESSaveLoadGameApi*)DAT_011de45c)', None),
    SHARED + 'animation.cpp': ('((IdleStream*)DAT_011de45c)', 'IdleLog'),
    SHARED + 'extradatalist.cpp': ('DAT_011de45c', 'Header'),
    SHARED + 'tempeffects/bstempeffectgeometrydecal.cpp': ('((DecalLoad688Runtime*)DAT_011de45c)', 'DecalLoad688Header'),
    SHARED + 'tempeffects/bstempeffectparticle.cpp': ('reinterpret_cast<R01SaveReader*>(DAT_011de45c)', 'R01Diagnostic'),
    SHARED + 'tesobjectcell.cpp': ('DAT_011de45c', 'Header'),
    SHARED + 'tesobjectrefr.cpp': ('g_TESSaveLoadGame', 'LoadRecord'),
    SHARED + 'tesquest.cpp': ('((StreamReader*)DAT_011de45c)', None),
}


def quest_save_stream(text):
    # 0060DBA0 and 0060DD50 both query the writing header (004FD3E0).
    text = block(text, 'struct SaveLoadGameStub\n', 'struct FormSaveSizeStub\n', '')
    text = block(text, 'struct QuestSaveManager\n', 'struct QuestSaveItem\n', '')
    header = 'static_cast<SaveFormInfo*>(::g_TESSaveLoadGame->GetSavingFormHeader())'
    text = edit(text, 'g_TESSaveLoadGame->GetCurrentForm()', header)
    manager = '((QuestSaveManager*)g_TESSaveLoadGame)->'
    text = edit(text, manager + 'FUN_004fd3e0()', header)
    text = edit(text, manager + 'FUN_00825c00()',
                'reinterpret_cast<unsigned char*>(::g_TESSaveLoadGame->GetCurrentPosition())', 7)
    return edit(text, manager, '::g_TESSaveLoadGame->', 6)


# 004FD3E0 is also used for TES world space and unrelated sound records.
# Keep the cast at each diagnostic's original type, never at the manager.
SAVE_HEADERS = {
    AI + 'actor.cpp': ('FormObj',),
    AI + 'alarmpackage.cpp': (None,),
    AI + 'backuppackage.cpp': (None, None),
    AI + 'dialoguepackage.cpp': ('DialogueSaveRecord',),
    AI + 'highprocess.cpp': ('ChangeForm', 'SavedFormRecord'),
    AI + 'lowprocess.cpp': (None, None),
    AI + 'middlehighprocess.cpp': ('Record86', None),
    'src/fallout/dialogue/menutopic.cpp': (None, None),
    'src/fallout/magic/activeeffect.cpp': (None, None),
    'src/fallout/magic/bounditemeffect.cpp': (None, None),
    'src/fallout/magic/magicballprojectile.cpp': (None,),
    SHARED + 'animation.cpp': ('MessageInfo', None, 'unsigned'),
    SHARED + 'extradatalist.cpp': ('SaveRecQ',),
    SHARED + 'extradatalist_rtti2_variant.cpp': ('FormIDEntry',),
    SHARED + 'inventorychanges.cpp': ('FormIDEntry',),
    SHARED + 'magic/effectsettingcollection.cpp': (None,),
    SHARED + 'tempeffects/bstempeffectgeometrydecal.cpp': ('char', 'char'),
    SHARED + 'tempeffects/bstempeffectparticle.cpp': (None, 'SGChangeRecord'),
    SHARED + 'tes.cpp': ('SaveFormRecord', 'SaveFormRecord'),
    SHARED + 'tesactorbase.cpp': (None,),
    SHARED + 'tesobjectcell.cpp': (None,),
    SHARED + 'tesobjectrefr.cpp': (None, None),
    SHARED + 'tesreactionform.cpp': ('unsigned int', 'ObjC400'),
    SHARED + 'tesscript.cpp': (None, None),
    SHARED + 'tesspelllist.cpp': ('S0048d8f0_Record',),
}


def saving_headers(text, path):
    manager = (r'(?:fnv_(?:0090fa70|0083f3e0|009ef6e0|00689cb0|0048c2e0)::)?'
               r'(?:DAT_011de45c|g_TESSaveLoadGame|g_save|g_pSaveLoadGameStub|g_SaveLoadMgr)')
    view = r'(?:Buffer86|DialogueSaveGameWriter|Stream_00499b90|fnv_0048c2e0::Global_011de45c)'
    receiver = rf'(?<![\w:])(?:{manager}|\(\({view}\*\){manager}\)|reinterpret_cast<SaveStream\*>\({manager}\))'
    types = iter(SAVE_HEADERS[path])

    def cast_header(match):
        record = next(types)
        getter = '::g_TESSaveLoadGame->GetSavingFormHeader()'
        if record == 'unsigned':
            return f'reinterpret_cast<unsigned>({getter})'
        return f'static_cast<{record}*>({getter})' if record else getter

    text, hits = re.subn(receiver + r'->FUN_004fd3e0\(\)', cast_header, text)
    if hits != len(SAVE_HEADERS[path]):
        raise ValueError(f'{path}: unexpected saving header reads: {hits}')
    return text


def reaction_stream(text):
    # 0048C640 uses raw reads for the reaction and remaps only the form ID.
    text = block(text, 'struct SaveLoadGameStub\n', 'TESForm* LookupFormByID(unsigned int auiFormID);', '')
    manager = 'g_TESSaveLoadGame->'
    for old, new, count in (
            ('ReadTypedData(', 'TESSaveLoadGame_LoadGameDataOLD(', 4),
            ('ReadFormIdentifier(', 'LoadNumericID(', 1),
            ('GetVersion()', 'GetCurrentVersion()', 3)):
        text = edit(text, manager + old, manager + new, count)
    text = edit(text, manager + 'GetBufferPosition()',
                'reinterpret_cast<unsigned>(g_TESSaveLoadGame->GetCurrentPosition())', 2)
    return edit(text, manager + 'GetCurrentFormInfo()',
                'static_cast<SaveLoadFormInfo*>(g_TESSaveLoadGame->GetLoadingFormHeader())', 2)


# All of these 00857A10 sites push the address of a four-byte ID, even
# where the original decompilation cast that address to an integer.
NUMERIC_WRITES = {
    AI + 'actorpackage.cpp': 1, AI + 'alarmpackage.cpp': 5, AI + 'lowprocess.cpp': 3,
    'src/fallout/dialogue/dialogueitem.cpp': 4, 'src/fallout/dialogue/menutopic.cpp': 3,
    'src/fallout/magic/activeeffect.cpp': 4, 'src/fallout/magic/associateditemeffect.cpp': 1,
    'src/fallout/magic/magicshaderhiteffect.cpp': 3, 'src/fallout/magic/summoncreatureeffect.cpp': 1,
    'src/fallout/magic/telekinesiseffect.cpp': 1, SHARED + 'packagelocation.cpp': 1,
    SHARED + 'packagetarget.cpp': 1, SHARED + 'teleportdata.cpp': 1,
    SHARED + 'tempeffects/bstempeffect.cpp': 1, SHARED + 'tessaveloadgame.cpp': 1,
    SHARED + 'tesspelllist.cpp': 2,
}


def numeric_writers(text, path):
    # 00858508 uses the calling instance. The rest read ECX from 011DE45C.
    if path == SHARED + 'tessaveloadgame.cpp':
        return edit(text, 'this->TESSaveLoadGame_SaveNumericID(reinterpret_cast<int>(&iglobalID2), 4)',
                    'this->TESSaveLoadGame_SaveNumericID(static_cast<void*>(&iglobalID2), 4u)')
    manager = (r'(?<![\w:])(?:fnv_(?:0090fa70|0083f3e0|00821e40)::)?'
               r'(?:g_TESSaveLoadGame|DAT_011de45c|g_save|g_registrationManager)')
    call = manager + r'->TESSaveLoadGame_SaveNumericID\('
    arg = r'(?:(?:\((?:void\*|int)\))?(&\w+)|static_cast<void\*>\((&\w+)\)), 4u?\)'
    text, hits = re.subn(call + arg, r'::g_TESSaveLoadGame->TESSaveLoadGame_SaveNumericID(static_cast<void*>(\1\2), 4u)', text)
    if hits != NUMERIC_WRITES[path]:
        raise ValueError(f'{path}: unexpected numeric ID writes: {hits}')
    return text


# 004FD3E0 has identical instructions on TES and TESSaveLoadGame.
# Only the calls using 011DE45C borrow the saving header.
FOLDED_SAVE_HEADERS = {
    AI + 'alarmpackage.cpp': 3, AI + 'baseprocess.cpp': 2,
    AI + 'dialoguepackage.cpp': 1, AI + 'fleepackage.cpp': 2,
    AI + 'middlelowprocess.cpp': 2, 'src/fallout/dialogue/conversation.cpp': 2,
    SHARED + 'package.cpp': 2, SHARED + 'tesactorbase.cpp': 1,
    SHARED + 'tesactorbasedata.cpp': 1, SHARED + 'tesspelllist.cpp': 1,
}


def folded_save_headers(text, path):
    get = '::g_TESSaveLoadGame->GetSavingFormHeader()'
    if path == AI + 'baseprocess.cpp':
        text = edit(text, '((TESSaveLoadGameHelper*)g_TESSaveLoadGame)->GetHitSound()',
                    'static_cast<SaveHeaderView*>(' + get + ')')
    if path == AI + 'fleepackage.cpp':
        text = edit(text, 'reinterpret_cast<TESSaveLoadGame*>(DAT_011de45c)->GetHitSound()', get)
        text = edit(text, 'reinterpret_cast<SaveStream*>(DAT_011de45c)->GetHitSound()',
                    'static_cast<SaveDebugRecord*>(' + get + ')')
        text = '#include "TESSaveLoadGameGlobals.h"\n' + text
    if path == SHARED + 'tesspelllist.cpp':
        text = edit(text, 'reinterpret_cast<TES*>(g_TESSaveLoadGame)->GetHitSound()', get)
    receiver = r'(?<![\w:])(?:fnv_(?:008d0900|005f18c0|0047e380)::)?(?:DAT_011de45c|g_TESSaveLoadGame)'
    text = re.sub(receiver + r'->GetHitSound\(\)', get, text)
    if text.count(get) != FOLDED_SAVE_HEADERS[path]:
        raise ValueError(f'{path}: unexpected folded save header reads')
    return text


CHUNK_ARRAYS = {
    'src/bgsimpactdataset.cpp': 1,
    'src/tesobjecttree.cpp': 2,
    'src/staging/blk_00420000_od.cpp': 1,
    SHARED + 'bgsdefaultobjectmanager.cpp': 1,
    SHARED + 'bgsidlecollection.cpp': 1,
    SHARED + 'extradatalist.cpp': 2,
    SHARED + 'ragdolldata.cpp': 1,
    SHARED + 'region system/tesregiondataimposter.cpp': 1,
    SHARED + 'region system/tesregionpointlist.cpp': 1,
    SHARED + 'tesnpc.cpp': 3,
    SHARED + 'tesrace.cpp': 7,
    SHARED + 'teswaterform.cpp': 1,
    SHARED + 'tesweather.cpp': 3,
    SHARED + 'tesworldspace.cpp': 2,
}


def chunk_arrays(text, path):
    header = '#include "fnv_chunk_array.h"\n'
    name = 'TESForm_AddChunkArray_00485710'
    if path in CHUNK_ARRAYS:
        old = '_FUN_00485710' if path == SHARED + 'bgsidlecollection.cpp' else name
        decl = next(line for line in text.splitlines() if 'void ' in line and old + '(' in line)
        text = edit(text, decl + '\n', '')
        return header + edit(text, old + '(', '::' + name + '(', CHUNK_ARRAYS[path])
    if path != SHARED + 'tesform.cpp':
        return text
    # The PC wrapper and worker have the same parameters. Only the worker
    # multiplies by four before calling AppendChunk (00485990).
    args = '(unsigned int aeChunkID, const void* apData, unsigned int aiCount)'
    text = edit(text, '(void* aeChunkID, void* apData, void* arg2);', args + ';')
    for fn in (name, 'TESForm_AddChunkArray32'):
        text = edit(text, fn + '(void* aeChunkID, void* apData, void* aiCount)', fn + args)
    text = edit(text, 'FUN_00401460(p4, apData, bytes7);',
                'FUN_00401460(p4, const_cast<void*>(apData), bytes7);')
    for data in ('apData', 'p4'):
        text = edit(text, f'AppendChunk(aeChunkID, {data}, (void*)bytes7);',
                    f'AppendChunk(aeChunkID, {data}, bytes7);')
    return header + text


# Only units with verified calls to 00485990. Counts are declarations,
# not calls: the provider also has older overloads in the same unit.
CHUNK_WRITERS = {
    'src/' + name + '.cpp' for name in (
        'bgsencounterzone', 'bgsimpactdataset', 'effectsetting_decl_variant',
        'staging/blk_00480000_od', 'staging/blk_005e0000_od',
        'tesobjectarmo', 'tesobjecttree', 'tesregiondatasound',
    )
} | {
    SHARED + name + '.cpp' for name in (
        'bgsaddonnode', 'bgsdestructibleobjectform', 'bgsperk', 'bgsplaceablewater',
        'bgsterminal', 'bgsvoicetype', 'containeritemextra', 'decaldata', 'extradatalist',
        'magic/alchemyitem', 'magic/effectitem', 'magic/ingredientitem', 'magic/spellitem',
        'packagedataescort', 'packagedatafollow', 'packagedatapatrol', 'packagedatauseweapon',
        'packageschedule', 'packagetarget', 'ragdolldata', 'tesactorbasedata', 'tesammo',
        'tescombatstyle', 'tesform', 'tesimagespace', 'tesimagespacemodifier',
        'tesland_od_variant', 'tesmodeltextureswap', 'tesnpc', 'tesobject', 'tesobjectarma',
        'tesobjectcell', 'tesreactionform', 'tesscript', 'tesskill', 'teswaterform',
        'tesweather', 'tesworldspace',
    )
}


def chunk_writer(text, path):
    expected = {'tesform.cpp': 4, 'bgsperk.cpp': 2, 'tesscript.cpp': 2}.get(path.rsplit('/', 1)[-1], 1)
    text, count = re.subn(
        r'^(?:extern (?:"C" )?)?(?:void|unsigned int) (?:__cdecl )?AppendChunk\([^()\n]*\);\n',
        '', text, flags=re.M)
    if count != expected:
        raise ValueError(f'{path}: expected {expected} old AppendChunk declarations, found {count}')
    if path == SHARED + 'tesmodeltextureswap.cpp':
        text = edit(text, 'unsigned int pdata = 0;', 'char* pdata = nullptr;')
        text = edit(text, 'SerializeList(reinterpret_cast<char**>(&pdata),', 'SerializeList(&pdata,')
    elif path == SHARED + 'tesobject.cpp':
        text = edit(text, 'AppendChunk((char*)0x444e424f,', 'AppendChunk(0x444e424f,')
    elif path == SHARED + 'tesform.cpp':
        text = edit(text, 'AppendChunk(aeChunkID, apData, aiSize);',
                    'AppendChunk(reinterpret_cast<unsigned>(aeChunkID), apData, reinterpret_cast<unsigned>(aiSize));')
    elif path == 'src/staging/blk_00480000_od.cpp':
        text = edit(text, 'AppendChunk((void*)aeChunkID,', 'AppendChunk(aeChunkID,')
        text = edit(text, 'AppendChunk(aeChunkID, &aiData, 2);',
                    'AppendChunk(reinterpret_cast<unsigned>(aeChunkID), &aiData, 2);')
    elif path in (SHARED + 'magic/ingredientitem.cpp', SHARED + 'decaldata.cpp'):
        tag = 'aeChunk' if path.endswith('/decaldata.cpp') else 'v9()'
        text = edit(text, f'AppendChunk({tag},', f'AppendChunk(reinterpret_cast<unsigned>({tag}),')
    return '#include "fnv_append_chunk.h"\n' + text


def save_endian(text, path):
    # Exact no-argument declarations bound to PC 00401500, including
    # the private copies inside ExtraSave and the package namespaces.
    if not path.endswith('.cpp') or not any(
            n in text for n in ('TESForm_QEndianSwapOnSave(', '_FUN_00401500(', 'Cb_00401500(')):
        return text
    text, count = re.subn(
        r'^[ \t]*(?:extern (?:"C" )?)?(?:unsigned char|bool|int) (?:__cdecl )?'
        r'(?:TESForm_QEndianSwapOnSave|_FUN_00401500|Cb_00401500)\((?:void)?\);\n',
        '', text, flags=re.M)
    if not count:
        raise ValueError(f'Unexpected save endian declaration in {path}')
    if path == SHARED + 'tesdescription.cpp':
        text = edit(text, 'extern "C" unsigned char DAT_011c54ba;\n', '', 2)
        text = 'unsigned char DAT_011c54ba = 0;\n' + text
    if path == SHARED + 'tesskill.cpp':
        text = edit(text, 'fnv_00617fc0::TESForm_QEndianSwapOnSave()', 'TESForm_QEndianSwapOnSave()', 2)
    if path == SHARED + 'tesform.cpp':
        # 00485A82 stores AL before testing, without normalizing the byte.
        text = edit(text, 'bool bendian = false;\n    bendian = _FUN_00401500();',
                    'unsigned char bendian = 0;\n    bendian = TESForm_QEndianSwapOnSave();')
    text = re.sub(r'\b(?:_FUN_00401500|Cb_00401500)\(\)', 'TESForm_QEndianSwapOnSave()', text)
    return '#include "fnv_save_endian.h"\n' + text


def chunk_record(text, path):
    if path in (SHARED + 'tesobjectcell.cpp', SHARED + 'tessaveloadgame.cpp'):
        cell = path == SHARED + 'tesobjectcell.cpp'
        text = edit(text, 'extern unsigned int DAT_010a2480;\n', '', 1 if cell else 3)
        text = edit(text, 'DAT_010a2480', 'FnvFileOrigin::Begin', 1 if cell else 4)
        if not cell:
            text = edit(text, 'extern int DAT_010a2484;\n', '')
            text = edit(text, '->Seek(20, DAT_010a2484);', '->Seek(20, FnvFileOrigin::Current);')
        return '#include "fnv_file_origin.h"\n' + text
    if path == AI + 'playercharacter.cpp':
        text = edit(text, 'extern int xg_FileMode;', '#include "fnv_file_origin.h"')
        return edit(text, 'qpTd->SetPos(0, xg_FileMode);', 'qpTd->SetPos(0, FnvFileOrigin::End);')
    if path in ('src/staging/blk_00700000_od.cpp', 'src/staging/blk_00ae0000_od.cpp'):
        text = edit(text, 'extern int DAT_010a2488;', '#include "fnv_file_origin.h"')
        return edit(text, 'DAT_010a2488', 'FnvFileOrigin::End')
    if path == SHARED + 'tesfile.cpp':
        text = block(text, 'namespace fnv_00472e60 {', '// @fnv 0x00472e60',
                     '''#include "fnv_form_record_start.h"
#include "fnv_file_origin.h"
static_assert(offsetof(BSFile, m_iBufferSize) == 0x38);
static_assert(offsetof(BSFile, m_uiBufferSize) == 0x150);

''')
        text = edit(text, '    using namespace fnv_00472e60;\n', '')
        text = edit(text, 'extern int DAT_010a2488;\n', '', 2)
        text = edit(text, 'extern unsigned int g_dat010a2488;\n', '')
        text = edit(text, 'm_pFile->Seek(0, DAT_010a2488);', 'm_pFile->Seek(0, FnvFileOrigin::End);', 2)
        text = edit(text, 'm_pFile->Seek(0, g_dat010a2488);', 'm_pFile->Seek(0, FnvFileOrigin::End);')
        text = edit(text, 'tmp->m_18 = m_pFile->GetFilePosition();',
                    'tmp->m_18 = BSFile_Tell(reinterpret_cast<char*>(m_pFile));')
        text = edit(text, 'fnv_00472e60::BSFile_Tell(', 'BSFile_Tell(')
        return block(text, '    m_saveform.flags =\n        reinterpret_cast<TesfileOffset08View*>',
                     '    m_saveformoffset =',
                     '''    static_assert(offsetof(TESFile, m_saveform) == 0x270);
    FnvTES::StartRecord(m_saveform, *apForm, false);
    m_pFile->Seek(0, FnvFileOrigin::End);

''')
    if path == 'src/staging/blk_00400000_od.cpp':
        text = block(text, 'struct FUN_004141e0_class\n', '// @fnv 0x004141e0',
                     '#include "fnv_chunk_record.h"\n')
        return edit(text, '''    BSEndian((unsigned char*)this, EndianSizeTag<0>());
    BSEndian((unsigned char*)this + 4, EndianSizeTag<10>());''',
                    '''    chunk = _byteswap_ulong(chunk);
    length = _byteswap_ushort(length);''')
    if path == SHARED + 'tesskill.cpp':
        return '#include <cstdlib>\n' + edit(text, '''        BSEndian(&aiValue, EndianSizeTag<3>());
    AppendChunk(a, &aiValue, 4);''', '''        aiValue = static_cast<int>(_byteswap_ulong(static_cast<unsigned>(aiValue)));
    AppendChunk(a, &aiValue, 4);''')
    if path != SHARED + 'tesform.cpp':
        return text

    # 00485680 belongs to the form itself: test +8 bit 14, then finalize
    # the shared record. 00470650 swaps five words and two halfwords.
    text = block(text, 'struct Holder : public TESForm\n', '// @fnv 0x00485680', '')
    text = edit(text, 'void Holder::FinishFormRecord()', 'void TESForm::FinishFormRecord()')
    text = edit(text, 'pForm->length = DAT_011c54d0 - 0x18;',
                'pForm->length = DAT_011c54d0 - sizeof(FormRecordHeader);')
    text = block(text, 'void __fastcall ConvertFormRecordEndian(FormRecordHeader* record)\n',
                 '// Looks up aiSearchID', '''#include <cstdlib>
#include <cstddef>
static_assert(sizeof(FormRecordHeader) == 0x18 && offsetof(FormRecordHeader, length) == 4);
static_assert(offsetof(FormRecordHeader, m_usFormVersion) == 20 &&
              offsetof(FormRecordHeader, m_usHeaderUnknown) == 22);
void __fastcall ConvertFormRecordEndian(FormRecordHeader* record)
{
    record->form = _byteswap_ulong(record->form);
    record->length = _byteswap_ulong(record->length);
    record->flags = _byteswap_ulong(record->flags);
    record->iFormID = _byteswap_ulong(record->iFormID);
    record->m_uiVersionControlInfo = _byteswap_ulong(record->m_uiVersionControlInfo);
    record->m_usFormVersion = _byteswap_ushort(record->m_usFormVersion);
    record->m_usHeaderUnknown = _byteswap_ushort(record->m_usHeaderUnknown);
}

''')

    # Begin, finish, append and expand all address 011C54CC/D0. Keep just
    # the global definitions, not the reconstruction's namespace shadows.
    text = block(text, 'namespace fnv_004855a0 {', '// @fnv 0x004855a0',
                 '#include "fnv_form_record_start.h"\n\n')
    text = edit(text, 'void TesformOffset08View::BeginFormRecord()', 'void TESForm::BeginFormRecord()')
    text = block(text, '    pForm->flags = GetFlags();', '    Unk_37();',
                 '    FnvTES::StartRecord(*pForm, *this, true);\n')
    text = edit(text, '}  // namespace fnv_004855a0\n', '')
    text = block(text, 'void* _Reallocate(void* buffer, unsigned int size);',
                 '// @fnv 0x00485990', '''#include <cstring>
#include "fnv_chunk_record.h"
void* __cdecl Reallocate(void*, unsigned int);
void __cdecl TESForm_AddChunk_00485910(unsigned int, int);

''')
    text = block(text, 'namespace fnv_00485a70 {', 'struct FUN_00485a70_class\n',
                 '''namespace fnv_00485a70 {
struct CHUNK : public ::FUN_004141e0_class {};
static_assert(sizeof(CHUNK) == 6 && alignof(CHUNK) == 1);

''')
    text = block(text, 'void* __cdecl _Reallocate(void* buffer, unsigned int size);',
                 '// @fnv 0x00485a70', '')
    text = edit(text, '_Reallocate(DAT_011c54cc, DAT_011c54d0)',
                '::Reallocate(DAT_011c54cc, DAT_011c54d0)', 2)
    # XXXX is emitted before computing the offset, and carries the raw
    # 32-bit size, not a numeric conversion to the float overload.
    text = edit(text, '_FUN_00485910(0x58585858, size);',
                '::TESForm_AddChunk_00485910(0x58585858, static_cast<int>(size));')
    text = edit(text, '__memcpy(chunkData, newChunk, 6);', '::memmove(chunkData, newChunk, 6);')
    return edit(text, '__memcpy(dataDestination, data, size);',
                'if (size)\n                        ::memmove(dataDestination, data, size);')


def port_form_stream(text, path):
    text = save_endian(text, path)
    text = chunk_arrays(text, path)
    if path in CHUNK_WRITERS:
        text = chunk_writer(text, path)
    text = chunk_record(text, path)
    if path == SHARED + 'package.cpp':
        text = edit(text, 'namespace fnv_006738b0 {',
                    '#include "fnv_idle_save.h"\nnamespace fnv_006738b0 {')
        text = block(text, 'class FUN_004799f0_shell\n', 'class FUN_006802f0_shell\n', '')
        text = edit(text, '''    if (reinterpret_cast<TES*>(this)->GetPrevPath())
        reinterpret_cast<FUN_004799f0_shell*>(reinterpret_cast<TES*>(this)->GetPrevPath())->BGSIdleCollection_Save();''',
                    '''    if (FnvIdle::Collection(reinterpret_cast<::TESPackage*>(this)))
        ::BGSIdleCollection_Save(FnvIdle::Collection(reinterpret_cast<::TESPackage*>(this)));''')
    if path == SHARED + 'bgsidlemarker.cpp':
        text = block(text, 'struct FUN_004799f0_shell\n', 'struct FUN_005e7ed0_shell\n',
                     '#include "fnv_idle_save.h"\nstatic_assert(sizeof(TESBoundObject) == 0x30);\n')
        text = edit(text, '((FUN_004799f0_shell*)((char*)this + 0x30))->BGSIdleCollection_Save();',
                    '::BGSIdleCollection_Save(reinterpret_cast<BGSIdleCollection*>('
                    'reinterpret_cast<char*>(this) + sizeof(TESBoundObject)));')
    if path == SHARED + 'bgsidlecollection.cpp':
        text += '\n#include "fnv_idle_save.h"\n'
    if path in FOLDED_SAVE_HEADERS:
        text = folded_save_headers(text, path)
    if path == SHARED + 'tes.cpp':
        text += '\n#include "fnv_worldspace_access.inl"\n'
    if path in (SHARED + 'bgssceneinfo.cpp', 'src/staging/blk_009a0000_od.cpp'):
        # 004A907A / 009ACD28: both read 011DEA10, not the save manager.
        # Preserve SceneInfo's existing struct NiNode ABI before TES.h.
        forward = ''
        if path == SHARED + 'bgssceneinfo.cpp':
            forward = 'struct NiNode;\n'
            text = edit(text, forward, '')
        text = edit(text, 'extern int g_TES;', forward + '#include "TES.h"\nextern TES* g_TES;')
        text = edit(text, '(TESWorldSpace*)((TESSaveLoadGame*)g_TES)->GetHitSound()',
                    'g_TES->GetParentWorldSpace()')
    if path in NUMERIC_WRITES:
        text = numeric_writers(text, path)
        if path == SHARED + 'teleportdata.cpp':
            text = '#include "TESSaveLoadGameGlobals.h"\n' + text
    if path == SHARED + 'tesreactionform.cpp':
        text = reaction_stream(text)
    if path in SAVE_HEADERS:
        text = saving_headers(text, path)
        if not any(path in readers for readers in (TYPED_HEADERS, NUMERIC_READS, CURSOR_READS, REVERT_READS, VERSION_READS, RAW_READS)):
            text = '#include "TESSaveLoadGameGlobals.h"\n' + text
    if path in TYPED_HEADERS:
        receiver, record = TYPED_HEADERS[path]
        getter = '::g_TESSaveLoadGame->GetLoadingFormHeader()'
        if record:
            getter = f'static_cast<{record}*>({getter})'
        text = edit(text, receiver + '->BGSProjectile_GetExplosion()', getter, 2)
        if path == SHARED + 'tesquest.cpp':
            text = quest_save_stream(text)
        if not any(path in readers for readers in (NUMERIC_READS, CURSOR_READS, REVERT_READS, VERSION_READS, RAW_READS)):
            text = '#include "TESSaveLoadGameGlobals.h"\n' + text
    if path in HEADER_READS:
        text = header_readers(text, path)
    if path in NUMERIC_READS:
        text = numeric_readers(text, path)
        if not any(path in readers for readers in (CURSOR_READS, REVERT_READS, VERSION_READS, RAW_READS)):
            text = '#include "TESSaveLoadGameGlobals.h"\n' + text
    if path in CURSOR_READS:
        text = cursor_readers(text, path)
    if path in REVERT_READS:
        text = revert_readers(text, path)
        if path not in VERSION_READS:
            text = '#include "TESSaveLoadGameGlobals.h"\n' + text
    if path in VERSION_READS:
        text = version_readers(text, path)
        if path not in RAW_READS:
            text = '#include "TESSaveLoadGameGlobals.h"\n' + text
    if path in RAW_READS:
        return raw_readers(text, path)
    if path == SHARED + 'tesscript.cpp':
        return block(text, 'struct FUN_00857ba0_class\n', 'struct LocalListStub\n', '''// @fnv 0x008586d0
void TESSaveLoadGame::LoadBuffer(BSFile* file, void* buffer, unsigned size)
{
    ReadFile(file, buffer, size);
}

''')
    if path == 'include/NiTLargePrimitiveArray.h':
        return edit(text, '    virtual ~NiTLargePrimitiveArray();',
                    '    virtual ~NiTLargePrimitiveArray();\n    void ClearSaveIDs();')
    if path in ID_CALLERS:
        return form_id_callers(text, path)
    if path == 'src/fallout/misc/saveload/bgssavegamebuffer.cpp':
        return edit(text, '#include "fnv_native_legacy_stream.inl"', '''#include "fnv_native_legacy_stream.inl"
#include "../../../../include/TESDataHandler.h"
#include "fnv_numeric_stream.inl"''')
    if path == 'src/gamebryo2.2/corelibs/nimain/nitlargearray.inl':
        return block(text, '// @fnv 0x00864240', '// @fnv 0x0061bd20', '#include "fnv_numeric_array.inl"\n\n')
    if path == 'include/TESSaveLoadGame.h':
        text = edit(text, '    void* BGSProjectile_GetExplosion();  // folded with BGSProjectile::GetExplosion',
                    '    void* GetLoadingFormHeader();  // 004FD3C0\n'
                    '    void* GetSavingFormHeader();  // 004FD3E0')
        text = block(text, '    void* TESSaveLoadGame_CreateBuffer(unsigned int);',
                     '  // 0x858700 = TESSaveLoadGame::DestroyBuffer', '    void DestroyBuffer(void*);')
        return edit(text, '    unsigned int GetNumericIDFromArray(unsigned int);',
                    '''    unsigned int GetNumericIDFromArray(unsigned int);
    unsigned int AddNumericIDToArray(unsigned int);
    bool LoadNumericID(void*, unsigned int);''')
    if path == SHARED + 'tesform.cpp':
        return block(text, 'struct FUN_00484d40_Host\n', 'struct FakeForm\n', '''// @fnv 0x00484d40
bool TESForm::LoadNumericID(void* data, unsigned int size)
{
    return g_TESSaveLoadGame->LoadNumericID(data, size);
}

''')
    if path == 'src/staging/blk_00480000_od.cpp':
        text = '#include "../../include/TESForm.h"\n' + text
        return block(text, 'struct FUN_00484d20_Class\n', 'extern int DAT_00ffffff;', '''// @fnv 0x00484d20
void TESForm::SaveNumericID(void* data, unsigned int size)
{
    g_TESSaveLoadGame->TESSaveLoadGame_SaveNumericID(data, size);
}

''')
    if path == 'include/TESForm.h':
        return edit(text, '    unsigned char cFormType;', '''    void SaveGameDataOLD(void* data, unsigned int size);
    void LoadGameDataOLD(void* data, unsigned int size);
    void SaveNumericID(void* data, unsigned int size);
    bool LoadNumericID(void* data, unsigned int size);
    unsigned char cFormType;''')
    if path == SHARED + 'tessaveloadgame.cpp':
        text = manager_tables(numeric_ids(text))
        text = edit(text, 'struct FUN_00857bd0\n',
                    'void* __cdecl __memcpy(void*, const void*, unsigned int);\nstruct FUN_00857bd0\n')
        # Both wrappers leave the form alone and use the global cursor.
        text = block(text, 'namespace fnv_00484ce0 {', 'struct FUN_008586a0_class', '''extern TESSaveLoadGame* g_TESSaveLoadGame;

// @fnv 0x00484ce0
void TESForm::SaveGameDataOLD(void* data, unsigned int size)
{
    g_TESSaveLoadGame->TESSaveLoadGame_SaveGameDataOLD(data, size);
}

// @fnv 0x00484d00
void TESForm::LoadGameDataOLD(void* data, unsigned int size)
{
    g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(data, size);
}

''')
        return temporary_buffers(reset_versions(file_reads(file_writes(text))))
    if path == AI + 'playercharacter.cpp':
        text = edit(text, '    void ReadRef(void* dst, unsigned int size);           // 0x484d40\n', '')
        text = edit(text, '    ReadRef(', '    reinterpret_cast<::TESForm*>(this)->LoadNumericID(', 25)
        text = edit(text, '    void ReadData(void* dst, unsigned int size);          // 0x484d00\n', '')
        text = edit(text, '    void ReadData(void* apData, unsigned int aiSize);  // 0x8579e0\n', '')
        text = edit(text, '((SaveLoadGame*)DAT_011de45c)->ReadData(',
                    '::g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(', 6)
        return edit(text, '    ReadData(', '    reinterpret_cast<::TESForm*>(this)->LoadGameDataOLD(', 73)
    if path == AI + 'playercharacter_rtti2_variant.cpp':
        text = edit(text, '    void ForwardToSaveLoadGame(void*, int);\n', '')
        text = edit(text, '    ForwardToSaveLoadGame(', '    reinterpret_cast<::TESForm*>(this)->SaveNumericID(', 25)
        text = edit(text, '    void TESForm_SaveGameDataOLD(void*, int);\n', '')
        text = edit(text, '    void TESSaveLoadGame_SaveGameDataOLD(void*, int);\n', '')
        text = edit(text, 'reinterpret_cast<SaveStream*>(g_TESSaveLoadGame)->TESSaveLoadGame_SaveGameDataOLD(',
                    '::g_TESSaveLoadGame->TESSaveLoadGame_SaveGameDataOLD(', 6)
        return edit(text, '    TESForm_SaveGameDataOLD(', '    reinterpret_cast<::TESForm*>(this)->SaveGameDataOLD(', 70)
    return text
