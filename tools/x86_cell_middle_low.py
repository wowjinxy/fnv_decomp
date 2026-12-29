"""Win32 cell processing and the extra-list cache shared by its two paths."""
from pathlib import Path

from x86_atomic_exchange import EXTRA
from x86_cell_eviction import HANDLER
from x86_doors import block, edit

INIT = 'src/generated/global_object_initializers.cpp'
CELL_EXTRA = 'src/fallout_shared/extradatacell.cpp'
CELL_RTTI = 'src/fallout_shared/tesobjectcell_rtti_variant.cpp'
REF = 'src/fallout_shared/tesobjectrefr.cpp'
SAVE = 'src/fallout_shared/extradatalist_rtti2_variant.cpp'
NATIVE = Path(__file__).with_name('x64')


def native_lists():
    # The baseline file is also used by x64. Only x86 owns the PC cache.
    text = (NATIVE / 'fnv_native_tes_extra_list.inl').read_text(encoding='latin1')
    text = block(text, 'std::recursive_mutex& NativeExtraListLock()', 'void SetPresent(', '')
    text = block(text, 'BSExtraData* BaseExtraList::GetExtraData(unsigned char type) const\n',
                 'BSExtraData* ExtraDataList::GetExtraData(', '#include "fnv_win32_extra_remove.inl"\n')
    text = block(text, 'void BaseExtraList::RemoveExtra(unsigned char type)\n',
                 'void BaseExtraList::RemoveExtra(unsigned type)', '')
    text = edit(text, 'bool BaseExtraList::HasExtraData(unsigned char type) { return GetExtraData(type) != nullptr; }\n', '')
    text = edit(text, 'const std::lock_guard<std::recursive_mutex> guard(NativeExtraListLock());',
                'const ExtraListGuard guard;', 16)
    text = edit(text, '    auto* head = list.pHead;',
                '    BaseExtraList_ClearLastExtraAll(&list);\n    auto* head = list.pHead;')
    return edit(text, '    const bool reconstructing =',
                '    BaseExtraList_ClearLastExtraAll(this);\n    const bool reconstructing =')


def extra_list(text):
    text = block(text, 'extern int DAT_011c38e4;\n\n__declspec(thread) int tls_pad0;',
                 '// Returns true when aeType', '#include "fnv_win32_extra_cache.inl"\n\n')
    text = block(text, 'void __cdecl ResetTlsBufferIfStale();', '#include "fnv_win32_scene_lock.h"', '')
    text = block(text, 'namespace fnv_0040f900 {', 'namespace fnv_0041b4b0 {', '')
    text = block(text, 'namespace s40fa40 {', 'namespace fnv_004183e0 {', '')
    text = block(text, 'namespace fnv_00410220 {', 'namespace fnv_00411b00 {', '')
    text = block(text, 'extern int DAT_011c38e4;\nextern RecursiveSpinLock g_011c3920;',
                 'struct FUN_004120b0_shell', '')
    text = block(text, 'struct RemoveExtraList : public BaseExtraList', 'struct CopyableExtraList', '')
    text = block(text, 'struct XLock\n', 'struct XList\n', '')
    text = edit(text, '''    DAT_011c3920.Enter(reinterpret_cast<const char*>(DAT_01014320) /* BaseExtraList::RemoveAllDefault() */);
    BaseExtraList_ClearLastExtraAll(this);''', '''    const ExtraListGuard guard("BaseExtraList::RemoveAllDefault()");
    BaseExtraList_ClearLastExtraAll(reinterpret_cast<BaseExtraList*>(this));''')
    text = edit(text, '    DAT_011c3920.Leave();\n', '')
    text = edit(text, '((ExtraCopyLock*)&DAT_011c3920)->BSSpinLock_Lock(', '::g_011c3920.Lock(')
    text = edit(text, '((ExtraCopyLock*)&DAT_011c3920)->BSSpinLock_Unlock();', '::g_011c3920.Unlock();')
    text = edit(text, 'extern Lock DAT_011c3920;\n', '')
    text = edit(text, 'extern ProfQ DAT_011c3920;\n', '')
    text = extra_lock_calls(text, 2)
    return edit(text, '#include "fnv_native_tes_extra_list.inl"', native_lists())


def extra_lock_calls(text, count):
    # 412970, 422C40 and 4235E0: same ECX, same 40FBF0/40FBA0 pair.
    text = edit(text, 'DAT_011c3920.BSSpinLock_Lock(0);', '::g_011c3920.Lock(nullptr);', count)
    return edit(text, 'DAT_011c3920.BSSpinLock_Unlock();', '::g_011c3920.Unlock();', count)


