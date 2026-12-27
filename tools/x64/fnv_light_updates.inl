// 004BC280 / 004BC2E0 / 0050DD50. All three call 004BC2C0.
static_assert(offsetof(NiLight, revID) == 0xa8);
static_assert(offsetof(NiLight, m_kAmb) == 0xc8);
static_assert(offsetof(NiLight, m_kDiff) == 0xd4);
static_assert(offsetof(NiLight, m_kSpec) == 0xe0);
static_assert(offsetof(NiLight, m_pMaterialData) == 0xec);

void NiLight::SetAmbientColor(const NiColor& value)
{
    m_kAmb = value;
    IncRevisionID();
}

void NiLight::SetDiffuseColor(const NiColor& value)
{
    m_kDiff = value;
    IncRevisionID();
}

void NiLight::SetSpecularColor(const NiColor& value)
{
    m_kSpec = value;
    IncRevisionID();
}
