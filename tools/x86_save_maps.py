"""Win32 0084A840: iterate real change records and drain the actor queue."""
from x86_doors import block, edit
from x86_save_buffers import form_buffer, use_form_buffer, BASE_VIRTUALS

SAVE = 'src/fallout/misc/saveload/bgssaveloadgame.cpp'
FOLDER = 'src/fallout/misc/saveload/'
GLOBAL = '#include "fnv_win32_revert_global.h"\n'

DRAIN = '''using QueuedActorMap = NiTPointerMap<unsigned, Actor*>;
static_assert(offsetof(BGSSaveLoadGame, QueuedInitPackageLocationsActorMap) == 0x34);
static_assert(sizeof(QueuedActorMap) == sizeof(BGSSaveLoadGame::QueuedInitPackageLocationsActorMap));
void BGSSaveLoadGame::ClearFormChanges()
{
    auto& queue = *reinterpret_cast<QueuedActorMap*>(QueuedInitPackageLocationsActorMap);
    for (void* pos = queue.GetFirstPos(); pos;)
    {
        unsigned id = 0;
        Actor* actor = nullptr;
        queue.GetNext(pos, id, actor);
        if (actor->GetProcess())
            actor->Actor_InitPackageLocations(true);
    }
    queue.RemoveAll();
}
'''


def save_maps(text, path):
    if path == FOLDER + 'bgsloadformbuffer.cpp':
        return form_buffer(text)
    if path == FOLDER + 'bgssaveloadhistory.cpp':
        return GLOBAL + edit(text, 'void BGSSaveLoadHistory_Destroy(unsigned char flags)',
                             'void BGSSaveLoadGlobalData::RevertGlobalData(unsigned char flags)')
    if path == FOLDER + 'bgsloadgamebuffer.cpp':
        text = block(text, 'struct SaveGameLoader\n', '// @fnv 0x0084c2a0', GLOBAL)
        return edit(text, 'SaveGameLoader::RevertGlobalDataRange(uiIndex, &lgb, flag);',
                    'BGSSaveLoadGlobalData::RevertGlobalDataRange(uiIndex, &lgb, flag != 0);') + BASE_VIRTUALS
    if path == FOLDER + 'bgssaveloadglobaldata.cpp':
        return block(text, 'class BGSSaveLoadGlobalData // src:', 'void __cdecl LogWarning(', GLOBAL)
    if path != SAVE:
        return text
    text = edit(text, '''namespace fnv_0084a840 {
void __cdecl BGSSaveLoadHistory_Destroy(unsigned char);
}  // namespace fnv_0084a840''', GLOBAL)
    text = edit(text, 'void __cdecl FUN_0084c270(unsigned int);\n', '')
    text = edit(text, 'fnv_0084a840::BGSSaveLoadHistory_Destroy(1);', 'BGSSaveLoadGlobalData::RevertGlobalData(1);')
    text = edit(text, 'FUN_0084c270(0);', 'BGSSaveLoadGlobalData::RevertGlobalData(0);')
    # 004B9BA0 / 006B7F20 follow the chain before scanning later buckets.
    # 00438AF0 uses the map's own ClearValue and DeleteItem slots; do not
    # create a scalar map or swap out the existing pointer allocator.
    text = block(text, 'void BGSSaveLoadGame::ClearFormChanges()', '// @fnv 0x0084a620', DRAIN)
    text = edit(text, '#include "fnv_deferred_save.h"', '''#include "fnv_deferred_save.h"
#include "NiTMapStorage.inl"
extern TES* g_TES;
TESForm* __cdecl TESForm_GetFormByNumericID(unsigned int);''')
    # The three private symbols are all the world singleton 011DEA10.
    for scope in ('00849d00', '008492b0', '00848e70'):
        a = text.index('namespace fnv_' + scope + ' {')
        b = text.index('}  // namespace fnv_' + scope, a)
        text = text[:a] + edit(text[a:b], 'extern TES* g_TES;\n', '') + text[b:]

    # Keep each other field/method view local. Only 004839C0 (ID lookup)
    # and 00401170 (unsigned type at +4) have been matched across these calls.
    text = edit(text, 'void* __cdecl _GetFormByNumericID(unsigned int);\n', '')
    text = edit(text, '(TESForm*)_GetFormByNumericID(aiFormID)', '::TESForm_GetFormByNumericID(aiFormID)')
    text = edit(text, 'extern TESForm* __cdecl TESForm_GetFormByNumericID(unsigned int);\n', '')
    text = edit(text, 'fnv_00848e70::TESForm_GetFormByNumericID(form)', '::TESForm_GetFormByNumericID(form)')
    for decl in ('W20Form* ', 'FormExtra* __cdecl ', 'Form84* __cdecl '):
        text = edit(text, decl + 'TESForm_GetFormByNumericID(unsigned int);\n', '')
    for cls, scope, arg in (('W20Form', 'fnv_00847850::', 'j'),
                            ('FormExtra', '', 'index'),
                            ('Form84', 'fnv_0084ab20::', 'fid'),
                            ('Form84', 'fnv_0084ab20::', 'fm'),
                            ('Form84', 'fnv_0084ab20::', '(unsigned int)info2.f00')):
        text = edit(text, f'= {scope}TESForm_GetFormByNumericID({arg});',
                    f'= reinterpret_cast<{cls}*>(::TESForm_GetFormByNumericID({arg}));')
    for old, value, count in (
            ('((FormTypeOps*)current)->FNV_GetFormType()', 'current', 1),
            ('FNV_GetFormType(apForm)', 'apForm', 3),
            ('((TESFormH*)pspace)->GetFormType()', 'pspace', 1),
            ('form->FNV_GetFormType()', 'form', 1),
            ('form_->FUN_00401170()', 'form_', 3),
            ('form->FUN_00401170()', 'form', 1),
            ('formT->FUN_00401170()', 'formT', 1),
            ('formX->FUN_00401170()', 'formX', 1)):
        text = edit(text, old, f'reinterpret_cast<const TESForm*>({value})->GetFormType()', count)
    return use_form_buffer(text)
