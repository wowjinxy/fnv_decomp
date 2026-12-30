#pragma once

class TESObjectREFR;

// PC 005AA500..005AA713. References are borrowed while queued.
namespace FnvPending {
void __cdecl Disable(TESObjectREFR* reference, bool fade);
void __cdecl Enable(TESObjectREFR* reference);
void __cdecl Remove(TESObjectREFR* reference);
bool __cdecl IsDisabled(TESObjectREFR* reference);
bool __cdecl IsEnabled(TESObjectREFR* reference);
bool __cdecl IsFading(TESObjectREFR* reference);
}
