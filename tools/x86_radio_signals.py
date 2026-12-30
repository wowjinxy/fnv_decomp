"""Win32 radio range metadata and per-station signal state."""
from x86_doors import block, edit
from x86_radio_stations import RADIO

REF = 'src/fallout_shared/tesobjectrefr.cpp'
EXTRA = 'src/fallout_shared/extradatalist.cpp'
DATA = '#include "fnv_win32_radio_data.h"\n'
RANGES = '''#include "RADIO_RANGE_TYPE.h"
#include "fnv_win32_radio_data.h"

// @fnv 0x0056b140
TESObjectREFR* TESObjectREFR::GetExteriorRadioReference()
{
    auto* data = GetExtraData()->GetRadioData();
    return data && !data->m_iIntegerValue ? data->m_pRadioReference : nullptr;
}

// @fnv 0x0056b190
float TESObjectREFR::GetRadioStationRange()
{
    auto* data = GetExtraData()->GetRadioData();
    return data && !data->m_iIntegerValue ? data->fRadius : 0.0f;
}

// @fnv 0x0056b1d0
float TESObjectREFR::GetRadioStationStaticPercent()
{
    auto* data = GetExtraData()->GetRadioData();
    return data && !data->m_iIntegerValue ? data->m_fValueBeforeRadioReference : 0.0f;
}

// @fnv 0x0056b210
RADIO_RANGE_TYPE TESObjectREFR::GetRadioRangeType()
{
    auto* data = GetExtraData()->GetRadioData();
    return static_cast<RADIO_RANGE_TYPE>(data ? data->m_iIntegerValue : 0);
}
'''

FLAGS = '''static_assert(offsetof(FalloutRadio::RadioStationState, station) == 4);
static_assert(offsetof(FalloutRadio::RadioConversation, signalPower) == 0x11);
static_assert(offsetof(FalloutRadio::RadioConversation, signalFlags) == 0x14);
static_assert(sizeof(FalloutRadio::RadioConversation) == 0x18);

// @fnv 0x00834210
void FalloutRadio::RadioConversation::SetOutOfRange(bool lost)
{
    if (lost)
        signalFlags |= 4;
    else
        signalFlags &= ~4u;
}

// @fnv 0x00458b30
void FalloutRadio::RadioConversation::SetSignalPower(unsigned char power)
{
    signalPower = power;
}

'''


