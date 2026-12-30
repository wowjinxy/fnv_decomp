#include "fnv_win32_radio_task.h"
#include "fnv_native_conversation.h"
#include "fnv_win32_default_topics.h"
#include "BSFileEntry.h"
#include "IOManager.h"

extern IOManager* DAT_01202d98;

static_assert(offsetof(FalloutRadio::RadioStationState, form) == 0);
static_assert(offsetof(FalloutRadio::RadioStationState, station) == 4);
static_assert(offsetof(FalloutRadio::RadioConversation, nextConversation) == 4);
static_assert(offsetof(BSFileEntry, iOffset) == 0xC);

// 00837250, 008372C0: only the file name belongs to the entry.
RadioConvTask::RadioConvTask(FalloutRadio::RadioStationState* station)
    : QueuedFile(0), pFileName(nullptr), pFileEntry(nullptr), pStation(station) {}
RadioConvTask::~RadioConvTask() { delete[] pFileName; }

// 00C3D440: this job normally has no archive entry.
void RadioConvTask::GenerateKey()
{
    if (pFileEntry)
        SetKey(GetFileIndex(), pFileEntry->iOffset & 0x7fffffffu, GetPriority(), IOTask_GetNextCounter());
    else
        IOTask::GenerateKey();
}

// 008372E0 and 00837208 both pass the placed reference twice. The
// second argument is not the global player, despite the constructor type.
static Conversation* MakeStationConversation(FalloutRadio::RadioStationState* station, TESTopic* topic)
{
    return new Conversation(reinterpret_cast<Character*>(station->form),
                            reinterpret_cast<PlayerCharacter*>(station->form), topic);
}

void RadioConvTask::Run()
{
    if (pStation && !pStation->station.nextConversation)
        pStation->station.nextConversation = new Conversation(
            reinterpret_cast<Character*>(pStation->form),
            reinterpret_cast<PlayerCharacter*>(pStation->form), FnvDefaultTopic(7, 0));
}

// 00837060. Both callers ignore AL; it distinguishes queue from direct creation.
bool __cdecl AdvanceConversation(FalloutRadio::RadioStationState* station, TESTopic* supplied)
{
    TESTopic* topic = supplied ? supplied : FnvDefaultTopic(7, 0);
    auto& current = station->station.conversation;
    auto& next = station->station.nextConversation;
    if (next)
    {
        if (current)
        {
            delete current;
            current = nullptr;
        }
        // Retail 008370FD..00837131 really does the copy before 00798450(1).
        // This leaves a stale current pointer. Preserve the baseline sequence;
        // a later lifetime fix must also audit the readers in both callers.
        current = next;
        delete next;
        next = nullptr;

        // AddTask holds its own reference only on acceptance. Keep the new
        // task alive through submission and release it even on rejection.
        NiPointer<QueuedFile> task(new RadioConvTask(station));
        DAT_01202d98->AddTask(task.m_pObject);
        return true;
    }
    if (current)
    {
        delete current;
        current = nullptr;
    }
    current = MakeStationConversation(station, topic);
    return false;
}
