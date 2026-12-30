#pragma once

#include "FADER_ENUM.h"
#include <stddef.h>

class NiNode;

// PC 011D8804: only the two roots are per manager. Entries stay in
// fadermanager.cpp and are shared by all three queries and the update.
class FaderManager
{
public:
    NiNode* m_pRootBelowMenus;
    NiNode* m_pRootAboveMenus;

    FaderManager();
    ~FaderManager();
    bool IsFadingIn(FADER_ENUM index);
    bool HasFader(FADER_ENUM index);
    bool IsEnabled(FADER_ENUM index);
    float GetFadeValue(FADER_ENUM index);
    void RemoveFader(FADER_ENUM index, bool force);
    void UpdateFaders(bool updateLoading);
    void AddFader(FADER_ENUM index, float speed, bool beginBlack);
    void AddRoot(NiNode* node, float distance, bool belowMenus);
};

static_assert(sizeof(FaderManager) == 8);
static_assert(offsetof(FaderManager, m_pRootBelowMenus) == 0);
static_assert(offsetof(FaderManager, m_pRootAboveMenus) == 4);
extern FaderManager* DAT_011d8804;
