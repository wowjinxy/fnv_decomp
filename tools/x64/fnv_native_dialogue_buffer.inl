// 0083D740 uses two 16-bit lengths, the emotion byte and three form IDs.
// Keep the Windows resource API macro away from the game method.
#pragma push_macro("LoadString")
#undef LoadString
void DialogueResponse::DialogueResponse_LoadGame(BGSLoadGameBuffer* buffer)
{
    char text[1000];
    buffer->LoadString(text);
    cText.Set(text, 0);
    buffer->LoadString(text);
    cVoice.Set(text, 0);
    buffer->LoadData(&eEmotion, 4);
    buffer->LoadData(&uiEmotion, 4);
    buffer->LoadData(&bUseEmotion, 1);
    pSpeakerIdle = dynamic_cast<TESIdleForm*>(GetFormByID(buffer->ReadFormIdentifier()));
    pListenIdle = dynamic_cast<TESIdleForm*>(GetFormByID(buffer->ReadFormIdentifier()));
    pVoiceSound = dynamic_cast<TESSound*>(GetFormByID(buffer->ReadFormIdentifier()));
}
#pragma pop_macro("LoadString")
