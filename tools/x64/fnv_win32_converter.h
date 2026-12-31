#pragma once

class NiImageConverter;
NiImageConverter* CreateDevImageConverter();

// 004DACD2 and 00A8A5AF use the same global as NiImageConverter's getter.
namespace fnv_00a76b60 {
    void __cdecl AssignImageConverter(NiImageConverter* converter);
}
namespace fnv_00a76b30 {
    void __cdecl NiImageConverter__SDMShutdown();
}
