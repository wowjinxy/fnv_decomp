#pragma once
class ActorValueOwner;
namespace ActorValue {
    enum Index;
    float __cdecl ClampValue(Index, float);
}
bool __cdecl ActorValue_IsSkill(int);
float __cdecl AiFormulas_AVDeriveSkill(ActorValueOwner*, int, bool);
float __cdecl AiFormulas_AVDeriveBodyPartCondition(ActorValueOwner*, ActorValue::Index);
float __cdecl callback4C(ActorValueOwner*, ActorValue::Index);
