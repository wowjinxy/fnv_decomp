// x64 implementations of the real NiD3D shader wrappers. The surrounding
// legacy shader units still have unrelated 32-bit layout stand-ins.
#pragma pack(push, 8)
#include "fnv_dx9_program_factory.h"
#include "fnv_shader_package.h"
#include <algorithm>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <utility>
#pragma pack(pop)

#include "NiD3DPixelShader.h"
#include "NiD3DVertexShader.h"
#include "NiD3DShaderProgramCreator.h"
#include "NiShaderConstantMapEntry.h"
#include "NiRTTI.h"
#if defined(_M_IX86)
#include "fnv_win32_program_cache.h"
#endif

using Microsoft::WRL::ComPtr;

namespace {
const NiRTTI gpuProgramRTTI("NiGPUProgram", nullptr);
const NiRTTI d3dProgramRTTI("NiD3DShaderProgram", &gpuProgramRTTI);
const NiRTTI d3dPixelRTTI("NiD3DPixelShader", &d3dProgramRTTI);

template<typename T>
void AssignCom(T*& field, T* next) noexcept
{
    if (next)
        next->AddRef();
    if (field)
        field->Release();
    field = next;
}

void CopyShaderName(char*& field, const char* source)
{
    std::unique_ptr<char[]> next;
    if (source && *source)
    {
        const auto bytes = std::strlen(source) + 1;
        next = std::make_unique<char[]>(bytes);
        std::memcpy(next.get(), source, bytes);
    }
    delete[] field;
    field = next.release();
}

void UnbindIfActive(IDirect3DDevice9* device, IDirect3DVertexShader9* program)
{
    if (device && program)
    {
        ComPtr<IDirect3DVertexShader9> current;
        if (SUCCEEDED(device->GetVertexShader(current.GetAddressOf())) && current.Get() == program)
            device->SetVertexShader(nullptr);
    }
}

void UnbindIfActive(IDirect3DDevice9* device, IDirect3DPixelShader9* program)
{
    if (device && program)
    {
        ComPtr<IDirect3DPixelShader9> current;
        const HRESULT result = device->GetPixelShader(current.GetAddressOf());
        // D3DCREATE_PUREDEVICE does not support this query. In that case
        // use the PC purge path's unconditional unbind (0x00e699c0).
        if (FAILED(result) || current.Get() == program)
            device->SetPixelShader(nullptr);
    }
}

// PC 0x00a9b8b0 maps flags 0..13 to the same attribute codes. Assembly
// shader writers select BOOL=1, INT=3, otherwise float. Array writers
// accept only matrix flags 8 and 9.
unsigned AttributeType(const NiShaderConstantMapEntry& entry)
{
    return entry.m_uiFlags & 0xffu;
}

bool SetConstant(IDirect3DDevice9* device, bool vertex, NiShaderConstantMapEntry* entry,
                 const void* source, unsigned count)
{
    if (!entry)
        return false;
    if (!source)
        source = entry->m_pvDataSource;
    if (!source)
        return false;
    if (!count)
        count = entry->m_uiRegisterCount ? entry->m_uiRegisterCount : 1;
    if (vertex && (entry->m_uiFlags & 0xf0000000u) == 0x20000000u && entry->m_pvDataSource)
    {
        std::memmove(entry->m_pvDataSource, source, entry->m_uiDataSize);
        return true;
    }
    if (!device)
        return false;
    const auto reg = entry->m_uiShaderRegister;
    switch (AttributeType(*entry))
    {
    case 1: return SUCCEEDED(vertex ? device->SetVertexShaderConstantB(reg, static_cast<const BOOL*>(source), count)
                                    : device->SetPixelShaderConstantB(reg, static_cast<const BOOL*>(source), count));
    case 3: return SUCCEEDED(vertex ? device->SetVertexShaderConstantI(reg, static_cast<const int*>(source), count)
                                    : device->SetPixelShaderConstantI(reg, static_cast<const int*>(source), count));
    default: return SUCCEEDED(vertex ? device->SetVertexShaderConstantF(reg, static_cast<const float*>(source), count)
                                     : device->SetPixelShaderConstantF(reg, static_cast<const float*>(source), count));
    }
}

bool SetConstantArray(IDirect3DDevice9* device, bool vertex, NiShaderConstantMapEntry* entry,
                      const void* source, unsigned count, unsigned stride, const unsigned short* order)
{
    if (!entry || !source || !order || (AttributeType(*entry) != 8 && AttributeType(*entry) != 9))
        return false;
    if (!count)
        return true;
    if (!stride || count > (std::numeric_limits<unsigned>::max)() / stride)
        return false;
    const bool store = vertex && (entry->m_uiFlags & 0xf0000000u) == 0x20000000u && entry->m_pvDataSource;
    if (!store && (!device || UINT_MAX - entry->m_uiShaderRegister < count * stride))
        return false;
    const auto bytes = sizeof(float) * 4ull * stride;
    for (unsigned i = 0; i < count; ++i)
    {
        const auto* element = static_cast<const unsigned char*>(source) + bytes * order[i];
        if (store)
            std::memmove(static_cast<unsigned char*>(entry->m_pvDataSource) + bytes * i, element, entry->m_uiDataSize);
        else
        {
            const auto* floats = reinterpret_cast<const float*>(element);
            const unsigned reg = entry->m_uiShaderRegister + i * stride;
            if (FAILED(vertex ? device->SetVertexShaderConstantF(reg, floats, stride)
                              : device->SetPixelShaderConstantF(reg, floats, stride)))
                return false;
        }
    }
    return true;
}
}

