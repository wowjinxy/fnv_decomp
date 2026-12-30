#pragma once
#include <cstddef>

class TESForm;

// XNAM stores a form ID in the first word until the record is resolved.
class ReactionInfo
{
public:
    TESForm* pForm;
    int iReaction;
    int iFightReaction;
    void Endian();
};
static_assert(sizeof(ReactionInfo) == 12 && offsetof(ReactionInfo, pForm) == 0 &&
              offsetof(ReactionInfo, iReaction) == 4 && offsetof(ReactionInfo, iFightReaction) == 8);
