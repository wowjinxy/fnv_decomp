#pragma once

class NiFixedString;

// The SDM owns three separate heap objects. Consumers borrow the tags.
namespace BSExtraDataTags {
extern NiFixedString* bound;       // 012031E4: BBX
extern NiFixedString* bsw;         // 012043A0: BSW
extern NiFixedString* arrayPoint;  // 012043AC: PAP
}

const NiFixedString* __cdecl BSBound_Tag();
extern "C" void __cdecl BSBound_InitSDM();
extern "C" void __cdecl BSWArray_InitSDM();
extern "C" void __cdecl PArrayPoint_InitSDM();
void __cdecl Object_UpdateFields_00c552a0();
void __cdecl Object_UpdateFields_00c61760();
void __cdecl Runtime_ReleaseReference_00c61990();