NiGPUProgram::ProgramType NiGPUProgram::GetProgramType() { return m_eProgramType; }

NiD3DShaderProgram::NiD3DShaderProgram(IDirect3DDevice9* device, ProgramType type) noexcept
    : m_pszName(nullptr), m_pszShaderProgramName(nullptr), m_uiCodeSize(0), m_pvCode(nullptr),
      m_pkCreator(nullptr), m_pkD3DDevice(nullptr), m_pkD3DRenderer(nullptr), m_pkD3DRenderState(nullptr)
{
    m_eProgramType = type;
    SetNativeDevice(device);
}

NiD3DShaderProgram::NiD3DShaderProgram(void* renderer, int type) throw()
    : NiD3DShaderProgram(FnvStartup::ActiveProgramDevice(), static_cast<ProgramType>(type))
{
    m_pkD3DRenderer = static_cast<GraphicsRenderer*>(renderer);
}

NiD3DShaderProgram::NiD3DShaderProgram(NiD3DRenderer* renderer, int type) throw()
    : NiD3DShaderProgram(static_cast<void*>(renderer), type) {}

NiD3DShaderProgram::~NiD3DShaderProgram() { UpdateFields_00e89840(); }
void NiD3DShaderProgram::DeleteThis() { delete this; }
const NiRTTI* NiD3DShaderProgram::GetRTTI() const { return &d3dProgramRTTI; }

