// Win32 00578870. The world method consumes a point by value, not a pointer.
void TESObjectREFR::GetMapNameForLocation(::BSStringT<char>& out)
{
    auto* cell = GetParentCell();
    if (cell && cell->IsInterior()) {
        out.Set(cell->TESFullName::GetFullName(), 0);
    } else if (auto* world = GetParentWorldSpace()) {
        using Name = bool(__thiscall*)(TESWorldSpace*, ::BSStringT<char>*, NiPoint3);
        auto** table = *reinterpret_cast<void***>(world);
        reinterpret_cast<Name>(table[0x138 / 4])(world, &out, *static_cast<const TESObjectREFR*>(this)->GetPos());
    } else {
        out.Set("", 0);
    }
}
