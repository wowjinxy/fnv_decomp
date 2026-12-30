// 00A72010. The renderer sees the light before the base returns its list cells.
static_assert(sizeof(NiLight) == 0xf0);
NiLight::~NiLight()
{
    auto* renderer = NiRenderer::ms_pRenderer;
    if (renderer) {
        using Release = void(__thiscall*)(NiRenderer*, NiLight*);
        (*reinterpret_cast<Release**>(renderer))[62](renderer, this);
    }
}

// 00A721E0
void NiLight::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiDynamicEffect::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(FnvLightTypes::Light.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fDimmer", m_fDimmer));
    AppendViewerString(*strings, m_kAmb.GetViewerString("m_kAmb"));
    AppendViewerString(*strings, m_kDiff.GetViewerString("m_kDiff"));
    AppendViewerString(*strings, m_kSpec.GetViewerString("m_kSpec"));
}

// 00A71EC0. The effect copy leaves the destination's own index and lists intact.
void NiLight::CopyMemberData(NiLight* clone, CloningProcess& process)
{
    NiDynamicEffect::CopyMemberData(clone, process);
    clone->m_fDimmer = m_fDimmer;
    clone->m_kAmb = m_kAmb;
    clone->m_kDiff = m_kDiff;
    clone->m_kSpec = m_kSpec;
}