// PC 0x00e7cd40 is the same null type-query on all the geometry slots.
NiNode* NiD3DShaderProgram::IsSceneNode() { return nullptr; }
BSFadeNode* NiD3DShaderProgram::IsFadeNode() { return nullptr; }
BSMultiBoundNode* NiD3DShaderProgram::IsMultiBoundNode() { return nullptr; }
NiGeometry* NiD3DShaderProgram::IsGeometry() { return nullptr; }
NiTriBasedGeom* NiD3DShaderProgram::IsTriBasedGeom() { return nullptr; }
NiTriStrips* NiD3DShaderProgram::IsTriStrips() { return nullptr; }
NiTriShape* NiD3DShaderProgram::IsTriShape() { return nullptr; }
BSSegmentedTriShape* NiD3DShaderProgram::IsSegmentedTriShape() { return nullptr; }
BSResizableTriShape* NiD3DShaderProgram::IsResizableTriShape() { return nullptr; }
NiParticles* NiD3DShaderProgram::IsParticlesGeom() { return nullptr; }
NiLines* NiD3DShaderProgram::IsLineGeometry() { return nullptr; }
bhkNiCollisionObject* NiD3DShaderProgram::IsBhkNiCollisionObject() { return nullptr; }
bhkBlendCollisionObject* NiD3DShaderProgram::IsBhkBlendCollisionObject() { return nullptr; }
bhkRigidBody* NiD3DShaderProgram::IsBhkRigidBody() { return nullptr; }
bhkLimitedHingeConstraint* NiD3DShaderProgram::IsBhkLimitedHingeConstraint() { return nullptr; }
unsigned NiD3DShaderProgram::GetNumberOfVariables() { return 0; } // ASM/base programs have no D3DX table
#if defined(_M_IX86)
char* NiD3DShaderProgram::GetVariableName(unsigned) { return nullptr; } // +4C: A38DE0, ret 4
#else
char* NiD3DShaderProgram::GetVariableName(unsigned) { return m_pszName; }
#endif
char* NiD3DShaderProgram::GetName() { return m_pszName; }
void NiD3DShaderProgram::SetName(char* name)
{
    CopyShaderName(m_pszName, name);
}
char* NiD3DShaderProgram::GetProgramProfile() { return m_pszShaderProgramName; }
void NiD3DShaderProgram::SetShaderProfile(char* profile)
{
    CopyShaderName(m_pszShaderProgramName, profile);
}
unsigned NiD3DShaderProgram::GetCodeSize() { return m_uiCodeSize; }
void* NiD3DShaderProgram::GetCode() { return m_pvCode; }
void NiD3DShaderProgram::SetProgramCode(unsigned bytes, void* code)
{
    // The creator transfers the allocated block in retail slot 27
    // (0x00be0ab0). Adopt its lifetime, then copy to our aligned storage.
    if (code == m_pvCode)
        return;
    std::unique_ptr<void, decltype(&FnvStartup::FreeLegacyShaderCode)> owned(code, FnvStartup::FreeLegacyShaderCode);
    CopyProgramCode(bytes, code);
}
void NiD3DShaderProgram::CopyProgramCode(unsigned bytes, const void* code)
{
    if ((!code && bytes) || bytes % sizeof(DWORD))
        throw std::invalid_argument("unaligned D3D9 shader bytecode");
    std::unique_ptr<DWORD[]> copy;
    if (bytes)
    {
        copy = std::make_unique<DWORD[]>(bytes / sizeof(DWORD));
        std::memcpy(copy.get(), code, bytes);
    }
    delete[] static_cast<DWORD*>(m_pvCode);
    m_uiCodeSize = bytes;
    m_pvCode = copy.release();
}
NiD3DShaderProgramCreator* NiD3DShaderProgram::GetCreator() { return m_pkCreator; }
void NiD3DShaderProgram::SetCreator(NiD3DShaderProgramCreator* creator) { m_pkCreator = creator; }
IDirect3DDevice9* NiD3DShaderProgram::NativeDevice() const noexcept
{
    return reinterpret_cast<IDirect3DDevice9*>(m_pkD3DDevice);
}
void NiD3DShaderProgram::SetNativeDevice(IDirect3DDevice9* device) noexcept
{
    auto* held = NativeDevice();
    AssignCom(held, device);
    // Only a COM interface may be read by these remaining legacy callers.
    m_pkD3DDevice = reinterpret_cast<Direct3DDeviceInterface*>(held);
}
void NiD3DShaderProgram::SetD3DDevice(Direct3DDeviceInterface* device)
{
    SetNativeDevice(reinterpret_cast<IDirect3DDevice9*>(device));
}
void NiD3DShaderProgram::SetD3DRenderState(ShaderPassRenderer* state) { m_pkD3DRenderState = state; }
void NiD3DShaderProgram::SetShaderObject(GraphicsRenderer* renderer)
{
    m_pkD3DRenderer = renderer;
    SetNativeDevice(renderer ? FnvStartup::ActiveProgramDevice() : nullptr);
}
void NiD3DShaderProgram::UpdateFields_00e89840()
{
    SetName(nullptr);
    SetShaderProfile(nullptr);
    CopyProgramCode(0, nullptr);
    SetCreator(nullptr);
    SetShaderObject(nullptr);
    SetD3DRenderState(nullptr);
}
void NiD3DShaderProgram::SetShaderCode(unsigned bytes, void* code)
{
    SetProgramCode(bytes, code);
}
bool NiD3DShaderProgram::SetShaderConstant(NiShaderConstantMapEntry*, void*, unsigned) { return false; }
bool NiD3DShaderProgram::SetShaderConstantArray(NiShaderConstantMapEntry*, void*, unsigned, unsigned,
                                               unsigned short*) { return false; }

