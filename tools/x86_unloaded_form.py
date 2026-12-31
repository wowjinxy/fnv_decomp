"""Win32 change-form headers and borrowed unloaded records."""
from x86_doors import block, edit
from x86_form_changes import FOLDER

HEADER = '#include "fnv_win32_unloaded_form.h"\n'
CLASSIFY = 'fnv_0084e730::BGSSaveLoadInitialData_GetInitialDataType('

# Wire indices are not TESForm type numbers. 008535E0 builds the reverse
# index once at startup. The top two bits select the serialized length width.
TYPES = '''// 011A2428: ordered change-form types, indices 0..54.
int DAT_011a2428[] = {
    58, 59, 60, 61, 62, 63, 64, 57, 70, 71, 42, 43, 21, 22, 23,
    24, 25, 26, 27, 28, 29, 30, 31, 32, 34, 39, 40, 41, 46, 47,
    48, 49, 97, 7, 8, 73, 67, 85, 44, 45, 52, 78, 103, 104, 105,
    106, 107, 108, 109, 110, 113, 114, 115, 116, 117
};
static_assert(sizeof(DAT_011a2428) / sizeof(int) == 55);
unsigned char DAT_011de360[121];
unsigned int DAT_011de3e0;
'''

LOOKUP = '''// @fnv 0x00845760
FnvSave::Unloaded BGSSaveLoadChangesMap::GetChangeBuffer(unsigned id)
{
    FormChangeRecord* record = FUN_009a4250(id);
    return FnvSave::Unloaded(record ? record->buffer : nullptr);
}

'''

PAYLOAD = '''unsigned int __cdecl GetSizeTypeSize(unsigned int);

// @fnv 0x00866390
char* FnvSave::Unloaded::Payload() const
{
    if (!data)
        return nullptr;
    return data + 2 + GetSizeTypeSize(BGSSaveLoadFormInfo_GetSizeType(data));
}

struct FormBufferContext
{
    char* pBuffer;
};

'''


def records(text):
    text = edit(text, 'extern int DAT_011a2428[];\nextern unsigned int DAT_011de3e0;\n'
                'extern unsigned char DAT_011de360[];\n', '')
    text = edit(text, 'extern int DAT_011a2428[];', TYPES)
    text = block(text, 'int __fastcall BGSSaveLoadFormInfo_GetFormType(unsigned char* param_1);',
                 'struct FormIDConverter\n', '''// @fnv 0x00849220
int FnvSave::Unloaded::Type() const
{
    return BGSSaveLoadFormInfo_GetFormType(reinterpret_cast<unsigned char*>(data));
}

''')
    text = edit(text, 'struct SavedDataView\n{\n    void* data;\n    void* Modelloader_GetReferencedThis();',
                'struct SavedDataView : FnvSave::Unloaded\n{')
    text = edit(text, '    int BGSUnloadedFormBuffer_GetFormType();\n', '')
    text = edit(text, 'pEntry->buffer.Modelloader_GetReferencedThis()', 'pEntry->buffer.data')
    return edit(text, 'pEntry->buffer.BGSUnloadedFormBuffer_GetFormType()', 'pEntry->buffer.Type()')


def save_game(text):
    text = edit(text, 'int __fastcall BGSSaveLoadFormInfo_GetFormType(void* pThis);\n', '')
    text = edit(text, 'BGSSaveLoadFormInfo_GetFormType((char*)this + 0x1b)',
                'BGSSaveLoadFormInfo_GetFormType(reinterpret_cast<unsigned char*>(Header + 7))')
    text = block(text, 'struct FormBufferContext\n{\n    void* pData;', 'struct ReferencePlacementData\n', '')
    text = block(text, 'struct SaveLoadChangesMapBufferAccess : BGSSaveLoadChangesMap', 'struct ReferencesMapH\n', '')
    text = edit(text, 'DetermineInitialDataType(', CLASSIFY, 2)
    text = edit(text, 'fnv_00849d00::FormBufferContext unloadedFormBuffer = '
                '((SaveLoadChangesMapBufferAccess*)pChangesMap)->BGSSaveLoadChangesMap_GetChangeBuffer(iformID);',
                'auto unloadedFormBuffer = pChangesMap->GetChangeBuffer(iformID);')
    text = edit(text, 'unloadedFormBuffer.Modelloader_GetReferencedThis()', 'unloadedFormBuffer.data')
    text = edit(text, 'unloadedFormBuffer.BGSUnloadedFormBuffer_GetAdvancedBuffer()', 'unloadedFormBuffer.Payload()')

    text = edit(text, '    const char* GetBuffer() const;\n    int GetFormType();\n', '')
    text = edit(text, 'pChanges->kUnloaded.GetBuffer()', 'pChanges->kUnloaded.pBuffer')
    text = edit(text, 'pChanges->kUnloaded.GetFormType()', 'FnvSave::Unloaded(pChanges->kUnloaded.pBuffer).Type()')
    text = block(text, 'struct Buf84\n', '    void ClearBuffer_006665a0();',
                 'struct Buf84 : FnvSave::Unloaded\n{\n')
    text = edit(text, 'struct RefMap84 :', 'static_assert(sizeof(FormChanges84) == 8);\nstruct RefMap84 :')
    text = edit(text, 'int __cdecl BGSSaveLoadInitialData_GetInitialDataType(unsigned int, int, unsigned int);\n', '')
    text = edit(text, 'fnv_0084ab20::BGSSaveLoadInitialData_GetInitialDataType(', CLASSIFY, 3)
    text = edit(text, 'ah = ev->buffer.Modelloader_GetReferencedThis();',
                'ah = reinterpret_cast<unsigned>(ev->buffer.data);')
    for var, reads, payloads, masks in (('value', 1, 1, 1), ('ev', 4, 3, 2)):
        prefix = var + '->buffer.'
        text = edit(text, prefix + 'Modelloader_GetReferencedThis()', prefix + 'data', reads)
        text = edit(text, prefix + 'BGSUnloadedFormBuffer_GetFormType()', prefix + 'Type()')
        text = edit(text, prefix + 'BGSUnloadedFormBuffer_GetAdvancedBuffer()', prefix + 'Payload()', payloads)
        text = edit(text, '*(unsigned int*)' + var + ');', var + '->flags);', masks)

    text = block(text, 'class SourceData\n', 'extern void __cdecl BGSSaveLoadInitialData_LoadInitialDataStruct(char*', '')
    text = edit(text, 'StringRef name;\n            name.pString = key->buffer;\n            if (name.pString)',
                'FnvSave::Unloaded saved(key->buffer);\n            if (saved.data)')
    text = edit(text, 'fnv_00848e70::BGSSaveLoadInitialData_GetInitialDataType(form, name.BGSUnloadedFormBuffer_GetFormType(),',
                CLASSIFY + 'form, saved.Type(),')
    text = edit(text, 'SourceData more;\n                    unsigned int old;\n                    '
                '((SaveLoadChangesMapSourceAccess*)pChangesMap)->BGSSaveLoadChangesMap_GetChangeBuffer(&more, form);',
                'unsigned int old;\n                    auto more = pChangesMap->GetChangeBuffer(form);')
    return edit(text, 'more.BGSUnloadedFormBuffer_GetAdvancedBuffer()', 'more.Payload()')


