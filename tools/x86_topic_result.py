"""Win32: run the result script for the radio dialogue item (0061F170)."""
from x86_doors import block, edit
from x86_radio_stations import RADIO

TOPIC = 'src/fallout_shared/testopic.cpp'
MARK = 'src/staging/blk_00600000_od.cpp'
MOBILE = 'src/staging/blk_00920000_od.cpp'
EXTRA = 'src/fallout_shared/extradatalist.cpp'


def topic_result(s, path):
    if path == 'include/TESTopicInfo.h':
        anchor = '    Script* GetResultScript(int aeScript);'
        return edit(s, anchor, '    void RunResult(unsigned index, TESObjectREFR* speaker);\n' + anchor)
    if path == 'include/MobileObject.h':
        anchor = '    bool HasSaidTopicInfo(TESTopicInfo* info);'
        return edit(s, anchor, '    void RememberSaidTopic(TESTopicInfo* topic);\n' + anchor)
    if path == 'include/ExtraDataList.h':
        s = edit(s, 'class TESTopicInfo;\n', 'class TESTopicInfo;\nstruct FnvSaidTopic;\n')
        anchor = '    void SetExtraSayTopicInfoOnceADayExtra(TESTopicInfo* apInfo);'
        return edit(s, anchor, '    void AddSaidTopic(FnvSaidTopic* topic);\n' + anchor)
    if path == 'src/fallout/ai/playercharacter.cpp':
        return block(s, 'class ArgObj\n', 'struct FUN_0078d900\n',
                     '#include "TESTopicInfo.h"\n#include "fnv_win32_topic_result.inl"\n\n')
    if path == RADIO:
        s = block(s, 'class RadioUpdateObj\n', 'class RadioUpdateRefObj\n', '')
        for indent in (24, 28):
            s = edit(s, 'reinterpret_cast<RadioUpdateObj*>(pStation->station.conversation->GetCurrentItem()->GetInfo())\n'
                     + ' ' * indent + '->TESTopicInfo_RunResult(0, reinterpret_cast<RadioUpdateObj*>(pStation->form));',
                     'pStation->station.conversation->GetCurrentItem()->GetInfo()->RunResult(0, pStation->form);')
        return s
    if path == TOPIC:
        return block(s, 'struct TopicFlagStandIn\n', 'void* __cdecl memset(void*, int, size_t);',
                     '''// @fnv 0x0061aef0
static_assert(offsetof(TESTopicInfo, m_Data) + offsetof(TopicInfoData, DialogueMetadata) == 0x26);
bool TESTopicInfo::IsSayOnceADay()
{
    return (m_Data.DialogueMetadata & 1) != 0;
}

''')
    if path == MARK:
        # 0061F220 calls 0061F260 (bit 4 at +25), not the adjacent daily flag.
        return edit(s, '    if (!IsRefusal())', '    if (!IsSpeechChallenge())')
    if path == MOBILE:
        s = block(s, 'struct FUN_00935a10_Class\n', 'struct FUN_00937d30_cls\n', '')
        return block(s, '// Load-game step: attach a timestamped data record to this reference (or its proxy) and flag it changed.',
                     'void* __cdecl operator new(size_t);', '#include "fnv_win32_said_topic.inl"\n\n')
    if path == EXTRA:
        s = edit(s, '}  // namespace fnv_0042ef20\n', '')
        s = block(s, 'struct FUN_0042ef20_StandIn : BaseExtraList\n', '// @fnv 0x0042ef20',
                  '}  // namespace fnv_0042ef20\n\n')
        s = edit(s, 'void FUN_0042ef20_StandIn::ExtraDataList_SetExtraSayTopicInfoOnceADayExtra(void* apInfo)\n{',
                 'void ExtraDataList::AddSaidTopic(FnvSaidTopic* topic)\n{\n'
                 '    void* apInfo = topic;')
        # The file also has unrelated global G2 and ContainerItemExtra types.
        s = edit(s, '((FUN_0042f000_StandIn*)this)', '((fnv_0042ef20::FUN_0042f000_StandIn*)this)')
        s = edit(s, '((G2*)*(void**)((char*)extra + 0xc))->AddHead(&apInfo);',
                 '((fnv_0042ef20::G2*)*(void**)((char*)extra + 0xc))->AddHead(&apInfo);')
        s = edit(s, 'new ContainerItemExtra(apInfo)', 'new fnv_0042ef20::ContainerItemExtra(apInfo)')
        return edit(s, 'BSExtraData* extra = GetExtraData(0x73);',
                    'BSExtraData* extra = BaseExtraList::GetExtraData(0x73);')
    return s
