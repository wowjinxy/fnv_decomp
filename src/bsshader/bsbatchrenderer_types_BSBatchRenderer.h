#pragma once

#include "layout_support.h"
#include "../../include/BSBatchRenderer.h"

#pragma pack(push, 4)
struct BSBatchRenderer__PassBucketEntry
{
    unsigned int padding;
    void* m_pRenderPass;
    unsigned char tail[12];
};
#pragma pack(pop)
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 14
FNV_STATIC_ASSERT(sizeof(BSBatchRenderer__PassBucketEntry) == 20);
#endif
#line 15
