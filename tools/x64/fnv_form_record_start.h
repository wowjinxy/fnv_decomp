#pragma once

#include "TESForm.h"
#include "FormRecordHeader.h"
#include <cstddef>

int __cdecl return15(); // 00470BB0
namespace FnvTES {
unsigned FormTag(unsigned type);

// 004855A0 and 00472E60 read 01187008[type * 12] after the form
// constructor initializes all 121 tags. FormTag uses zero for "not found"
// in lookup contexts, but type zero has the actual string NONE on disk.
inline void StartRecord(FormRecordHeader& header, TESForm& form, bool keepTES4Flags)
{
    static_assert(offsetof(TESForm, iFormFlags) == 8 && offsetof(TESForm, iFormID) == 12);
    const unsigned type = form.GetFormType();
    header.flags = form.iFormFlags;
    if (!keepTES4Flags || type != 1)
        header.flags &= 0x30032fe0u;
    header.form = type ? FormTag(type) : 0x454e4f4eu; // NONE
    header.iFormID = form.GetFormID();
    header.length = 0;
    header.m_usFormVersion = static_cast<unsigned short>(::return15());
    header.m_uiVersionControlInfo = 0;
    header.m_usHeaderUnknown = 0;
}
}
