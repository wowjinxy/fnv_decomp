// 00469860: the existing name is historical. No table is consulted.
// Only the unsigned 0xFF form-ID range passes this check.
bool TESDataHandler::FormIDExists(unsigned int id)
{
    return id >= 0xff000000u;
}
