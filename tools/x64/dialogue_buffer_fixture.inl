// Test-only registry and numeric-ID decoder. The production response reader,
// LoadString, LoadData and the spacer-aware byte reader run unchanged.
class TESForm { public: virtual ~TESForm() = default; };
class TESIdleForm : public TESForm {};
class TESSound : public TESForm {
public:
    const char* path = nullptr;
    const char* TESSound_GetFilename() { return path; }
};
static TESIdleForm speakerIdle, listenerIdle;
static TESSound voice;
static TESForm* GetFormByID(unsigned id)
{
    if (id == 1) return &speakerIdle;
    if (id == 2) return &listenerIdle;
    if (id == 3) return &voice;
    return nullptr;
}

unsigned char BGSLoadGameBuffer::GetVersion() { return 0; }
TESForm* BGSLoadGameBuffer::GetForm() { return nullptr; }
TESObjectREFR* BGSLoadGameBuffer::GetReference() { return nullptr; }
Actor* BGSLoadGameBuffer::GetActor() { return nullptr; }
unsigned int BGSLoadGameBuffer::ReadFormIdentifier()
{
    unsigned int id = 0;
    LoadData(&id, 3);
    return id;
}
#include "fnv_native_dialogue_buffer.inl"

static void checkFormBuffer()
{
    const char record[] = "\x02\0|Hi|\x03\0|wav|"
                          "\x34\x12\0\0|\x78\x56\0\0|\x01|"
                          "\x01\0\0|\x02\0\0|\x03\0\0|";
    BGSLoadGameBuffer input;
    input.iBufferSize = sizeof(record) - 1;
    input.pBuffer = static_cast<char*>(::operator new(input.iBufferSize));
    std::memcpy(input.pBuffer, record, input.iBufferSize);
    DialogueResponse response;
    response.nResponseID = 42;
    response.DialogueResponse_LoadGame(&input);
    assert(input.iBufferPosition == input.iBufferSize);
    assert(!strcmp(response.cText.pString, "Hi") && !strcmp(response.cVoice.pString, "wav"));
    assert(response.eEmotion == 0x1234 && response.uiEmotion == 0x5678);
    assert(response.pSpeakerIdle == &speakerIdle && response.pListenIdle == &listenerIdle);
    assert(response.pVoiceSound == &voice && response.bUseEmotion == 1 && response.nResponseID == 42);
}
