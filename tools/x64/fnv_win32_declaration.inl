// 010EE70C (DX9), 010EE7CC (abstract Direct3D declaration).
#include "fnv_dx9_vertex_buffers.h"
#include "fnv_win32_geometry_groups.h"
#include "NiGeometryData.h"
#include "NiPoint3.h"

NiD3DShaderRegisterEntry::NiD3DShaderRegisterEntry() // E76320
    : reserved(0), offset(0), input(NiShaderDeclaration::SHADERPARAM_INVALID),
      type(NiShaderDeclaration::SPTYPE_NONE), tessellator(NiShaderDeclaration::SPTESS_DEFAULT),
      usage(NiShaderDeclaration::SPUSAGE_POSITION), usageIndex(0) {}

NiD3DShaderDeclaration__ShaderRegisterStream::NiD3DShaderDeclaration__ShaderRegisterStream() // E78BD0
    : active(false), reserved(0), entries(nullptr), stride(0) {}

const NiRTTI* NiShaderDeclaration::GetRTTI() const { return &ms_RTTI; } // E766F0

// E78870, A89AF0, EE8990, E7CD40 are the actual base slot defaults.
bool NiD3DShaderDeclaration::SetFloatValues(unsigned, unsigned, float*) { return true; }
void NiD3DShaderDeclaration::SetSoftwareVertexProcessing(bool) {}
bool NiD3DShaderDeclaration::GetSoftwareVertexProcessing() { return false; }
IDirect3DVertexDeclaration9* NiD3DShaderDeclaration::GetD3DDeclaration() { return nullptr; }

bool NiDX9ShaderDeclaration::SetEntry(unsigned entry, unsigned reg, ShaderParameter input,
                                     ShaderParameterType type, unsigned stream) // E76350
{
    ShaderParameterUsage usage;
    unsigned index = 0;
    switch (input)
    {
    case SHADERPARAM_NI_POSITION: usage = SPUSAGE_POSITION; break;
    case SHADERPARAM_NI_BLENDWEIGHT: usage = SPUSAGE_BLENDWEIGHT; break;
    case SHADERPARAM_NI_BLENDINDICES: usage = SPUSAGE_BLENDINDICES; break;
    case SHADERPARAM_NI_NORMAL: usage = SPUSAGE_NORMAL; break;
    case SHADERPARAM_NI_COLOR: usage = SPUSAGE_COLOR; break;
    case SHADERPARAM_NI_TANGENT: usage = SPUSAGE_TANGENT; break;
    case SHADERPARAM_NI_BINORMAL: usage = SPUSAGE_BINORMAL; break;
    default:
        if (input < SHADERPARAM_NI_TEXCOORD0 || input > SHADERPARAM_NI_TEXCOORD7)
            return false;
        usage = SPUSAGE_TEXCOORD;
        index = input - SHADERPARAM_NI_TEXCOORD0;
    }
    return SetEntryAlt(stream, entry, reg, input, type, usage, index, SPTESS_DEFAULT);
}

unsigned NiDX9ShaderDeclaration::GetVertexStride(unsigned stream) // E765E0
{
    if (stream >= m_uiStreamCount)
        return 0;
    GetD3DDeclaration();
    return m_pkStreamEntries[stream].stride;
}

void NiDX9ShaderDeclaration::SetSoftwareVertexProcessing(bool value) { m_bSoftwareVertexProcessing = value; }
bool NiDX9ShaderDeclaration::GetSoftwareVertexProcessing() { return m_bSoftwareVertexProcessing; }

bool NiDX9ShaderDeclaration::GenerateVertexParameters(IDirect3DVertexDeclaration9** declaration,
                                                      unsigned* count) // E76630
{
    *declaration = GetD3DDeclaration();
    *count = m_uiStreamCount;
    return *declaration != nullptr;
}

// E8F040, E7A200 and A855F0. Leave the layout-specific views in the
// owning units; these callbacks borrow their arguments for the call only.
struct E7Descriptor;
struct E7Skin;
void __fastcall SetVertexDeclaration(NiGeometryBufferData*, int, COMUnknownInterface*);
unsigned __stdcall ConvertGeometryData(unsigned short, NiGeometryData*, unsigned, E7Skin*,
                                       E7Descriptor*, unsigned, void*, bool, unsigned);
void FnvDeformVertices(const NiSkinInstance*, const NiPoint3*, const NiPoint3*, unsigned,
                       NiPoint3*, NiPoint3*, NiPoint3*, NiPoint3*, unsigned);
static_assert(offsetof(NiGeometryData, m_pkBuffData) == 0x34);
static_assert(offsetof(FnvPartition, m_pkBuffData) == 0x28 && offsetof(FnvPartition, m_usVertices) == 0x1c);
static_assert(offsetof(NiGeometryBufferData, m_bIsInitialized) == 0x14);
static_assert(offsetof(NiGeometryBufferData, m_uiRegisterStreamCount) == 0x20);
static_assert(offsetof(NiGeometryBufferData, m_ppkVertexBuffers) == 0x28);

