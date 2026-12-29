#pragma once

class NiFixedString;
// BSMain extra-data keys are pointers to fixed-string wrappers, not char*.
// BSWArray owns the seventh slot (012043A0) in fnv_win32_bswarray.inl.
extern NiFixedString* DAT_012043ec; // ATP
extern NiFixedString* DAT_012031e4; // BBX
extern NiFixedString* DAT_012031c0; // FRN
extern NiFixedString* DAT_012043ac; // PAP
extern NiFixedString* DAT_01204374; // TXD
extern NiFixedString* DAT_01202ddc; // BSX

void BSAttachPoints_InitSDM();
void BSBound_InitSDM();
void BSFurnitureMarker_InitSDM();
void PArrayPoint_InitSDM();
void BSTextureData_InitSDM();
void BSXFlags_InitSDM();
void Runtime_ReleaseStorage_00c655d0();
void Object_UpdateFields_00c552a0();
void Object_UpdateFields_00c54760();
void Runtime_ReleaseReference_00c61990();
void Object_UpdateFields_00c5f2e0();
void Object_UpdateFields_00c435a0();
