#pragma once

class NiAVObject;

// 00441780 / 004417C0 publish and clear two borrowed pointers. The
// executable's TLS block places them at 260/264; only this pair is shared.
namespace FnvLoading {
struct Scene {
    NiAVObject* node;
    void* reference; // also compared to local actor views, never dereferenced
};
static_assert(sizeof(Scene) == 8);
extern __declspec(thread) Scene current;
}

void __cdecl TESObjectREFR_SetBackgroundLoadingRef(void* reference, void* node);
void __cdecl TESObjectREFR_ClearBackgroundLoadingRef();
void* __cdecl TESObjectREFR_GetBackgroundLoadingRef();
