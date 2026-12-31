// A59BE0 / A69780 also serve NiColor. A86C80 / A86CD0 call the point
// forms on the translation, between the matrix and the scale.
void NiPoint3::LoadBinary(NiStream& stream)
{
    for (float& v : components)
        FnvStartup::ReadStreamValue(stream, v);
}

void NiPoint3::SaveBinary(NiStream* stream)
{
    for (float v : components)
        FnvStartup::WriteStreamValue(*stream, v);
}

// 439090 negates 4390C0. The transform comparison reads const points.
bool NiPoint3::operator!=(const NiPoint3& p) const
{
    return !(x == p.x && y == p.y && z == p.z);
}