def cell_middle_low(text, path):
    if path == INIT or path == 'include/original_global_object_initializers.h':
        text = edit(text, 'GlobalObject_0096a2d0 g_011c3920;', 'RecursiveSpinLock g_011c3920;')
        return '#include "RecursiveSpinLock.h"\n' + text
    if path == EXTRA:
        return extra_list(text)
    if path == SAVE:
        text = edit(text, 'extern SaveLock DAT_011c3920;\n', '')
        return '#include "RecursiveSpinLock.h"\nextern RecursiveSpinLock g_011c3920;\n' + extra_lock_calls(text, 1)
    if path == 'include/BaseExtraList.h':
        return edit(text, '    void RemoveExtra(unsigned char acType);', '''    BSExtraData* GetPrevExtraData(unsigned char type);
    void RemoveExtra(BSExtraData* extra, bool destroy);
    void RemoveExtra(unsigned char acType);''')
    if path == 'include/TESObjectCELL.h':
        return edit(text, '    bool GetLowestProcessMiddleLow();',
                    '    bool GetLowestProcessMiddleLow();\n    void SetLowestProcessToMiddleLow(bool enable);')
    if path == CELL_EXTRA:
        return block(text, 'extern int DAT_0101427c;', '// Initializes the image-space extra data',
                     '''#include "fnv_win32_middle_low.h"
// @fnv 0x0040f410
ExtraProcessMiddleLow::ExtraProcessMiddleLow() : BSExtraData(9), references(0)
{
}

''')
    if path == HANDLER:
        text = edit(text, '    void TESObjectCELL_SetLowestProcessToMiddleLow(bool);\n', '')
        return edit(text, 'apCell->TESObjectCELL_SetLowestProcessToMiddleLow(false);',
                    'cell->SetLowestProcessToMiddleLow(false);')
    if path == REF:
        text = block(text, 'struct EnableObject\n', 'struct Body\n', '')
        text = edit(text, '    EnableData* FUN_00568e50();\n', '')
        return edit(text, '''                if (FUN_00568e50() && FUN_00568e50()->DoorTeleportData_GetTeleportCell())
                    FUN_00568e50()->DoorTeleportData_GetTeleportCell()->TESObjectCELL_SetLowestProcessToMiddleLow(1);''',
                    '''                auto* door = reinterpret_cast<::TESObjectREFR*>(this);
                if (door->GetTeleport() && door->GetTeleport()->GetTeleportCell())
                    door->GetTeleport()->GetTeleportCell()->SetLowestProcessToMiddleLow(true);''')
    if path == CELL_RTTI:
        return middle_low(text)
    return text


def middle_low(text):
    text = block(text, 'struct FUN_0040f410 : BSExtraData\n', 'class RefX : public TESObjectREFR',
                 '''#include "fnv_win32_middle_low.h"
#include "ProcessLists.h"
extern ProcessLists g_processLists;

''')
    # In this native layout references is at 6C, not the PC's AC.
    # GetRefList_009604f0, insertion, removal and ChangeProcessLevel use it.
    text = edit(text, 'extern GlobalObject_0096d020 g_011e0e80;', '''static_assert(offsetof(TESObjectCELL, extraData) == 0x28);
static_assert(offsetof(TESObjectCELL, references) == 0x6c);
static_assert(offsetof(TESObjectCELL, referenceLock) == 0x80);
static_assert(offsetof(MobileObject, pCurrentProcess) == 0x68);''')
    start = text.index('void Cell3DReferenceAccess::TESObjectCELL_SetLowestProcessToMiddleLow(')
    end = text.index('\n}', start)
    body = text[start:end].replace('Cell3DReferenceAccess::TESObjectCELL_SetLowestProcessToMiddleLow(',
                                   'TESObjectCELL::SetLowestProcessToMiddleLow(')
    body = edit(body, 'FUN_0040f410', 'ExtraProcessMiddleLow', 3)
    body = edit(body, 'RefList548* position = reinterpret_cast<RefList548*>(GetRefList_009604f0());',
                'auto* position = &references;')
    body = edit(body, 'position->FUN_006815c0()', 'position->m_item', 2)
    body = edit(body, 'position->FUN_00726070()', 'position->m_pkNext')
    body = edit(body, '!mobile->FUN_00440da0() && mobile->FUN_008d8520() && mobile->FUN_00931850() == 3',
                '!static_cast<const TESForm&>(*mobile).GetDisabled() &&\n'
                '                mobile->GetCurrentAIProcess() && mobile->GetCurrentProcessLevel() == 3')
    body = edit(body, 'g_011e0e80.FUN_0096e870(mobile);', '::g_processLists.AddMobileObjectToList(mobile);')
    body = edit(body, 'static_cast<ExtraDataRemoval*>(static_cast<BaseExtraList*>(&extraData))->RemoveExtraData(extra, true);',
                'extraData.BaseExtraList::RemoveExtra(extra, true);')
    return text[:start] + body + text[end:]
