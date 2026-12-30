"""PC inventory temporary reference 011C6444: one slot from load to clear."""
from x86_doors import block, edit
from x86_reference_script import INVENTORY
from x86_ref_orientation import SHARED

LOAD = SHARED + 'extradatalist_rtti_variant.cpp'
EXTRA = SHARED + 'extradataobjects.cpp'
CLEAR = SHARED + 'tesdatahandler.cpp'
ACCESS = '''// PC 011C6444 is zero-initialized storage, not a character buffer.
static TESObjectREFR* inventoryTempRef;

// @fnv 0x0042ce00
TESObjectREFR* InventoryChanges::GetTempRef()
{
    return inventoryTempRef;
}

// @fnv 0x004c1c40
void InventoryChanges::KillTempRef()
{
    delete inventoryTempRef;
    inventoryTempRef = nullptr;
}

'''


def inventory_temp(s, path):
    if path == INVENTORY:
        s = block(s, 'struct DAT_011c6444_type\n', '// 0x00474a40 selects form type', ACCESS)
        s = edit(s, 'DAT_011c6444 = (DAT_011c6444_type*)new TESObjectREFR;', 'inventoryTempRef = new TESObjectREFR;')
        s = edit(s, '((TESForm*)DAT_011c6444)->NotifySaveLoadGameOfFormChange();',
                 'inventoryTempRef->TESForm::NotifySaveLoadGameOfFormChange();')
        s = edit(s, 'reinterpret_cast<TESObjectREFR*>(DAT_011c6444)', 'inventoryTempRef')
        return edit(s, 'DAT_011c6444', 'inventoryTempRef', 9)
    if path == SHARED + 'inventorychanges_ctxr_variant.cpp':
        return block(s, 'struct DAT_011c6444_type\n', 'struct FUN_00474a40\n', '')
    if path == 'include/ExtraSecuritronFace.h':
        return edit(s, '    static char* GetPersonality();\n', '')
    if path == EXTRA:
        s = edit(s, 'extern char* DAT_011c6444;\n', '')
        return block(s, '// @fnv 0x0042ce00\nchar* ExtraSecuritronFace::GetPersonality()', '// @fnv 0x00517360', '')
    if path == LOAD:
        s = edit(s, 'void* __cdecl GetScriptOwner();                                   // 0x42ce00\n', '')
        return edit(s, 'apLoadGameBuffer->SetForm(GetScriptOwner());',
                    'apLoadGameBuffer->SetForm(InventoryChanges::GetTempRef());')
    if path == CLEAR:
        s = edit(s, 'void xFUN_004c1c40();\n', '')
        return edit(s, '    xFUN_004c1c40();', '    InventoryChanges::KillTempRef();')
    return s
