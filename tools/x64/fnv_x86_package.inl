// Win32 0041CA90: MOVSX, not MOVZX. Keep other field readers unchanged.
static_assert(sizeof(TESPackage) == 0x80 && offsetof(TESPackage, type) == 0x20);
int TESPackage::GetPackType()
{
    return static_cast<signed char>(type);
}

// 0119BCB0: the spelling, spaces and shared pointer at 0 and 17 are
// intentional. Slot 40 is not the signed -1 sentinel.
static const char packageFindName[] = "Find";
const char* g_packageTypeNames[] = {
    packageFindName, "Follow", "Escort", "Eat", "Sleep", "Wander", "Travel",
    "Accompany", "Use Item At", "Ambush", "Flee not Combat", "Cast Magic",
    "SandBox", "Patrol", "Guard", "Dialogue", "Use Weapon", packageFindName,
    "Combat", "CombatLow", "Activate", "Alarm", "Flee", "Trespass", "Spectator",
    "ReactToDead", "GetUp from Chair/Bed", "Do Nothing", "In Game Dialogue",
    "Surface", "Search for Attacker", "Avoid Radiation", "React to Destroyed Object",
    "React to Grenade or Mine", " Steal Warning ", " PickPocket Warning ",
    "Movement Blocked", "SandMan", "Cannibal", "Backup", " NONE",
};
static_assert(PTYPE_COUNT == 40);
static_assert(sizeof(g_packageTypeNames) / sizeof(*g_packageTypeNames) == PTYPE_COUNT + 1);
