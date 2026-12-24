#pragma once

#include "TESProduceForm.h"
#include "TESObjectACTI.h"

// pdb: class TESFlora, size 0x9c, bases: TESProduceForm, TESObjectACTI, 0 members
class TESFlora : public TESProduceForm, public TESObjectACTI
{
public:
    TESFlora();

    void Copy_00508990(TESForm* apCopy);
};

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 15
typedef char TESFlora_size_check[(sizeof(TESFlora) == 0x9C) ? 1 : -1];
#endif
#line 16
