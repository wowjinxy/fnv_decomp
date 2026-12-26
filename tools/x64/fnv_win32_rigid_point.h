#pragma once
class NiPoint3;
namespace FnvHavok {
void __fastcall readLinearPoint(const void* wrapper, int, NiPoint3& out);
void __fastcall readAngularPoint(const void* wrapper, int, NiPoint3& out);
}
