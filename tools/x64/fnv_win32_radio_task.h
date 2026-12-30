#pragma once
#include "QueuedFile.h"
#include "FalloutRadio.h"
#include <cstddef>

class TESTopic;
class BSFileEntry;

// PC 00837250 -> C3CE60. This job holds the two original file-entry
// fields but not the native archive loader's extra owned-entry cache.
// Its station pointer is borrowed from the radio system until Run finishes.
class alignas(8) RadioConvTask : public QueuedFile
{
public:
    explicit RadioConvTask(FalloutRadio::RadioStationState* station);
    ~RadioConvTask() override;
    void Run() override;
    void Finish() override {} // 0107CF20 -> 00483710, no postprocessing
    bool GetDescription(char* description, unsigned int size) override;
    void GenerateKey() override;
    virtual unsigned char GetFileIndex() { return 3; } // 00837280
    virtual void Slot30() {} // 0107CF48 -> 00483710

    char* pFileName;
    BSFileEntry* pFileEntry;
    FalloutRadio::RadioStationState* pStation;
};

static_assert(sizeof(QueuedFile) == 0x28 && sizeof(RadioConvTask) == 0x38);
static_assert(offsetof(RadioConvTask, pFileName) == 0x28);
static_assert(offsetof(RadioConvTask, pFileEntry) == 0x2C);
static_assert(offsetof(RadioConvTask, pStation) == 0x30);

bool __cdecl AdvanceConversation(FalloutRadio::RadioStationState* station, TESTopic* supplied);
