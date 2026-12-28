#include "fnv_win32_splatter.h"

unsigned char DAT_011c77e8;
unsigned char DAT_011c7834;

// 004DEF90 -> 004DFFA0. Unlike DetachAllChildren (00572160), this
// only drops smart references. Preserve the allocation and grow size.
void NiNode::NiNode_RemoveAllChildren()
{
    for (unsigned short i = 0; i < m_kChildren.m_usSize; ++i)
        m_kChildren.m_pBase[i] = nullptr;
    m_kChildren.m_usSize = 0;
    m_kChildren.m_usESize = 0;
}

static void ReleaseSplatter(unsigned char& active, NiPointer<NiNode>& root,
                            NiPointer<NiCamera>& camera, NiPointer<NiTexture> (&textures)[3])
{
    if (active)
    {
        root->NiNode_RemoveAllChildren();
        root = nullptr;
        camera = nullptr;
    }
    active = 0;
    for (auto& slot : textures)
        slot = nullptr;
}

// @fnv 0x004def20
void Object_ProcessEntries_004def20()
{
    ReleaseSplatter(DAT_011c77e8, DAT_011c7810, DAT_011c781c, DAT_011c7804);
}

// @fnv 0x004e0800
void ScreenSplatter_Shutdown()
{
    ReleaseSplatter(DAT_011c7834, DAT_011c786c, DAT_011c7840, DAT_011c7860);
}
