"""Win32: typed radio stations, distances and station lookup (008356E0)."""
from x86_doors import block, edit
from x86_script_locals import LISTS

RADIO = 'src/fallout/audio/falloutradio.cpp'
DISTANCES = '''// 008373D0/3F0/410, 004FF980/A60. Zero is the empty float head.
// Instantiate just the distance operations used by the station finder and scan.
template BSSimpleList<float>::BSSimpleList();
template BSSimpleList<float>::BSSimpleList(float&);
template BSSimpleList<float>::~BSSimpleList();
template void BSSimpleList<float>::AddHead(float&);
template void BSSimpleList<float>::RemoveAll();
template float& BSSimpleList<float>::GetItem();
template BSSimpleList<float>* BSSimpleList<float>::GetNext();
'''


LOOKUP = '''// 008356E0: stop at the first absent reference or base object. Only
// the list links are temporary; the selected station stays borrowed.
extern "C" void* __cdecl FalloutRadio_GetRadioRefrForStation(void* requested, TESObjectREFR* listener)
{
    BSSimpleList<TESObjectREFR*> stations;
    if (!listener)
        BGSTalkingActivator::FindRadioStations(::_g_thePlayer, &stations, nullptr);
    else
        BGSTalkingActivator::FindRadioStations(listener, &stations, nullptr);
    TESObjectREFR* result = nullptr;
    auto* node = &stations;
    while (!result && node && node->GetItem() && node->GetItem()->GetObjectReference())
    {
        if (requested == node->GetItem()->GetObjectReference())
            result = node->GetItem();
        node = node->GetNext();
    }
    return result;
}

'''


def radio_stations(s, path):
    if path == LISTS:
        return edit(s, 'template class BSSimpleList<MobileObject*>;',
                    DISTANCES + 'template class BSSimpleList<MobileObject*>;')
    if path == 'include/BGSTalkingActivator.h':
        s = edit(s, 'class RadioStationRef;\n', '')
        return edit(s, '''    static void FindRadioStations(TESObjectREFR* apListenRef,
                                  BSSimpleList<RadioStationRef*>* apOutList,
                                  BSSimpleList<float>* apDistancesList);
''', '')
    if path != RADIO:
        return s
    s = edit(s, 'BSSimpleList<RadioStationRef*>', 'BSSimpleList<TESObjectREFR*>', 5)
    s = edit(s, '    bool GetDisabled();\n    const char* GetFullName();\n', '')
    s = edit(s, 'reinterpret_cast<RadioStationRef*>(pstation->form)',
             'reinterpret_cast<TESObjectREFR*>(pstation->form)')
    s = edit(s, '((RadioStationRef*)pstation->form)->GetFullName()',
             'reinterpret_cast<TESObjectREFR*>(pstation->form)->GetFullName()')
    s = edit(s, '((RefView*)list->GetItem())->BGSSaveFormBuffer_GetForm()',
             'list->GetItem()->GetObjectReference()')
    s = edit(s, 'if (!DAT_011dd59c.IsInList((unsigned int&)pstationObj->GetItem()))',
             '''unsigned int referenceBits = reinterpret_cast<unsigned int>(pstationObj->GetItem());
                if (!DAT_011dd59c.IsInList(referenceBits))''')
    s = edit(s, 'DAT_011dd59c.AddHead((unsigned int&)pstationObj->GetItem());',
             'DAT_011dd59c.AddHead(referenceBits);')
    s = block(s, 'struct S_008356e0_Item\n', '// @fnv 0x008356e0', '')
    s = block(s, 'S_008356e0_Item* __cdecl FalloutRadio_GetRadioRefrForStation(',
              '#pragma pack(push, 8)', LOOKUP)
    s = edit(s, 'extern "C" void* __cdecl FalloutRadio_GetRadioRefrForStation(void*, TESObjectREFR*);\n', '')
    return edit(s, '::DAT_011dea3c', '::_g_thePlayer', 4)