def unloaded_form(text, path):
    if path == 'include/BGSSaveLoadChangesMap.h':
        text = edit(text, 'class FormChangeRecord;', 'class FormChangeRecord;\nnamespace FnvSave { struct Unloaded; }')
        return edit(text, '    void SetChangeBuffer(', '    FnvSave::Unloaded GetChangeBuffer(unsigned id);\n'
                    '    void SetChangeBuffer(')
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        return HEADER + edit(text, 'bool __cdecl TESObjectREFR_IsReferenceFormType(int);',
                             'using ::TESObjectREFR_IsReferenceFormType;')
    if path == FOLDER + 'bgssaveloadchangesmap.cpp':
        return HEADER + block(text, 'namespace fnv_00845760 {', 'int __fastcall Modelloader_GetReferencedThis(int*);', LOOKUP)
    if path == FOLDER + 'bgsloadformbuffer.cpp':
        text = edit(text, 'SIZE_TYPE __fastcall BGSSaveLoadFormInfo_GetSizeType(void*);\n', '')
        text = edit(text, 'esizeType = BGSSaveLoadFormInfo_GetSizeType(Header + 7);',
                    'esizeType = static_cast<SIZE_TYPE>(BGSSaveLoadFormInfo_GetSizeType(Header + 7));')
        return HEADER + block(text, 'struct FUN_00864520_shell : public BGSSaveLoadFormInfo',
                              '// @fnv 0x00864540', '''// @fnv 0x00864520
unsigned __fastcall BGSSaveLoadFormInfo_GetSizeType(void* bytes)
{
    return *static_cast<unsigned char*>(bytes) >> 6;
}

''')
    if path == FOLDER + 'bgsunloadedformbuffer.cpp':
        text = block(text, 'struct BGSSaveLoadFormInfo\n', 'typedef unsigned int SIZE_TYPE;', PAYLOAD)
        text = edit(text, 'SIZE_TYPE __fastcall BGSSaveLoadFormInfo_GetSizeType(void*);\n', '')
        text = edit(text, '    unsigned int __thiscall BGSUnloadedFormBuffer_GetSizeType();\n', '')
        text = edit(text, '    unsigned int BGSUnloadedFormBuffer_GetSizeType();\n', '')
        text = edit(text, 'GetSizeTypeSize(BGSUnloadedFormBuffer_GetSizeType())',
                    'GetSizeTypeSize(BGSUnloadedFormBuffer_GetSizeType(this))')
        return HEADER + edit(text, 'this->BGSUnloadedFormBuffer_GetSizeType()', 'BGSUnloadedFormBuffer_GetSizeType(this)')
    if path == FOLDER + 'bgssaveloadstructs.cpp':
        return HEADER + records(text)
    if path == FOLDER + 'bgssaveloadgame.cpp':
        return HEADER + save_game(text)
    if path == FOLDER + 'bgssaveloadreferencesmap.cpp':
        text = block(text, 'struct Loader2e40\n', 'struct Change2e40\n', '')
        text = edit(text, 'Loader2e40 loader;', 'FnvSave::Unloaded loader;')
        text = edit(text, 'int __cdecl BGSSaveLoadInitialData_GetInitialDataType(unsigned int, int, int);\n', '')
        text = edit(text, 'BGSSaveLoadInitialData_GetInitialDataType(aiRefID,', CLASSIFY + 'aiRefID,')
        text = edit(text, 'change->loader.Modelloader_GetReferencedThis()', 'change->loader.data')
        return HEADER + edit(text, 'change->loader.BGSUnloadedFormBuffer_GetAdvancedBuffer()', 'change->loader.Payload()')
    return text