NiD3DPixelShader::NiD3DPixelShader(IDirect3DDevice9* device)
    : NiD3DShaderProgram(device, PROGRAM_PIXEL), m_hShader(nullptr) {}
NiD3DPixelShader::NiD3DPixelShader(GraphicsRenderer* renderer)
    : NiD3DShaderProgram(static_cast<void*>(renderer), PROGRAM_PIXEL), m_hShader(nullptr) {}
NiD3DPixelShader::NiD3DPixelShader(NiD3DRenderer* renderer)
    : NiD3DShaderProgram(renderer, PROGRAM_PIXEL), m_hShader(nullptr) {}
NiD3DPixelShader::~NiD3DPixelShader()
{
#if defined(_M_IX86)
    FnvProgramCache::Release(this); // E89970: before the handle and name are released.
#endif
    UnloadShader();
}
void NiD3DPixelShader::DeleteThis() { delete this; }
const NiRTTI* NiD3DPixelShader::GetRTTI() const { return &d3dPixelRTTI; }
IDirect3DPixelShader9* NiD3DPixelShader::NativeShader() const noexcept
{
    return reinterpret_cast<IDirect3DPixelShader9*>(m_hShader);
}
GeometryRelatedType* NiD3DPixelShader::GetD3DPixelShader() { return m_hShader; }
void NiD3DPixelShader::SetD3DPixelShader(GeometryRelatedType* shader)
{
    if (m_hShader != shader)
    {
        UnloadShader();
        m_hShader = shader; // takes one COM reference (0x00be0b20)
    }
}
void NiD3DPixelShader::UnloadShader()
{
    if (auto* shader = NativeShader())
    {
        UnbindIfActive(NativeDevice(), shader);
        m_hShader = nullptr;
        shader->Release();
    }
}
bool NiD3DPixelShader::EnsureNativeShader()
{
    if (m_hShader)
        return true;
    if (m_pkCreator)
        return m_pkCreator->Recreate(this) && m_hShader;
    IDirect3DPixelShader9* shader = nullptr;
    const auto* code = static_cast<const DWORD*>(m_pvCode);
    if (!NativeDevice() || !FnvStartup::ShaderPackage::IsProgram(code, m_uiCodeSize / sizeof(DWORD),
            FnvStartup::ShaderPackage::Stage::Pixel) || FAILED(NativeDevice()->CreatePixelShader(code, &shader)))
        return false;
    m_hShader = reinterpret_cast<GeometryRelatedType*>(shader);
    return true;
}
void NiD3DPixelShader::BuildVertexShader() { EnsureNativeShader(); }
bool NiD3DPixelShader::SetShaderConstant(NiShaderConstantMapEntry* entry, void* source, unsigned count)
{
    return SetConstant(NativeDevice(), false, entry, source, count);
}
bool NiD3DPixelShader::SetShaderConstantArray(NiShaderConstantMapEntry* entry, void* source, unsigned count,
                                             unsigned stride, unsigned short* order)
{
    return SetConstantArray(NativeDevice(), false, entry, source, count, stride, order);
}

const NiRTTI NiD3DVertexShader::ms_kRTTI("NiD3DVertexShader", &d3dProgramRTTI);
NiD3DVertexShader::NiD3DVertexShader(IDirect3DDevice9* device)
    : NiD3DShaderProgram(device, PROGRAM_VERTEX), m_bSoftwareVP(false), m_uiUsage(0), m_hShader(nullptr), m_hDecl(nullptr) {}
