#pragma once

#include "FORenderedMenu.h"
#include "NiPoint3.h"
#include "NiPointer.h"

class TilePX;

// pdb: class FORenderedTerminal, size 0xf0, bases: FORenderedMenu, 4 members
class FORenderedTerminal : public FORenderedMenu
{
public:
    // Shared terminal model, separate from the two interface scene graphs.
    static NiPointer<NiNode> spGeometry;

    struct NodeHandle
    {
        NiAVObject* m_pObject;

        NodeHandle(int);
        ~NodeHandle();
        operator NiAVObject*() const;
    };

    FORenderedTerminal();
    virtual ~FORenderedTerminal();
    void Render_007fba00(void* target, void* clearMode, Target82* swapTarget) override;
    void vf4() override;
    bool UpdateScreenEffect() override;
    void vf8() override { FORenderedTerminal::vf4(); }

    NiAVObject* GetTerminalScreenObject();
    NiAVObject* GetParentNodeToRender();
    void FUN_007060d0();
    void* DestroyIfFlagged(unsigned int);
    void FORenderedTerminal_FadeOut();
    void FUN_00984f60(TilePX* item);
    void SetTarget_00705fc0(NiNode* node);
    void Refresh();

    NiPoint3 OriginalPos; // src: XBOX_RETAIL_PDB +0xd8 (old: pt)
    NodeHandle spExitButton; // src: XBOX_RETAIL_PDB +0xe4 (old: node)
    float fLastFadePercent; // src: XBOX_RETAIL_PDB +0xe8 (old: unkE8)
    unsigned char bFadingOut; // src: XBOX_RETAIL_PDB +0xec (old: unkEC)
    unsigned char unkED[3];
};
