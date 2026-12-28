#pragma once
#include "NiProperty.h"
#include <stddef.h>

// The 49EC80 constructor installs the stencil table after the property
// constructor. Keep its mapped name until all virtual slots are owned.
class FUN_0049ec80 : public NiProperty
{
  public:
    unsigned short m_usFlags;
    unsigned int m_uiCount;  // stencil reference, 50F9A0
    int m_iIndex;            // stencil mask
    FUN_0049ec80();

    void SetEnabled(bool on) {
        if (on)
            m_usFlags |= 1;
        else
            m_usFlags &= ~1u;
    }
    void SetPassAction(unsigned short action) { SetField_00439360(action, 0x380, 7); }
    void SetReference(unsigned int value) { m_uiCount = value; }
};

static_assert(offsetof(FUN_0049ec80, m_usFlags) == 0x18);
static_assert(offsetof(FUN_0049ec80, m_uiCount) == 0x1c);
static_assert(offsetof(FUN_0049ec80, m_iIndex) == 0x20);
static_assert(sizeof(FUN_0049ec80) == 0x24);
