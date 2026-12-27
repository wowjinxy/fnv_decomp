// Native Win32 material updates. The three setters notify even for
// repeated writes. No copy occurs for m_external_emit or renderer data.
static_assert(sizeof(NiMaterialProperty) == 0x4c);
static_assert(sizeof(NiColor) == 12);
static_assert(offsetof(NiMaterialProperty, m_emit) == 0x28);
static_assert(offsetof(NiMaterialProperty, m_external_emit) == 0x34);
static_assert(offsetof(NiMaterialProperty, m_fShine) == 0x38);
static_assert(offsetof(NiMaterialProperty, m_fAlpha) == 0x3c);
static_assert(offsetof(NiMaterialProperty, m_uiRevID) == 0x44);
static_assert(offsetof(NiMaterialProperty, m_pvRendererData) == 0x48);

// 004BC480 takes one stack word, but does not test it.
void NiMaterialProperty::SetChanged(int)
{
    ++m_uiRevID;
}

// 004BC450
void NiMaterialProperty::SetEmittance(const NiColor& color)
{
    m_emit = color;
    SetChanged(1);
}

// 00654700 / 009A9350
void NiMaterialProperty::SetShine(float value)
{
    m_fShine = value;
    SetChanged(1);
}

float NiMaterialProperty::GetShine() const
{
    return m_fShine;
}

// 0068C9F0 / 00598040
void NiMaterialProperty::SetAlpha(float value)
{
    m_fAlpha = value;
    SetChanged(1);
}

float NiMaterialProperty::GetAlpha() const
{
    return m_fAlpha;
}
