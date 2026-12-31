"""Win32 011C4104: self-damage is an unsigned rate keyed by a reference."""
from x86_doors import block, edit
from x86_menu_requests import GLOBAL, INIT

DECL = '#include "fnv_win32_damage_map.h"\n'
TASK = 'src/fallout/misc/taskqueueinterface.cpp'
OWNER = 'src/fallout_shared/bgsdestructibleobjectform.cpp'
STAGE = 'src/staging/blk_00460000_od.cpp'


def task(text):
    old = 'NiTMapBase<DFALL<NiTMapItem<unsigned int, CombatThreatRecord*> >, unsigned int, CombatThreatRecord*>*'
    text = edit(text, old, 'SelfDamageMap*', 2)
    text = edit(text, 'CombatThreatRecord* pValue;', 'unsigned pValue;')
    text = edit(text, 'unsigned int uiKey = 0;\n            state.pMap->GetNext', 'TESObjectREFR* uiKey = nullptr;\n            state.pMap->GetNext')
    text = edit(text, 'if (uiKey == reinterpret_cast<unsigned int>(state.ref))', 'if (uiKey == state.ref)')
    text = block(text, '// the map object is a concrete NiTMap (NiTMapBase is abstract)\nextern NiTMap<unsigned int, CombatThreatRecord*> DAT_011c4104;',
                 'struct WrapperShell;', '''// @fnv 0x0087ce70
SelfDamageMap* __cdecl BGSDestructibleObjectForm_GetDestructibleObjects()
{
    return &g_011c4104;
}

''')
    return DECL + '#include "NiTMapIteration.inl"\n' + text


def object_form(text):
    text = edit(text, 'QueueReferenceFloatTask(ref, damage, true);',
                'QueueUpdateDestructibleObject(ref, damage, true);')
    text = edit(text, '        TESForm* ref = 0;\n        unsigned int value = 0;', '        TESObjectREFR* ref = nullptr;\n        unsigned int value = 0;')
    text = edit(text, 'g_011c4104.GetNext(pIterPos, (TESFile*&)ref, (BGSReconstructFormsInFileMap*&)value);',
                'g_011c4104.GetNext(pIterPos, ref, value);')
    text = edit(text, 'g_011c4104.RemoveAt(reinterpret_cast<TESFile*>(apRef));',
                'g_011c4104.RemoveAt(reinterpret_cast<TESObjectREFR*>(apRef));', 3)
    text = edit(text, 'g_011c4104.SetAt(reinterpret_cast<TESFile*>(apRef), reinterpret_cast<BGSReconstructFormsInFileMap*>(aiSelfDamage));',
                'g_011c4104.SetAt(reinterpret_cast<TESObjectREFR*>(apRef), aiSelfDamage);')
    return DECL + '#include "NiTMapIteration.inl"\n' + text


def staged(text):
    # The vtables at 0101A8FC and 0101A91C are now supplied by the
    # concrete NiTMap and its base. Keep unrelated maps in this unit.
    for start, end in (
            ('struct FUN_004791f0_holder\n', 'struct FUN_00573eb0_Class\n'),
            ('struct FUN_004792c0_Class\n', 'struct FUN_0045d930_class\n'),
            ('struct FUN_004792f0_Class : FUN_004792c0_Class', 'BGSImpactDataSet* BGSImpactDataSet::ms_pImpactDataSet;'),
            ('struct FUN_004791f0_holder2\n', 'struct FUN_0047b470_This\n'),
            ('class B479260MapBase\n', '// @fnv 0x0047ea70'),
            ('struct GlobalObject_00479190\n', 'class DestructionExtra\n'),
            ('struct DMap\n', 'struct DSetting\n')):
        text = block(text, start, end, '')
    text = edit(text, 'extern int DAT_0101a91c;\n', '')
    text = edit(text, 'extern DMap g_011c4104;\n', '')
    text = edit(text, 'g_011c4104.SetAt(apRef, oldIndex);',
                'g_011c4104.SetAt(reinterpret_cast<TESObjectREFR*>(apRef), static_cast<unsigned>(oldIndex));')
    return DECL + edit(text, 'g_011c4104.RemoveAt(apRef);', 'g_011c4104.RemoveAt(reinterpret_cast<TESObjectREFR*>(apRef));')


def damage_map(text, path):
    if path == GLOBAL:
        text = block(text, 'class GlobalObject_00479190\n', 'class GlobalObject_0048f200\n', '')
        return DECL + edit(text, 'extern GlobalObject_00479190 g_011c4104;\n', '')
    if path == INIT:
        return edit(text, 'GlobalObject_00479190 g_011c4104(37);', '''#include "NiTMapStorage.inl"
template void NiTMapBase<DFALL<NiTMapItem<TESObjectREFR*, unsigned>>, TESObjectREFR*, unsigned>::SetAt(
    TESObjectREFR*, unsigned);
template bool NiTMapBase<DFALL<NiTMapItem<TESObjectREFR*, unsigned>>, TESObjectREFR*, unsigned>::RemoveAt(TESObjectREFR*);
SelfDamageMap g_011c4104(37);''')
    if path == TASK:
        return task(text)
    if path == OWNER:
        return object_form(text)
    if path == OWNER[:-4] + '_decls.h':
        text = block(text, '// pdb: class TaskQueueInterface, size', 'extern unsigned char DAT_01183108;',
                     '#include "fnv_native_task_interface.h"\n\n')
        return edit(text, 'extern BGSReconstructFormsInAllFilesMap g_011c4104;', DECL)
    if path == STAGE:
        return staged(text)
    return text
