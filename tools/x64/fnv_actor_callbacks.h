#pragma once
class ActorValueOwner;
namespace ActorValue {
    enum Index;
    bool HasActorValueChangedCallback(Index);
    void NotifyActorValueChanged(ActorValueOwner*, Index, float, float, ActorValueOwner*);
    bool GetDerivedActorValue(ActorValueOwner*, Index, float&);
}
