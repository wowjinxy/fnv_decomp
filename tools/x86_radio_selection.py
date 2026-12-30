"""Win32 active station selection, tuning and shared save/load storage."""
from x86_doors import block, edit
from x86_media_playback import SCRIPTS, VARIANT
from x86_radio_receivers import INIT
from x86_radio_stations import RADIO

MAP = 'src/fallout/interface/menus/mapmenu.cpp'
HEADER = '#include "fnv_win32_radio_station.h"\n'
STORAGE = '''FalloutRadio::RadioStationState* DAT_011dd42c;
bool DAT_011dd434;
unsigned char DAT_011dd437;
char DAT_011dd448[260];
'''
LOOKUP = '''FalloutRadio::RadioStationState* __cdecl FalloutRadio_GetActiveStation(TESBoundObject* requested)
{
    if (DAT_011dd436)
        return nullptr;
    FalloutRadio::RadioStationState* found = nullptr;
    unsigned int range = 0;
    for (auto* node = &DAT_011dd554; node && !node->IsEmpty(); node = node->GetNext())
    {
        if (requested == node->GetItem()->form->GetObjectReference())
        {
            if (!found || (found->form->GetDisabled() && !node->GetItem()->form->GetDisabled()) ||
                (range == 0 && node->GetItem()->form->GetRadioRangeType() != 0) ||
                (range != 1 && node->GetItem()->form->GetRadioRangeType() == 1))
            {
                found = node->GetItem();
                range = found->form->GetRadioRangeType();
            }
        }
    }
    return found;
}'''

