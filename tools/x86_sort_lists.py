"""Win32 list counts and pointer swaps in the class/race startup sorts."""
from x86_doors import edit


def sort_lists(s, relative):
    if relative == 'src/fallout_shared/tesdatahandler.cpp':
        s = edit(s, 'int __fastcall GetSimpleListSize(const void*);\n', '')
        for name in ('pClassList', 'pRaceList'):
            s = edit(s, f'GetSimpleListSize({name})', f'{name}->ItemsInList()')
    elif relative == 'src/staging/blk_00960000_od.cpp':
        # PlayerCharacter::notes at +0x5e4 uses the same folded count, not race items.
        s = edit(s, 'struct FUN_00966a50_Class\n', 'class BGSNote;\nstruct FUN_00966a50_Class\n')
        s = edit(s, 'BSSimpleList<TESRace*>*>(reinterpret_cast<char*>(this) + 0x5e4)',
                 'BSSimpleList<BGSNote*>*>(reinterpret_cast<char*>(this) + 0x5e4)')
    elif relative == 'src/bscore/bssimplelist.cpp':
        for kind in ('TESClass', 'TESRace', 'BGSNote'):
            instantiation = f'template class BSSimpleList<{kind}*>;'
            methods = f'''// 0x005ae380: count occupied slots, including those past a hole.
template <> unsigned int BSSimpleList<{kind}*>::ItemsInList()
{{
    unsigned int count = 0;
    auto* node = this;
    while (node)
    {{
        if (node->GetItem())
            ++count;
        node = node->GetNext();
    }}
    return count;
}}

'''
            if kind != 'BGSNote':
                methods += f'''// 0x00726c60: a null pointer is not a request to clear this node.
template <> void BSSimpleList<{kind}*>::SetItem({kind}* const& item)
{{
    if (!item)
        return;
    m_item = item;
}}

'''
            s = edit(s, instantiation, methods + instantiation)
    return s
