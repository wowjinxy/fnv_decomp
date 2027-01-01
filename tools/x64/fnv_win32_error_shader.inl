#include "NiDX9ErrorShader.h"
#include "NiBound.h"
#include "NiDX9Renderer.h"
#include "NiDX9ShaderDeclaration.h"
#include "NiShaderFactory.h"
#include "BSRenderStateGroup.h"
#include "fnv_win32_d3d_shader_types.h"
#include "fnv_win32_error_pass.inl"
#include "fnv_win32_error_values.inl"

static_assert(sizeof(NiDX9ErrorShader) == 0x40 && offsetof(NiDX9ErrorShader, m_pkPass) == 0x3c);
static_assert(offsetof(NiD3DPass, m_pkRenderStateGroup) == 0x30);
static_assert(offsetof(NiRenderer, m_spErrorShader) == 0x14);

const NiRTTI NiDX9ErrorShader::ms_RTTI("NiDX9ErrorShader", &FnvShaderTypes::d3d);
const NiRTTI* NiDX9ErrorShader::GetRTTI() const { return &ms_RTTI; } // E90550

NiDX9ErrorShader::NiDX9ErrorShader() // E909E0
{
    InitErrorShaderPass(m_pkPass);
    m_kName = NiFixedString("NiDX9ErrorShader");
    m_bIsBestImplementation = true;
}

NiDX9ErrorShader::~NiDX9ErrorShader() // E90560
{
    DAT_0126f74c = nullptr;
}

bool NiDX9ErrorShader::CreateShaderDeclaration() // E90970
{
    auto* renderer = reinterpret_cast<NiDX9Renderer*>(m_pkD3DRenderer);
    NiD3DShader::UseShaderDeclaration(NiDX9ShaderDeclaration::Create(renderer, 1, 1));
    m_spShaderDecl.m_pObject->SetEntry(0, 0, NiShaderDeclaration::SHADERPARAM_NI_POSITION,
                                     NiShaderDeclaration::SPTYPE_FLOAT3, 0);
    return true;
}

bool NiDX9ErrorShader::Initialize() // E90A50
{
    if (!m_bInitialized) {
        if (!NiD3DShader::Initialize())
            return false;
        CreateShaderDeclaration();
    }
    return true;
}

// E90590: the pass's group, not the shader's group at +2C.
unsigned NiDX9ErrorShader::SetupGeometryShader(NiGeometry* geom, const NiSkinInstance* skin,
    NiGeometryBufferData* data, const NiPropertyState* props, const NiDynamicEffectState* effects,
    const NiTransform& world, const NiBound& bound)
{
    const auto save = [this](unsigned key, unsigned value) {
        auto& group = m_pkPass->m_pkRenderStateGroup;
        if (!group)
            group = D3DRenderStateGroup::GetCurrentRenderStateGroup();
        group->SetRenderState(key, value, true);
    };
    save(D3DRS_TEXTUREFACTOR, FnvErrorValues::Color());
    save(D3DRS_SPECULARENABLE, 0);
    save(D3DRS_ALPHABLENDENABLE, 0);
    save(D3DRS_ALPHATESTENABLE, 0);
    save(D3DRS_STENCILENABLE, 0);
    return NiShader::SetupGeometryShader(geom, skin, data, props, effects, world, bound);
}

unsigned NiDX9ErrorShader::RenderPartitionedSkinGeometry(NiGeometry* geom, const NiSkinInstance*,
    const NiSkinPartition::Partition*, NiGeometryBufferData* data, const NiPropertyState* props,
    const NiDynamicEffectState* effects, const NiTransform& world, const NiBound& bound)
{
    // E90760 discards both skin inputs, and only perturbs the local translation.
    NiTransform copy = world;
    FnvErrorValues::Jitter(copy, bound.m_fRadius);
    return NiD3DShader::RenderPartitionedSkinGeometry(geom, nullptr, nullptr, data, props, effects, copy, bound);
}

// E6E6E0 releases the previous binding before publishing the new one.
static void BindErrorShader(NiShader*& slot, NiShader* shader)
{
    if (shader && shader != slot) {
        if (slot)
            slot->DecRefCount();
        slot = shader;
        shader->IncRefCount();
    }
}

bool NiDX9Renderer::CreateErrorShader() // E7363E..E73677
{
    NiShaderFactory::GetInstance();
    auto* shader = new NiDX9ErrorShader;
    shader->Initialize(); // E73661 ignores AL, even if initialization failed.
    BindErrorShader(m_spErrorShader, shader);
    return true;
}
