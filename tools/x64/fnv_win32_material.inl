// NiMaterialProperty, PC vtable 0109D6C4. The renderer owns no property
// reference; its material cache is invalidated before NiProperty teardown.
static_assert(offsetof(NiMaterialProperty, m_iIndex) == 0x18);
static_assert(offsetof(NiMaterialProperty, m_spec) == 0x1c);
static_assert(offsetof(NiMaterialProperty, m_fEmitMult) == 0x40);
static_assert(NiProperty::MATERIAL == 2);
static volatile long materialIndex = 1; // 011AA070

// @fnv 0x00a75650
NiMaterialProperty::NiMaterialProperty()
    : m_spec(0, 0, 0), m_emit(0, 0, 0), m_external_emit(nullptr),
      m_fShine(4.0f), m_fAlpha(1.0f), m_fEmitMult(1.0f)
{
    m_iIndex = FnvWin32InterlockedIncrement(&materialIndex);
    m_uiRevID = 1;
    m_pvRendererData = nullptr;
}

// @fnv 0x00a756f0
NiMaterialProperty::~NiMaterialProperty()
{
    if (NiRenderer::ms_pRenderer)
        NiRenderer::ms_pRenderer->PurgeMaterial(this);
}

enum NiProperty::Type NiMaterialProperty::GetType() const { return MATERIAL; }

// @fnv 0x00a75730
NiObject* NiMaterialProperty::MakeClone(CloningProcess& process)
{
    if (!m_spControllers)
    {
        NiObject::CopyMemberData(this, process);
        return this;
    }
    auto* copy = new NiMaterialProperty;
    CopyMaterialMembers(copy, process);
    return copy;
}

// @fnv 0x00a755f0
void NiMaterialProperty::CopyMaterialMembers(NiMaterialProperty* copy, CloningProcess& process)
{
    NiObjectNET::CopyMemberData(copy, process);
    copy->m_spec = m_spec;
    copy->m_emit = m_emit;
    copy->m_external_emit = m_external_emit;
    copy->m_fShine = m_fShine;
    copy->m_fAlpha = m_fAlpha;
    copy->m_fEmitMult = m_fEmitMult;
}

// @fnv 0x00a75790
void NiMaterialProperty::LoadBinary(NiStream& stream)
{
    NiProperty::LoadBinary(stream);
    const bool legacy = stream.m_BSStreamHeader.uiVersion < 26;
    if (legacy)
    {
        NiColor ignored(0, 0, 0);
        ignored.LoadBinary(stream);
        ignored.LoadBinary(stream);
    }
    m_spec.LoadBinary(stream);
    m_emit.LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_fShine);
    FnvStartup::ReadStreamValue(stream, m_fAlpha);
    if (!legacy)
        FnvStartup::ReadStreamValue(stream, m_fEmitMult);
}

// @fnv 0x00a758c0
void NiMaterialProperty::SaveBinary(NiStream& stream)
{
    NiObjectNET::SaveBinary(stream);
    m_spec.SaveBinary(stream);
    m_emit.SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_fShine);
    FnvStartup::WriteStreamValue(stream, m_fAlpha);
    FnvStartup::WriteStreamValue(stream, m_fEmitMult);
}

// @fnv 0x00a75960
bool NiMaterialProperty::IsEqual(NiObject* other) const
{
    if (!NiObjectNET::IsEqual(other))
        return false;
    const auto* rhs = static_cast<NiMaterialProperty*>(other);
    return m_spec.r == rhs->m_spec.r && m_spec.g == rhs->m_spec.g && m_spec.b == rhs->m_spec.b &&
           m_emit.r == rhs->m_emit.r && m_emit.g == rhs->m_emit.g && m_emit.b == rhs->m_emit.b &&
           m_external_emit == rhs->m_external_emit && m_fShine == rhs->m_fShine &&
           m_fAlpha == rhs->m_fAlpha && m_fEmitMult == rhs->m_fEmitMult;
}

// @fnv 0x00a75a70
void NiMaterialProperty::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiProperty::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, m_spec.GetViewerString("m_spec"));
    AppendViewerString(*strings, m_external_emit ? m_external_emit->GetViewerString("m_external_emit")
                                                : m_emit.GetViewerString("m_emit"));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fShine", m_fShine));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fAlpha", m_fAlpha));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fEmitMult", m_fEmitMult));
}