static bool ReuseBuffer(NiDX9ShaderDeclaration& declaration, NiVBChip* chip,
                        unsigned stream, unsigned count)
{
    if (!chip || !chip->m_pkVB)
        return false;
    D3DVERTEXBUFFER_DESC desc;
    chip->m_pkVB->GetDesc(&desc);
    return desc.Format == D3DFMT_VERTEXDATA && desc.Size >= declaration.GetVertexStride(stream) * count;
}

// E8BFA0: the group owns the chip. Release first, then use the group's
// allocation policy and publish the resulting borrowed slot (E69B40).
static NiVBChip* ReplaceBuffer(NiGeometryBufferData* data, unsigned stream)
{
    auto* group = data->m_pkOwnerGroup;
    group->ReleaseChip(data, stream);
    auto* chip = group->CreateChip(data, stream);
    if (!chip || stream >= data->m_uiRegisterStreamCount)
        return nullptr;
    return data->m_ppkVertexBuffers[stream] = chip;
}

NiVBChip* NiDX9ShaderDeclaration::CreateVertexBufferChip(NiGeometryData* geometry,
    NiSkinInstance* skin, NiSkinPartition::Partition* partition, unsigned mask,
    NiVBChip* chip, unsigned stream, char* destination, bool flag, unsigned extra) // E76770
{
    const unsigned short count = partition ? partition->m_usVertices : geometry->GetVertexCount();
    if (!count)
        return chip;
    IDirect3DVertexDeclaration9* declaration;
    unsigned streams;
    if (!GenerateVertexParameters(&declaration, &streams))
        return nullptr;
    auto* data = static_cast<NiGeometryBufferData*>(partition ? partition->m_pkBuffData : geometry->m_pkBuffData);
    SetVertexDeclaration(data, 0, reinterpret_cast<COMUnknownInterface*>(declaration));
    if (stream < data->m_uiRegisterStreamCount)
        data->m_puiVertexStrides[stream] = m_pkStreamEntries[stream].stride;
    if (m_pkRenderer->UsesSoftwareVertexProcessing())
        data->m_bIsInitialized = GetSoftwareVertexProcessing();

    const bool lock = !destination;
    if (lock)
    {
        if (!ReuseBuffer(*this, chip, stream, count))
        {
            chip = ReplaceBuffer(data, stream);
            if (!chip)
                return nullptr;
            mask = 0xfff;
        }
        destination = m_pkVBManager->LockVB(chip->m_pkVB, chip->m_uiOffset, chip->m_uiSize, chip->m_uiLockFlags);
    }

    const bool deform = skin && !partition;
    const auto& layout = m_pkStreamEntries[stream];
    NiPoint3 *position = nullptr, *normal = nullptr, *tangent = nullptr, *binormal = nullptr;
    for (unsigned i = 0; i < m_uiMaxStreamEntryCount; ++i)
    {
        auto& entry = layout.entries[i];
        auto* out = destination + entry.offset;
        switch (entry.input)
        {
        case SHADERPARAM_NI_POSITION:
            if (!(mask & 1)) continue;
            if (deform) { position = reinterpret_cast<NiPoint3*>(out); continue; }
            break;
        case SHADERPARAM_NI_NORMAL:
        case SHADERPARAM_NI_TANGENT:
        case SHADERPARAM_NI_BINORMAL:
            if (!(mask & 2)) continue;
            if (deform)
            {
                // E76975/E76989: argument order follows the original call.
                auto*& channel = entry.input == SHADERPARAM_NI_NORMAL ? normal :
                    entry.input == SHADERPARAM_NI_BINORMAL ? tangent : binormal;
                channel = reinterpret_cast<NiPoint3*>(out);
                continue;
            }
            break;
        case SHADERPARAM_NI_COLOR:
            if (!(mask & 4)) continue;
            break;
        default:
            if (entry.input >= SHADERPARAM_NI_TEXCOORD0 && entry.input <= SHADERPARAM_NI_TEXCOORD7 &&
                !(mask & 8)) continue;
        }
        ConvertGeometryData(count, geometry, reinterpret_cast<unsigned>(skin),
            reinterpret_cast<E7Skin*>(partition), reinterpret_cast<E7Descriptor*>(&entry),
            layout.stride, out, flag, extra);
    }
    if (deform)
        FnvDeformVertices(skin, geometry->m_pkVertex, geometry->m_pkNormal, geometry->m_usVertices,
                          position, normal, tangent, binormal, layout.stride);
    if (lock && !m_pkVBManager->UnlockVB(chip->m_pkVB))
        return nullptr;
    return chip;
}
