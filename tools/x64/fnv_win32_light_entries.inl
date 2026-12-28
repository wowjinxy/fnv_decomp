#include "fnv_win32_light_entries.h"

static LightRecordAccess* light(LightValueEntry* entry) {
    return reinterpret_cast<LightRecordAccess*>(reinterpret_cast<char*>(entry) - 0x8c);
}
// @fnv 0x0050e680
unsigned short LightValueEntry::SaveSize(unsigned flags) {
    return light(this)->GetSize(flags);
}
// @fnv 0x0050e690
void* LightModelEntry::Destroy(unsigned flags) {
    return reinterpret_cast<LightRecordAccess*>(reinterpret_cast<char*>(this) - 0x3c)->DestroyIfFlagged(flags);
}
// @fnv 0x0050e6a0
void LightValueEntry::Load(unsigned flags, unsigned current) {
    light(this)->MarkUnchanged(flags, current);
}
// @fnv 0x0050e6b0
void LightValueEntry::Save(unsigned flags) {
    light(this)->MarkChanged(flags);
}