NiD3DVertexShader::NiD3DVertexShader(void* renderer)
    : NiD3DShaderProgram(renderer, PROGRAM_VERTEX), m_bSoftwareVP(false), m_uiUsage(0), m_hShader(nullptr), m_hDecl(nullptr) {}
NiD3DVertexShader::NiD3DVertexShader(GraphicsRenderer* renderer)
    : NiD3DVertexShader(static_cast<void*>(renderer)) {}
NiD3DVertexShader::~NiD3DVertexShader()
{
#if defined(_M_IX86)
    FnvProgramCache::Release(this); // E89B70
#endif
    UnloadShader();
    SetVertexDeclaration(nullptr);
}
const NiRTTI* NiD3DVertexShader::GetRTTI() const { return &ms_kRTTI; }
unsigned NiD3DVertexShader::GetShaderUsage() const { return m_uiUsage; } // 0x00be0b90
void NiD3DVertexShader::SetShaderUsage(unsigned usage) { m_uiUsage = usage; }
IDirect3DVertexShader9* NiD3DVertexShader::GetVertexShaderHandle() const { return NativeShader(); } // 0x00e95d50
int NiD3DVertexShader::IsRecreated() { return GetVertexShaderHandle() != nullptr; }
void NiD3DVertexShader::SetD3DPixelShader(void* shader)
{
    SetD3DPixelShader(static_cast<RenderableGeometry*>(shader));
}
void NiD3DVertexShader::SetD3DPixelShader(RenderableGeometry* shader)
{
    if (m_hShader != shader)
    {
        UnloadShader();
        m_hShader = shader; // takes one COM reference (0x00be0bb0)
    }
}
IDirect3DVertexShader9* NiD3DVertexShader::NativeShader() const noexcept
{
    return reinterpret_cast<IDirect3DVertexShader9*>(m_hShader);
}
COMUnknownInterface* NiD3DVertexShader::GetShaderDeclaration() const { return m_hDecl; }
void NiD3DVertexShader::SetVertexDeclaration(void* declaration)
{
    auto* next = static_cast<IDirect3DVertexDeclaration9*>(declaration);
    auto* old = reinterpret_cast<IDirect3DVertexDeclaration9*>(m_hDecl);
    AssignCom(old, next);
    m_hDecl = reinterpret_cast<COMUnknownInterface*>(old);
}
bool NiD3DVertexShader::UsesSoftwareVP() const { return m_bSoftwareVP; } // 0x00be0be0
void NiD3DVertexShader::SetSoftwareVertexProcessing(bool software) { m_bSoftwareVP = software; }
void NiD3DVertexShader::UnloadShader()
{
    if (auto* shader = NativeShader())
    {
        UnbindIfActive(NativeDevice(), shader);
        m_hShader = nullptr;
        shader->Release();
    }
}
bool NiD3DVertexShader::EnsureNativeShader()
{
    if (m_hShader)
        return true;
    if (m_pkCreator)
        return m_pkCreator->Recreate(this) && m_hShader;
    IDirect3DVertexShader9* shader = nullptr;
    const auto* code = static_cast<const DWORD*>(m_pvCode);
    if (!NativeDevice() || !FnvStartup::ShaderPackage::IsProgram(code, m_uiCodeSize / sizeof(DWORD),
            FnvStartup::ShaderPackage::Stage::Vertex) || FAILED(NativeDevice()->CreateVertexShader(code, &shader)))
        return false;
    m_hShader = reinterpret_cast<RenderableGeometry*>(shader);
    return true;
}
void NiD3DVertexShader::BuildVertexShader() { EnsureNativeShader(); }
bool NiD3DVertexShader::SetShaderConstant(NiShaderConstantMapEntry* entry, void* source, unsigned count)
{
    return SetConstant(NativeDevice(), true, entry, source, count);
}
bool NiD3DVertexShader::SetShaderConstantArray(NiShaderConstantMapEntry* entry, void* source, unsigned count,
                                              unsigned stride, unsigned short* order)
{
    return SetConstantArray(NativeDevice(), true, entry, source, count, stride, order);
}

