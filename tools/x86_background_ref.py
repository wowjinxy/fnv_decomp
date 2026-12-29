"""Restore the PC background scene lookup and cell reference list operations."""
from x86_doors import block, edit
from x86_projectile_list import LISTS

REF = 'src/fallout_shared/tesobjectrefr.cpp'
LOADER = 'src/fallout_shared/modelloader.cpp'
INVENTORY = 'src/fallout_shared/inventorychanges.cpp'
THREADS = 'src/fallout/ai/ailineartaskthreadmanager.cpp'
MOBILE = 'src/fallout/ai/mobileobject.cpp'
HEADER = '#include "fnv_win32_background_ref.h"\n'


def background_ref(text, path):
    if path == LISTS:
        return edit(text, 'template class BSSimpleList<TESObjectREFR*>;', '''// @fnv 0x005f65d0
template<> bool BSSimpleList<TESObjectREFR*>::IsInList(TESObjectREFR*& item)
{
    const auto* node = this;
    while (node && node->m_item != item)
        node = node->m_pkNext;
    return node != nullptr;
}

// @fnv 0x00905330
template<> void BSSimpleList<TESObjectREFR*>::Remove(TESObjectREFR* const& item)
{
    RemoveSourceItem(this, item);
}
template class BSSimpleList<TESObjectREFR*>;''')
    if path == LOADER:
        text = edit(text, 'void __cdecl TESObjectREFR_SetBackgroundLoadingRef(void*, void*);\n'
                    'void __cdecl TESObjectREFR_ClearBackgroundLoadingRef();\n', '')
        return HEADER + block(text, 'extern __declspec(thread) void* DAT_00441780_264;',
                              '#include "../../include/MEM_CONTEXT.h"', '''namespace FnvLoading {
__declspec(thread) Scene current;
}

// @fnv 0x00441780
void __cdecl TESObjectREFR_SetBackgroundLoadingRef(void* reference, void* node)
{
    FnvLoading::current.reference = reference;
    FnvLoading::current.node = static_cast<NiAVObject*>(node);
}

// @fnv 0x004417c0
void __cdecl TESObjectREFR_ClearBackgroundLoadingRef()
{
    FnvLoading::current.reference = nullptr;
    FnvLoading::current.node = nullptr;
}

''')
    if path == THREADS:
        return HEADER + block(text, '__declspec(thread) int DAT_tls_0264;', 'struct ArrHelper', '''// @fnv 0x0047b200
void* __cdecl TESObjectREFR_GetBackgroundLoadingRef()
{
    return FnvLoading::current.reference;
}

''')
    if path == INVENTORY:
        return HEADER + edit(text, 'EquipActor* __cdecl TESObjectREFR_GetBackgroundLoadingRef();\n', '')
    if path == REF:
        for declaration in ('Actor79* TESObjectREFR_GetBackgroundLoadingRef();',
                            'void TESObjectREFR_SetBackgroundLoadingRef(Reference*, Scene*);',
                            'void TESObjectREFR_ClearBackgroundLoadingRef();'):
            text = edit(text, declaration + '\n', '')
        text = block(text, 'namespace fnv_0043fcd0 {', '}  // namespace fnv_0043fcd0', '')
        return HEADER + '#include <cstddef>\n#include <cstring>\n' + edit(text, '}  // namespace fnv_0043fcd0', '''
static_assert(offsetof(TESObjectREFR, pLoadedData) == 0x64);

// @fnv 0x0043fcd0
NiAVObject* TESObjectREFR::Get3D()
{
    if (this == FnvLoading::current.reference)
        return FnvLoading::current.node;
    if (!pLoadedData)
        return nullptr;
    // 00559450 borrows the pointer in the opaque record's first scene slot.
    NiAVObject* node;
    std::memcpy(&node, reinterpret_cast<const char*>(pLoadedData) + 0x14, sizeof(node));
    return node;
}

NiAVObject* TESObjectREFR::Get3DSimple()
{
    return Get3D();
}''')
    if path == MOBILE:
        begin = text.index('namespace fnv_009334b0 {')
        end = text.index('}  // namespace fnv_009334b0', begin)
        body = text[begin:end]
        body = block(body, 'struct MobileStandIn\n', 'extern ModelLoader* g_modelLoader;', '')
        body = edit(body, 'extern BGSSaveLoadGame* g_BGSSaveLoadGame;\n', '')
        body = edit(body, 'g_thePlayer->', '::_g_thePlayer->')
        body = edit(body, '((MobileStandIn*)this)->GetCurrentProcessLevel()', 'GetCurrentProcessLevel()')
        body = edit(body, '((MobileStandIn*)this)->GetTarget()', 'pParentCell')
        body = edit(body, '((MobileStandIn*)this)->GetReferenceType()', 'Get3D()')
        body = edit(body, '((CellStandIn*)pTargetCell)->', 'pTargetCell->')
        body = edit(body, 'BGSSaveLoadGame_GetSaveGameLoading()', 'GetSaveGameLoading()')
        return text[:begin] + '''#include "../../../include/TESObjectCELL.h"
extern BGSSaveLoadGame* g_BGSSaveLoadGame;
extern TES* g_TES;
static_assert(offsetof(TESObjectREFR, pParentCell) == 0x40);
''' + body + text[end:]
    return text