def radio_signals(s, path):
    if path == 'include/TESObjectREFR.h':
        return edit(s, '    float GetRadioStationRange();',
                    '    float GetRadioStationRange();\n    float GetRadioStationStaticPercent();')
    if path == 'include/ExtraDataList.h':
        s = edit(s, 'class ExtraRadioData;', 'class ExtraRadioData;\nstruct RadioReferenceData;')
        return edit(s, '    LockExtraData* GetLock();',
                    '    LockExtraData* GetLock();\n    RadioReferenceData* GetRadioData();')
    if path == EXTRA:
        s = block(s, '\n\nstruct RadioReferenceData\n{\n    void Copy(RadioReferenceData*);',
                  'struct FUN_00416b40_shell : public RadioReferenceData', '\n\n' + DATA)
        s = block(s, 'struct RadioReferenceData;\nstruct FUN_004182e0_shell', '// @fnv 0x004182e0', '')
        return edit(s, 'RadioReferenceData* FUN_004182e0_shell::ExtraDataList_GetRadioData()',
                    'RadioReferenceData* ExtraDataList::GetRadioData()')
    if path == REF:
        s = block(s, '}  // namespace fnv_0056b0b0\n\nstruct RadioReferenceData\n',
                  '}  // namespace fnv_0056b210\n', '}  // namespace fnv_0056b0b0\n\n' + RANGES)
        s = edit(s, '}  // namespace fnv_0056b210\n', '')
        return block(s, 'namespace fnv_0056b1d0 {', 'struct FUN_0056c760_Class', '')
    if path == 'include/FalloutRadio.h':
        s = edit(s, '    static void UpdateRadioConversations(bool);',
                 '    static void __cdecl UpdateStations(bool);')
        return edit(s, '        char padding[8];', '''        unsigned char reserved10;
        unsigned char signalPower;
        unsigned short reserved12;
        unsigned int signalFlags;

        void SetOutOfRange(bool lost);
        void SetSignalPower(unsigned char power);''')
    if path in ('src/generated/global_object_initializers.cpp', 'include/original_global_object_initializers.h'):
        for key in ('011dd580', '011dd5b0', '011dd62c'):
            decl = f'GlobalObject_0044f440 g_{key}'
            original = (f'extern {decl};\n' if path.startswith('include/') else
                        f'{decl}(g_{key}_arg0, g_{key}_arg1);\n')
            s = edit(s, original, '')
        return s
    if path != RADIO:
        return s
    # The frame update and both tuning paths call the same static routine (00833D00).
    s = edit(s, 'FalloutRadio::UpdateRadioConversations(update);', 'FalloutRadio::UpdateStations(update);')
    s = edit(s, 'void UpdateRadioSignals(bool abUpdateSignals)',
             'void __cdecl FalloutRadio::UpdateStations(bool abUpdateSignals)')
    s = edit(s, 'UpdateRadioSignals(true);', 'FalloutRadio::UpdateStations(true);', 2)
    s = block(s, 'class RadioStationRef : public TESObjectREFR\n', 'class SettingString\n', FLAGS)
    s = block(s, 'class SettingFloat\n', 'bool __cdecl QueueUIMessage(', '#include "Setting.h"\n')
    s = edit(s, 'extern SettingFloat g_011dd580;', 'extern Setting g_011dd580;')
    s = edit(s, '''class RadioUpdateFSetting
{
  public:
    float* Setting_Float_00403e20();
};''', '#include "fnv_setting_globals.h"')
    for key, count in (('011dd62c', 2), ('011dd5b0', 1)):
        s = edit(s, f'extern RadioUpdateFSetting DAT_{key};\n', '')
        s = edit(s, f'DAT_{key}.Setting_Float_00403e20()', f'::g_{key}.Float()', count)
    s = edit(s, 'extern unsigned char DAT_011a179c;', 'unsigned char DAT_011a179c = 1;')
    s = edit(s, 'extern unsigned int DAT_011dd430;', 'unsigned int DAT_011dd430;')
    s = edit(s, 'extern Station* DAT_011dd430;\n', '')
    s = edit(s, 'DAT_011dd430 = DAT_011dd42c;',
             '::DAT_011dd430 = reinterpret_cast<unsigned int>(DAT_011dd42c);')
    s = edit(s, '((RadioStationRef*)pstation->form)->', 'reinterpret_cast<TESObjectREFR*>(pstation->form)->', 4)
    s = edit(s, '((RadioSignal*)((char*)pstation + 4))->FalloutRadio_StationState_SetOutOfPBRange(',
             'pstation->station.SetOutOfRange(', 2)
    s = edit(s, '((RadioSignal*)((char*)pstation + 4))->SetByteAtOffset17(',
             'pstation->station.SetSignalPower(', 2)
    s = block(s, "// BSAudio's shared interface still returns the legacy handle type.",
              'class TeleportableReference\n', 'BSAudio* BSAudio_QInstance();\n\n')
    s = block(s, 'struct AudioView\n', 'StationView* FalloutRadio_GetActiveStation(', '')
    s = edit(s, 'soundTime = BSAudio_QInstance()->FUN_0063d040()',
             'soundTime = ::BSAudio_QInstance()->GetSynchTime()')
    return edit(s, 'reinterpret_cast<RadioAudioHandleView*>(BSAudio::GetSingleton())->GetSoundHandleByEditorID(',
                '::BSAudio_QInstance()->GetSoundHandleByEditorID(', 2)
