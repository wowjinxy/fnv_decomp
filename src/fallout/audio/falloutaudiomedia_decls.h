// fallout/audio/falloutaudiomedia_decls.h: declares FalloutAudioMedia and audio support
#ifndef FALLOUTAUDIOMEDIA_DECLS_H
#define FALLOUTAUDIOMEDIA_DECLS_H


#include "../../../include/FalloutAudioMedia.h"
#include "../../../include/FalloutAudioMediaState.h"

unsigned long GetCurrentThreadId();
void FalloutAudioMedia_MediaAccessLeave();

namespace fnv_anon_falloutaudiomedia {}
using namespace fnv_anon_falloutaudiomedia;
namespace fnv_anon_falloutaudiomedia {
class FAMThread
{
  public:
    char inheritedPadding[0x34];
    unsigned int threadID;
    unsigned int parentID;
    unsigned int state;
    void* event;

    void WaitForThread();
    unsigned int ThreadProc();
};
}

void EnsureArenaAllocated(void*);
void FalloutAudioMedia_ThreadProc(void*);
void DoThreadShutdown(void*);

#endif
