// 00B67200 / 6290 / 62E0 / 6330. The last three use +AC, +B0, +B4.
// Their slots hold NiPointer<NiTexture>; the array itself is not replaced.
static_assert(offsetof(BSShaderPPLightingProperty, spTextures) == 0xac);
static_assert(sizeof(NiPointer<NiTexture>) == 4);
static_assert(sizeof(BSShaderPPLightingProperty::spTextures) == 6 * 4);

namespace {
void ReplaceLightingTexture(NiPointer<NiTexture>& slot, NiTexture* next)
{
    NiRefObject* previous = slot.m_pObject;
    if (previous == next)
        return;
    if (previous)
        previous->DecRef();
    slot.m_pObject = next;
    if (next)
        next->AcquireReference();
}
}

void BSShaderPPLightingProperty::SetTexture(int type, unsigned index, NiTexture* value)
{
    ReplaceLightingTexture(spTextures[type][index], value);
}

NiTexture* BSShaderPPLightingProperty::GetTexture(int type, unsigned index)
{
    return spTextures[type][index].m_pObject; // 00B67260
}

NiTexture* BSShaderPPLightingProperty::GetBaseTexture()
{
    return spTextures[0][0].m_pObject; // 00B67280
}

void BSShaderPPLightingProperty::SetDiffuseTexture(unsigned index, NiTexture* value)
{
    ReplaceLightingTexture(spTextures[0][index], value);
}

void BSShaderPPLightingProperty::SetNormalTexture(unsigned index, NiTexture* value)
{
    ReplaceLightingTexture(spTextures[1][index], value);
}

void BSShaderPPLightingProperty::SetSpecularTexture(unsigned index, NiTexture* value)
{
    ReplaceLightingTexture(spTextures[2][index], value);
}
