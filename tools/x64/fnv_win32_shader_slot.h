#pragma once
#include "NiShaderFactory.h"
#include <cstddef>

static_assert(sizeof(NiShaderFactory) == 0x24);
static_assert(offsetof(NiShaderFactory, m_pfnErrorCallback) == 0x20);

// Share the protected base slot (011F6044) without adding a second owner.
struct ShaderFactorySlot : NiShaderFactory
{
    static NiShaderFactory*& Get() { return ms_pShaderFactory; }
};