def radio_selection(s, path):
    if path == VARIANT:
        s = edit(s, 'extern FalloutRadio::RadioStationState* DAT_011dd42c;\n', HEADER)
        return edit(s, 'extern bool DAT_011dd434;\n', '')
    if path == MAP:
        s = HEADER + edit(s, 'extern bool DAT_011dd434;\n', '')
        s = edit(s, 'extern "C" unsigned int DAT_011dd42c;\n', '')
        s = edit(s, 'return DAT_011dd42c;', 'return reinterpret_cast<unsigned int>(::DAT_011dd42c);')
        s = edit(s, 'extern unsigned int __cdecl GetPipboyRadio();\n', '')
        s = edit(s, 'fnv_0079bea0::GetPipboyRadio()', '::GetPipboyRadio()', 2)
        return edit(s, 'void FalloutRadio_TunePipboyToStation(TESObjectREFR*, bool);\n', '')
    if path == SCRIPTS:
        s = edit(s, 'void __cdecl FalloutRadio_TunePipboyToStation(void*, bool);\n', '')
        s = edit(s, 'extern unsigned char DAT_011dd437;\n', '')
        return HEADER + s
    if path != RADIO:
        return s
    s = edit(s, 'extern unsigned int DAT_011dd42c;\nextern bool DAT_011dd434;\n',
             HEADER + STORAGE + 'FalloutRadio::RadioStationState* __cdecl FalloutRadio_GetActiveStation(TESBoundObject*);\n')
    for decl in ('extern unsigned char DAT_011dd437;', 'extern bool DAT_011dd448;',
                 'extern unsigned int DAT_011dd448;', 'unsigned int __fastcall BGSSaveFormBuffer_GetForm(void* pForm);',
                 'bool __fastcall FUN_00440da0(void* pForm);',
                 'unsigned int __fastcall TESObjectREFR_GetRadioStationRangeType(void* pForm);',
                 'void __cdecl FalloutRadio_TunePipboyToStation(void* apTargetStation, bool abForceStationUpdate);'):
        s = edit(s, decl + '\n', '')
    s = edit(s, 'extern char DAT_011dd448[260];\n', '', 2)
    s = edit(s, '::fnv_00832240::DAT_011dd448', '::DAT_011dd448')
    s = edit(s, 'DAT_011dd448 = false;', 'DAT_011dd448[0] = 0;')
    s = edit(s, 'SaveString(&DAT_011dd448, 0)', 'SaveString(DAT_011dd448, 0)')
    start = s.index('FalloutRadio::RadioReceiver* __cdecl FalloutRadio_GetActiveStation(')
    s = s[:start] + LOOKUP + s[s.index('\n}', start)+2:]
    # 008368B0 stores the looked-up base; 00836AF0 resolves it once.
    s = edit(s, 'DAT_011dd42c = (unsigned int)f;',
             'DAT_011dd42c = reinterpret_cast<FalloutRadio::RadioStationState*>(f);')
    s = edit(s, 'reinterpret_cast<unsigned int>(GetRadioConversation(reinterpret_cast<BGSTalkingActivator*>(DAT_011dd42c)))',
             'FalloutRadio_GetActiveStation(reinterpret_cast<TESBoundObject*>(DAT_011dd42c))')
    s = edit(s, 'reinterpret_cast<unsigned int>(GetRadioConversation(reinterpret_cast<BGSTalkingActivator*>(DAT_011dd430)))',
             'reinterpret_cast<unsigned int>(FalloutRadio_GetActiveStation(reinterpret_cast<TESBoundObject*>(DAT_011dd430)))')
    s = edit(s, '(*(RadioForm**)DAT_011dd42c)->BGSSaveFormBuffer_GetForm()',
             'reinterpret_cast<unsigned int>(DAT_011dd42c->form->GetObjectReference())')
    s = edit(s, '(*(RadioForm**)DAT_011dd430)->BGSSaveFormBuffer_GetForm()',
             'reinterpret_cast<unsigned int>(reinterpret_cast<FalloutRadio::RadioStationState*>(DAT_011dd430)->form->GetObjectReference())')
    s = edit(s, 'DAT_011dd42c == (unsigned int)station',
             'DAT_011dd42c == reinterpret_cast<FalloutRadio::RadioStationState*>(station)')
    s = edit(s, 'reinterpret_cast<FalloutRadio::RadioStationState*>(DAT_011dd42c)', 'DAT_011dd42c', 8)
    s = edit(s, 'FalloutRadio_UpdateStation((FalloutRadio::RadioStationState*)DAT_011dd42c);',
             'FalloutRadio_UpdateStation(DAT_011dd42c);')
    s = block(s, 'struct FNVHelper00835b90\n', '// Returns false if DAT_011dd436', '')
    s = edit(s, 'FalloutRadio::RadioConversation* pstation;', 'FalloutRadio::RadioStationState* pstation;')
    s = edit(s, 'FalloutRadio::GetRadioConversation(((FNVHelper00835b90*)apTargetStation)->_FNV_GetObjectReference())',
             '::FalloutRadio_GetActiveStation(apTargetStation->GetObjectReference())')
    s = edit(s, '((FUN_00833040_shell*)((char*)pstation + 4))->IsFlag20Set()', 'pstation->station.IsFlag20Set()')

    # Tune, broadcast and map access all see the placed station pointer.
    s = block(s, 'namespace fnv_00832240 {', '// @fnv 0x00832240',
              INIT + '\nextern "C" void* __cdecl memset(void*, int, unsigned int);\n')
    i = s.index('bool FalloutRadio_TunePipboyToStation(RefView*')
    end = s.index('}  // namespace fnv_00832240', i)
    tune = s[i:end]
    tune = edit(tune, 'RefView* apTargetStation', 'TESObjectREFR* apTargetStation')
    tune = edit(tune, 'ourMemset(DAT_011dd448, 0, 260)', '::memset(DAT_011dd448, 0, sizeof DAT_011dd448)')
    tune = edit(tune, '(RefView*)list->GetItem()', 'list->GetItem()')
    tune = edit(tune, 'g_011dd42c', 'DAT_011dd42c', 10)
    tune = edit(tune, '->sub.', '->station.', 4)
    tune = edit(tune, '->BGSSaveFormBuffer_GetForm()', '->GetObjectReference()', 3)
    tune = edit(tune, 'CreateRadioStationState(apTargetStation, 0)',
                'fnv_00832cb0::CreateRadioStationState(apTargetStation, nullptr)')
    s = s[:i] + tune + s[end+len('}  // namespace fnv_00832240'):]
    s = edit(s, 'struct Station;\n', '')
    s = block(s, 'struct Activator\n', 'struct SoundForm\n', '')
    s = block(s, 'struct Station\n', 'struct Player\n', '')
    s = edit(s, 'DAT_011dd42c->state.', 'DAT_011dd42c->station.', 24)
    return edit(s, 'DAT_011dd42c->form->TESObjectREFR_GetFullName()', 'DAT_011dd42c->form->GetFullName()')
