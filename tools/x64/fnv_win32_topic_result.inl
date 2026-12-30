// PC 0061F170. The pushes of 1 and 0 before GetExtraData are retained
// on the stack until Script::Run (ret 10h), not arguments to the getter.
static_assert(offsetof(TESObjectREFR, m_Extra) == 0x44);
static_assert(offsetof(Script, m_header) == 0x18 && offsetof(ScriptHeaderData, dataSize) == 8);
void TESTopicInfo::RunResult(unsigned index, TESObjectREFR* speaker)
{
    if (!speaker)
        return;
    Script* script = GetResultScript(index);
    if (Script::IsConsolePlatform() && script && script->GetHeader()->dataSize)
        script->Run(speaker, speaker->m_Extra.ExtraDataList_GetScriptLocals(), nullptr, true);
    MarkAsRefusal();
    if (IsSayOnceADay() && speaker->IsMobileObject())
        static_cast<MobileObject*>(speaker)->RememberSaidTopic(this);
}
