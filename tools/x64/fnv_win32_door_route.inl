// 006F34E0. The space key is a borrowed world/cell pointer, not a point.
// Restriction 3 uses a predicate instead of initializing a fixed goal.
bool TeleportDoorSearch::BuildNodePath(const PathingLocation& origin, const PathingLocation& destination,
    PathingPath* path, int restrictions, float maxDistance, PathingActorData* locks, int disposition)
{
    StartLocation = origin;
    void* key;
    if (origin.FUN_00441110())
    {
        start.m_pContainingWorldspace = origin.FUN_00441110();
        start.m_bIsWorldspace = true;
        start.m_pReferenceCell = nullptr;
        key = start.m_pContainingWorldspace;
    }
    else if (origin.FUN_006dd4f0())
    {
        start.m_pReferenceCell = origin.FUN_006dd4f0();
        start.m_bIsWorldspace = false;
        start.m_pContainingWorldspace = nullptr;
        key = start.m_pReferenceCell;
    }
    else
        return false;
    Restrictions = restrictions;
    if (start.m_pContainingWorldspace && Restrictions == 2)
        return false;
    fMaxDist = maxDistance;
    DoorLockDisposition = disposition;
    if (Restrictions != 3)
    {
        if (destination.FUN_00441110())
        {
            world = destination.FUN_00441110();
            GoalNode = true;
            cell = nullptr;
        }
        else if (destination.FUN_006dd4f0())
        {
            cell = destination.FUN_006dd4f0();
            GoalNode = false;
            world = nullptr;
        }
    }
    pLockData = locks;
    path->Start = origin.GetLocation();
    path->End = destination.GetLocation();
    AddStartNode(key, start, 1.0f);
    return FindPath(&path->Spaces, &path->Doors, true);
}
