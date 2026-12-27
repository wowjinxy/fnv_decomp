#pragma once

class ActorValueInfo;
namespace ActorValue {
    enum Index;
    ActorValueInfo* __cdecl GetActorValueInfo(Index);
    bool __cdecl GetFlag(Index, unsigned int);
}
