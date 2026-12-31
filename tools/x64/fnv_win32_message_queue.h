#pragma once
#include <cstddef>
#include "StrMem.h"

// 007A8850 / 007A8960. Both normal and action prompts use the same record.
struct FUN_007a8850 {
    StrMem message;
    char* icon;
    StrMem title, buttons;
    bool hasButtons;
    StrMem hotkeys;
    int resultCallback;
    unsigned context;
    StrMem sound;
    bool pause;
    int tileID, callbackID;
    float displayTime, alpha;
    unsigned flags;

    FUN_007a8850();
    ~FUN_007a8850();
};

static_assert(sizeof(FUN_007a8850) == 0x50 && offsetof(FUN_007a8850, icon) == 8);
static_assert(offsetof(FUN_007a8850, title) == 0x0c && offsetof(FUN_007a8850, buttons) == 0x14);
static_assert(offsetof(FUN_007a8850, hotkeys) == 0x20 && offsetof(FUN_007a8850, sound) == 0x30);
static_assert(offsetof(FUN_007a8850, resultCallback) == 0x28 && offsetof(FUN_007a8850, context) == 0x2c);
static_assert(offsetof(FUN_007a8850, pause) == 0x38 && offsetof(FUN_007a8850, alpha) == 0x48);

// 01075794. The array owns only the buffer. Its callers delete the entries.
class GlobalObject_007ab590 {
public:
    using Entry = FUN_007a8850*;
    GlobalObject_007ab590();
    virtual ~GlobalObject_007ab590();
    virtual Entry* Allocate(unsigned);
    virtual void Release(Entry*);
    virtual Entry* Resize(Entry*, unsigned);

    Entry* buffer;
    unsigned size;
    unsigned capacity;

    void Clear(bool);
    void Remove(unsigned, bool);
    void Insert(unsigned, Entry const&);
    unsigned Add(Entry const&);
    Entry& Last() { return buffer[size - 1]; }
};
static_assert(sizeof(GlobalObject_007ab590) == 0x10);
static_assert(offsetof(GlobalObject_007ab590, buffer) == 4);
static_assert(offsetof(GlobalObject_007ab590, size) == 8 && offsetof(GlobalObject_007ab590, capacity) == 12);

extern GlobalObject_007ab590 g_011da53c;
extern unsigned g_messageQueueHead;
unsigned __cdecl GetCurrentArrayElement();
namespace fnv_007aa480 { void MessageMenu_ClearMessageQueue(); }
namespace fnv_007aa530 { void MessageMenu_ClearMessageQueueHead(); }
namespace fnv_007aa6b0 { void MessageMenu_DisableMessageMenu(bool); }
namespace fnv_007aaf20 { void __cdecl MessageMenu_SetPauseMenuMode(bool); }
