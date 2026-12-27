// Win32 0043A2E0. The label belongs to the destination, not the source.
void TeleportableReference::GetTeleportCellMapName(::BSStringT<char>& out)
{
    if (m_pLinkedDoorReference)
        m_pLinkedDoorReference->GetMapNameForLocation(out);
    else
        out.Set("", 0);
}
