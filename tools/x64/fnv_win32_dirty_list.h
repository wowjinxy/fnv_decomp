#pragma once
#include "hkArray.h"
#include "hkMemoryRouter.h"

namespace FnvHavok {
inline void markActiveFlags(unsigned char& flags)
{
    if (!(flags & 0x0c) && (flags & 3))
        flags = (flags & 0xdf) | 0x10;
    flags = (flags & 0xf7) | 4;
}

inline void markInactiveFlags(unsigned char& flags)
{
    flags &= 0xf3;
}

inline void queueDirty(hkArrayBase<void*>& list, unsigned short& index, void* island)
{
    if (index != 0xffff)
        return;
    index = static_cast<unsigned short>(list.m_iElementCount);
    auto* router = hkMemoryRouter::getInstancePtr();
    if (list.m_iElementCount == list.getCapacity())
        hkArrayUtil::_reserveMore(router->heap(), &list, sizeof(void*));
    list.m_data[list.m_iElementCount] = island;
    ++list.m_iElementCount;
}
}
