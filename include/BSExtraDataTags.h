#pragma once

class NiFixedString;

// BSMain owns seven separate heap objects. Consumers borrow the tags.
namespace BSExtraDataTags {
extern NiFixedString* attachPoints;    // 012043EC: ATP
extern NiFixedString* furnitureMarker; // 012031C0: FRN
extern NiFixedString* textureData;     // 01204374: TXD
extern NiFixedString* xFlags;          // 01202DDC: BSX
extern NiFixedString* bound;       // 012031E4: BBX
extern NiFixedString* bsw;         // 012043A0: BSW
extern NiFixedString* arrayPoint;  // 012043AC: PAP
}

const NiFixedString* __cdecl BSBound_Tag();
void __cdecl BSMain_InitSDM();
void __cdecl Object_UpdateFields_00c5d520();
extern "C" void __cdecl BSAttachPoints_InitSDM();
extern "C" void __cdecl BSFurnitureMarker_InitSDM();
extern "C" void __cdecl BSTextureData_InitSDM();
extern "C" void __cdecl BSXFlags_InitSDM();
void __cdecl Runtime_ReleaseStorage_00c655d0();
void __cdecl Object_UpdateFields_00c54760();
void __cdecl Object_UpdateFields_00c5f2e0();
void __cdecl Object_UpdateFields_00c435a0();
extern "C" void __cdecl BSBound_InitSDM();
extern "C" void __cdecl BSWArray_InitSDM();
extern "C" void __cdecl PArrayPoint_InitSDM();
void __cdecl Object_UpdateFields_00c552a0();
void __cdecl Object_UpdateFields_00c61760();
void __cdecl Runtime_ReleaseReference_00c61990();