namespace FnvStartup {
DX9ProgramFactory::DX9ProgramFactory(IDirect3DDevice9& device) : m_device(&device)
{
    m_vertexPrograms.reserve(59);
    m_pixelPrograms.reserve(59);
}
DX9ProgramFactory::~DX9ProgramFactory() = default;

bool DX9ProgramFactory::OpenPackage(const char* path)
{
    auto next = std::make_shared<ShaderPackage>();
    if (next->Open(path) != ShaderPackage::Status::Ready)
        return false;
    const std::lock_guard<std::mutex> hold(m_lock);
    m_package = std::move(next);
    return true;
}

void DX9ProgramFactory::ClosePackage()
{
    const std::lock_guard<std::mutex> hold(m_lock);
    m_package.reset();
}

ShaderCode DX9ProgramFactory::Lookup(const char* name, bool vertex)
{
    const std::lock_guard<std::mutex> hold(m_lock);
    const auto* program = m_package ? m_package->Find(name, vertex ? ShaderPackage::Stage::Vertex
                                                                  : ShaderPackage::Stage::Pixel) : nullptr;
    return program ? ShaderCode{program->code.data(), static_cast<unsigned>(program->code.size() * sizeof(DWORD)), m_package}
                   : ShaderCode{};
}

template<class Shader, class Create>
ComPtr<Shader> DX9ProgramFactory::GetOrCreate(std::unordered_map<std::string, Entry<Shader>>& map,
                                           const char* name, ShaderCode input, bool vertex, Create create)
{
    if (!input || input.bytes < 2 * sizeof(DWORD) || input.bytes % sizeof(DWORD) || input.bytes > 64u * 1024 * 1024)
        return {};
    const auto key = name && *name ? ShaderPackage::CaseKey(name) : std::string();
    const std::lock_guard<std::mutex> hold(m_lock);
    const auto found = map.find(key);
    if (found != map.end() && found->second.code.size() * sizeof(DWORD) == input.bytes &&
        std::memcmp(found->second.code.data(), input.data, input.bytes) == 0)
        return found->second.shader;

    Entry<Shader> next;
    next.code.resize(input.bytes / sizeof(DWORD));
    std::memcpy(next.code.data(), input.data, input.bytes);
    if (!ShaderPackage::IsProgram(next.code, vertex ? ShaderPackage::Stage::Vertex : ShaderPackage::Stage::Pixel) ||
        FAILED(create(next.code.data(), next.shader.GetAddressOf())))
        return {};
    auto result = next.shader;
    if (!key.empty())
        map[key] = std::move(next);
    return result;
}

NiD3DVertexShader* DX9ProgramFactory::CreateVertex(const char* name, const char* profile, ShaderCode input)
{
    auto handle = GetOrCreate(m_vertexPrograms, name, input, true,
        [&](const DWORD* code, IDirect3DVertexShader9** output) { return m_device->CreateVertexShader(code, output); });
    if (!handle)
        return nullptr;
    std::unique_ptr<NiD3DVertexShader> result(new NiD3DVertexShader(m_device.Get()));
    result->SetName(const_cast<char*>(name));
    result->SetShaderProfile(const_cast<char*>(profile));
    result->CopyProgramCode(input.bytes, input.data);
    result->SetD3DPixelShader(static_cast<void*>(handle.Detach()));
    return result.release(); // Gamebryo callers take their usual NiPointer reference.
}

NiD3DPixelShader* DX9ProgramFactory::CreatePixel(const char* name, const char* profile, ShaderCode input)
{
    auto handle = GetOrCreate(m_pixelPrograms, name, input, false,
        [&](const DWORD* code, IDirect3DPixelShader9** output) { return m_device->CreatePixelShader(code, output); });
    if (!handle)
        return nullptr;
    std::unique_ptr<NiD3DPixelShader> result(new NiD3DPixelShader(m_device.Get()));
    result->SetName(const_cast<char*>(name));
    result->SetShaderProfile(const_cast<char*>(profile));
    result->CopyProgramCode(input.bytes, input.data);
    result->SetD3DPixelShader(reinterpret_cast<GeometryRelatedType*>(handle.Detach()));
    return result.release();
}
}
