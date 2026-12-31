#pragma once
class NiRTTI;
class BGSAddonNode;

// 0043B300 checks null before 006532C0; all consumers pass scene objects.
namespace FnvValue {
extern const NiRTTI Type;
bool IsValue(const void* object);
void* Cast(void* object);
int Read(const void* object);
BGSAddonNode* Lookup(const void* object);
}
