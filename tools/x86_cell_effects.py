"""PC 9740A0 / 868490: remove cell effects without losing their queued reference."""
from pathlib import Path

from x64_startup_tes_files import port_tes_files
from x86_cell_eviction import HANDLER
from x86_doors import block, edit
from x86_projectile_list import AI, LISTS

GARBAGE = 'src/fallout/misc/garbagecollector.cpp'
PACKET = 'src/fallout/misc/garbagecollector_packet.h'
EFFECT = 'src/fallout_shared/tempeffects/bstempeffect.cpp'


def effect_list():
    # Instantiate in the game, not BSCore: these nodes release NiRefObjects.
    # Share the native list bodies, including the typed removal routine.
    original = Path(__file__).resolve().parents[1] / LISTS
    lists = port_tes_files(original.read_text(encoding='latin1'), LISTS)
    methods = []
    for name in ('GetItem', 'GetNext', 'IsEmpty', 'RemoveHead', 'RemoveAll', '~BSSimpleList'):
        pos = lists.index('BSSimpleList<T>::' + name + '(')
        start = lists.rindex('template <class T>', 0, pos)
        methods.append(lists[start:lists.index('\n}', pos) + 2])
    start = lists.index('template<class T> void RemoveSourceItem(')
    methods.append(lists[start:lists.index('\n}', start) + 2])
    return '\n'.join(methods) + '''
using TempEffectPtr = NiPointer<BSTempEffect>;
using TempEffectList = BSSimpleList<TempEffectPtr>;
static_assert(sizeof(TempEffectList) == 8 && offsetof(TempEffectList, m_pkNext) == 4);
template TempEffectPtr& TempEffectList::GetItem();
template TempEffectList* TempEffectList::GetNext();
template bool TempEffectList::IsEmpty();
template void TempEffectList::RemoveHead();
template<> void TempEffectList::Remove(const TempEffectPtr& item)
{
    RemoveSourceItem(this, item);
}
'''


def cell_effects(text, path):
    if path == 'include/ProcessLists.h':
        text = edit(text, 'class TESObjectREFR;', 'class TESObjectCELL;\nclass TESObjectREFR;')
        return edit(text, '    void RegisterTempEffect(BSTempEffect*);',
                    '    void RegisterTempEffect(BSTempEffect*);\n    void RemoveTempEffectsForCell(TESObjectCELL*);')
    if path == EFFECT:
        return ('''#define FNV64_NIPOINTER_INLINE_BODIES
#include "../../../include/NiPointer.h"
#include "../../../include/BSSimpleList.h"
''' + text + '\n' + effect_list())
    if path == GARBAGE:
        text = edit(text, 'void __cdecl GarbageCollector_Add(int apEffect)',
                    'void GarbageCollector::Add(BSTempEffect* apEffect)')
        text = edit(text, 'GO p(apEffect);', 'NiPointer<BSTempEffect> p(apEffect);', 2)
        return edit(text, 'Add(reinterpret_cast<const NiPointer<BSTempEffect>&>(p))', 'Add(p)', 2)
    if path == PACKET:
        return edit(text, '    static void Remove(TESObjectREFR* apRef);',
                    '    static void Remove(TESObjectREFR* apRef);\n    static void Add(BSTempEffect*);')
    if path == HANDLER:
        text = block(text, 'struct DeletionQueueMethods\n', 'void __cdecl BSTaskThread_SetPauseSleepEnabled(', '')
        text = edit(text, '#include "../../include/TESDataHandler.h"', '''#include "../../include/TESDataHandler.h"
#include "../../include/ProcessLists.h"
extern ProcessLists g_processLists;''')
        text = edit(text, 'DAT_011e0e80.ProcessLists_RemoveReference(actor, 3);',
                    '::g_processLists.ProcessLists_RemoveReference(actor, 3);')
        return edit(text, 'reinterpret_cast<DeletionQueueMethods*>(&DAT_011e0e80)->ProcessLists_RemoveTempEffectsForCell(apCell);',
                    '::g_processLists.RemoveTempEffectsForCell(cell);')
    if path != AI:
        return text
    text = block(text, 'struct TempEffectCellAccess : public BSTempEffect\n',
                 '// Drops every temp effect / magic effect', '''\
static_assert(offsetof(ProcessLists, m_kTemporaryEffectList) == 0x58);
static_assert(offsetof(ProcessLists, m_kTemporaryEffectList2) == 0x60);
static_assert(offsetof(BSTempEffect, pCell) == 0x0c);
static_assert(offsetof(ProcessLists, m_kMobileObjectProcessList) == 4);

// @fnv 0x0096d470
void ProcessLists::ProcessLists_RemoveReference(MobileObject* object, int level)
{
    m_kMobileObjectProcessList.RemoveActor(object, level);
}

''')
    start = text.index('void ProcessListsCellAccess::ProcessLists_RemoveTempEffectsForCell(')
    end = text.index('\n}', start)
    body = text[start:end].replace('ProcessListsCellAccess::ProcessLists_RemoveTempEffectsForCell(',
                                   'ProcessLists::RemoveTempEffectsForCell(')
    for name, it in [('pEffect', 'pIter6'), ('pMEffect', 'pMIter')]:
        body = edit(body, f'TempEffectCellAccess* {name} = static_cast<TempEffectCellAccess*>((BSTempEffect*){it}->GetItem());',
                    f'BSTempEffect* {name} = {it}->GetItem();')
    body = edit(body, '->GetParentCell()', '->pCell', 2)
    body = edit(body, '->SetParentCell(0);', '->pCell = nullptr;', 2)
    return text[:start] + body + text[end:]
