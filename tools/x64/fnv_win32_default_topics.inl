#include "fnv_win32_default_topics.h"
#include <cstddef>

// PC 0119A41C / 0119A43C: groups in DIALOGUE_TYPE order, entries in
// subtype order (not form ID order). PLAYERPICKPOCKET ends with a space.
static_assert(sizeof(TopicDefaultEntry) == 12);
static_assert(offsetof(TopicDefaultEntry, topic) == 0 && offsetof(TopicDefaultEntry, formID) == 4);
static_assert(offsetof(TopicDefaultEntry, editorID) == 8);

namespace FnvDefaultTopics {
static TopicDefaultEntry group0[] = {
    {nullptr, 200, "GREETING"},
    {nullptr, 201, "PLAYERSWINGMELEEWEAPON"},
    {nullptr, 202, "PLAYERTHROWGRENADE"},
    {nullptr, 203, "PLAYERFIREWEAPON"},
    {nullptr, 204, "PLAYERLAYMINE"},
    {nullptr, 205, "PLAYERZKEYOBJECT"},
    {nullptr, 206, "PLAYERJUMP"},
    {nullptr, 207, "PLAYERKNOCKOVEROBJECTS"},
    {nullptr, 208, "PLAYERINIRONSITES"},
    {nullptr, 209, "PLAYERDESTROYOBJECT"},
    {nullptr, 199, "PLAYERSTANDONFURNITURE"},
    {nullptr, 253, "SpeechChallengeFailure"},
    {nullptr, 280, "InfoRefusal"},
    {nullptr, 197, "PLAYERLOCKEDOBJECT"},
    {nullptr, 198, "PLAYERPICKPOCKET "},
};
static TopicDefaultEntry group1[] = {
    {nullptr, 210, "HELLO"},
    {nullptr, 211, "ANY"},
    {nullptr, 212, "GOODBYE"},
    {nullptr, 213, "IdleChatter"},
    {nullptr, 214, "SPELLHELP"},
    {nullptr, 215, "INFOGENERAL"},
};
static TopicDefaultEntry group2[] = {
    {nullptr, 220, "Attack"},
    {nullptr, 230, "PowerAttack"},
    {nullptr, 221, "Hit"},
    {nullptr, 222, "Flee"},
    {nullptr, 236, "FireExplosive"},
    {nullptr, 237, "AvoidThreat"},
    {nullptr, 239, "Death"},
    {nullptr, 240, "CombatIdleChatter"},
    {nullptr, 241, "GroupStrategy"},
    {nullptr, 223, "Steal"},
    {nullptr, 225, "Yield"},
    {nullptr, 226, "AcceptYield"},
    {nullptr, 227, "Pickpocket"},
    {nullptr, 228, "Assault"},
    {nullptr, 229, "Murder"},
    {nullptr, 231, "AssaultNoCrime"},
    {nullptr, 232, "MurderNoCrime"},
    {nullptr, 233, "PickpocketNoCrime"},
    {nullptr, 234, "StealNoCrime"},
    {nullptr, 235, "TrespassNoCrime"},
    {nullptr, 242, "GuardTrespass"},
};
static TopicDefaultEntry group4[] = {
    {nullptr, 260, "AlertIdle"},
    {nullptr, 263, "LostIdle"},
    {nullptr, 244, "NormalToAlert"},
    {nullptr, 243, "AlertToCombat"},
    {nullptr, 238, "NormalToCombat"},
    {nullptr, 245, "AlertToNormal"},
    {nullptr, 246, "CombatToNormal"},
    {nullptr, 247, "CombatToLost"},
    {nullptr, 248, "LostToNormal"},
    {nullptr, 249, "LostToCombat"},
};
static TopicDefaultEntry group5[] = {
    {nullptr, 270, "ServiceRefusal"},
    {nullptr, 273, "Repair"},
    {nullptr, 274, "Travel"},
    {nullptr, 275, "Training"},
    {nullptr, 278, "BarterExit"},
    {nullptr, 285, "RepairExit"},
    {nullptr, 288, "Recharge"},
    {nullptr, 289, "RechargeExit"},
    {nullptr, 292, "TrainingExit"},
};
static TopicDefaultEntry group6[] = {
    {nullptr, 282, "ObserveCombat"},
    {nullptr, 283, "Corpse"},
    {nullptr, 284, "TimeToGo"},
};
static TopicDefaultEntry group7[] = {
    {nullptr, 294, "RadioHello"},
};

template <size_t N> constexpr int count(TopicDefaultEntry (&)[N]) { return static_cast<int>(N); }

constexpr int counts[] = {
    count(group0), count(group1), count(group2), 0, count(group4), count(group5), count(group6), count(group7)
};
static TopicDefaultEntry* const groups[] = {
    group0, group1, group2, nullptr, group4, group5, group6, group7
};
}

// @fnv 0x0061a2d0
TESTopic* __cdecl FnvDefaultTopic(int type, int index)
{
    if (index < 0 || index >= FnvDefaultTopics::counts[type])
        return nullptr;
    return FnvDefaultTopics::groups[type][index].topic;
}

// @fnv 0x0061a270
void TESTopic::RemoveDefaultTopics()
{
    // The data handler already deleted the forms. Retain the IDs for reload.
    for (int i = 0; i < 8; ++i)
        for (int j = 0; j < FnvDefaultTopics::counts[i]; ++j)
            FnvDefaultTopics::groups[i][j].topic = nullptr;
}
