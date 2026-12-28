// 006FC490 only creates the pair when the land slot is empty and
// the parent exists. Both calls dispatch through the NiAVObject slot.
static void AttachTerrainRoots(const NiPointer<NiNode>& parent)
{
    static_assert(sizeof(NiNode) == 0xac, "Win32 terrain node");
    if (!static_cast<NiNode*>(g_011d86a8) && static_cast<NiNode*>(parent))
    {
        g_011d86a8 = new NiNode(0);
        parent->AttachChildInAvailableSlot(static_cast<NiAVObject*>(g_011d86a8.operator->()), true);
        g_011d8690 = new NiNode(0);
        parent->AttachChildInAvailableSlot(static_cast<NiAVObject*>(g_011d8690.operator->()), true);
    }
}
