// 010EEDA4 uses a different set of virtuals from 010EF39C. In particular,
// the 8-argument transform method is slot 24, not 25. Preserve the order
// and constness of the native signatures at the recovered packet boundary.
static_assert(sizeof(NiD3DShader) == 0x3c && offsetof(NiD3DShader, m_bUsesNiRenderState) == 0x24);
static_assert(offsetof(NiD3DShader, m_spShaderDecl) == 0x28 && offsetof(NiD3DShader, m_uiCurrentPass) == 0x38);
static_assert(offsetof(NiD3DPass, m_spPixelShader) == 0x44 && offsetof(NiD3DPass, m_spVertexShader) == 0x5c);

NiD3DShader::NiD3DShader()
    : m_bUsesNiRenderState(false), m_bUsesNiLightState(false),
      m_pkRenderStateGroup(nullptr), m_uiCurrentPass(0) {}

bool NiD3DShader::Initialize() { return NiD3DShaderInterface::Initialize(); } // E80570
bool NiD3DShader::SetupGeometry(NiGeometry* geom) { return ::SetupGeometry(this, nullptr, geom); }

template<class T>
static T* shaderPacket(const T* value) { return const_cast<T*>(value); }

unsigned NiD3DShader::GetGeometryRenderCount(NiGeometry* geom, const NiSkinInstance* skin,
    NiGeometryBufferData* data, const NiPropertyState* props, const NiDynamicEffectState* effects,
    const NiTransform& world, const NiBound& bound)
{
    return ::SetupGeometryShader(this, nullptr, geom, shaderPacket(skin), data, shaderPacket(props),
        shaderPacket(effects), shaderPacket(&world), shaderPacket(&bound));
}

// E805B0, pass slot +08. The pass index is always zero here.
unsigned NiD3DShader::UpdateGeometryEffects(NiGeometry* geom, const NiSkinInstance* skin,
    NiGeometryBufferData* data, const NiPropertyState* props, const NiDynamicEffectState* effects,
    const NiTransform& world, const NiBound& bound)
{
    return DAT_0126f74c->SetupRenderingPass(geom, skin, data, props, effects, &world, &bound, 0);
}

unsigned NiD3DShader::RenderPartitionedSkinGeometry(NiGeometry* geom, const NiSkinInstance* skin,
    const NiSkinPartition::Partition* partition, NiGeometryBufferData* data, const NiPropertyState* props, const NiDynamicEffectState* effects,
    const NiTransform& world, const NiBound& bound)
{
    return ::SetupTransformations(this, nullptr, geom, shaderPacket(skin), shaderPacket(partition), data,
        shaderPacket(props), shaderPacket(effects), shaderPacket(&world), shaderPacket(&bound));
}

unsigned NiD3DShader::RenderPartitionedGeometry(NiGeometry* geom, const NiSkinInstance* skin,
    const NiSkinPartition::Partition* partition, NiGeometryBufferData* data, const NiPropertyState* props, const NiDynamicEffectState* effects,
    const NiTransform& world, const NiBound& bound)
{
    return fnv_00e811d0::RenderPartitionedSkinGeometry(this, nullptr, geom, shaderPacket(skin),
        shaderPacket(partition), data, shaderPacket(props), shaderPacket(effects), shaderPacket(&world),
        shaderPacket(&bound));
}

NiGeometryBufferData* NiD3DShader::vPrepareGeometryForRendering(NiGeometry* geom,
    const NiSkinPartition::Partition* partition, NiGeometryBufferData* data, const NiPropertyState* props)
{
    return reinterpret_cast<NiGeometryBufferData*>(PrepareShaderAndStreams(this, nullptr,
        reinterpret_cast<GeometryQ*>(geom), reinterpret_cast<SkinPartitionQ*>(shaderPacket(partition)),
        reinterpret_cast<GeomBufferDataQ*>(data), shaderPacket(props)));
}

unsigned NiD3DShader::RenderUnpartitionedGeometry(NiGeometry* geom, const NiSkinInstance* skin,
    NiGeometryBufferData* data, const NiPropertyState* props, const NiDynamicEffectState* effects,
    const NiTransform& world, const NiBound& bound)
{
    return ::UpdateGeometryEffects(this, nullptr, geom, shaderPacket(skin), data, shaderPacket(props),
        shaderPacket(effects), shaderPacket(&world), shaderPacket(&bound));
}

int NiD3DShader::HasPasses() { return IsRendererActive(); }
int NiD3DShader::GetMaxPasses() { return ::GetPassCount(this, nullptr); }

bool NiD3DShader::SetUsesVertexShader(bool active) // B79D80
{
    m_bUsesNiRenderState = active;
    return true;
}
NiD3DShaderDeclaration* NiD3DShader::SelectVertexDeclaration() { return m_spShaderDecl.m_pObject; }
void NiD3DShader::UseShaderDeclaration(NiD3DShaderDeclaration* decl)
{
    ::UseShaderDeclaration(this, nullptr, decl);
}
void NiD3DShader::UnloadShader() { ::UnloadShader(this, nullptr); }

// E814F0/E81500 assume a current pass, unlike the unload and recreate calls.
bool NiD3DShader::IsShaderAvailable() { return DAT_0126f74c->m_spVertexShader.m_pObject != nullptr; }
bool NiD3DShader::CanRenderGeometry() { return DAT_0126f74c->m_spVertexShader.m_pObject != nullptr; }
bool NiD3DShader::IsShaderSupported() { return DAT_0126f74c->m_spPixelShader.m_pObject != nullptr; }
bool NiD3DShader::IsShaderValid() { return DAT_0126f74c->m_spPixelShader.m_pObject != nullptr; }
