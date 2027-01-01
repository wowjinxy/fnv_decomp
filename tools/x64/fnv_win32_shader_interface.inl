// 010EF39C, slots 47..58. Unbound interface has no declaration,
// resources or programs. The two device notification calls take NO
// arguments (A29680), unlike the declaration setter (A89AF0).
static_assert(sizeof(NiD3DShaderInterface) == 0x24);
static_assert(offsetof(NiD3DShaderInterface, m_pkD3DDevice) == 0x14);
static_assert(offsetof(NiD3DShaderInterface, m_pkD3DRenderer) == 0x18);
static_assert(offsetof(NiD3DShaderInterface, m_pkD3DRenderState) == 0x1c);
static_assert(offsetof(NiD3DShaderInterface, m_bIsBestImplementation) == 0x20);

// E81A50/E81AB0. Both borrowed pointers are cleared before the
// device's Release callback. The string and ref count belong to NiShader.
NiD3DShaderInterface::~NiD3DShaderInterface()
{
    m_pkD3DRenderer = nullptr;
    m_pkD3DRenderState = nullptr;
    if (m_pkD3DDevice) {
        using Release = unsigned long(__stdcall*)(Direct3DDeviceInterface*);
        (*reinterpret_cast<Release**>(m_pkD3DDevice))[2](m_pkD3DDevice);
        m_pkD3DDevice = nullptr;
    }
}

NiD3DShaderDeclaration* NiD3DShaderInterface::SelectVertexDeclaration() { return nullptr; }
void NiD3DShaderInterface::UseShaderDeclaration(NiD3DShaderDeclaration*) {}
void NiD3DShaderInterface::HandleResetDevice() {}
void NiD3DShaderInterface::HandleLostDevice() {}
void NiD3DShaderInterface::UnloadShader() {}
// EE8990 is shared by these four queries.
bool NiD3DShaderInterface::IsShaderAvailable() { return false; }
bool NiD3DShaderInterface::CanRenderGeometry() { return false; }
bool NiD3DShaderInterface::IsShaderSupported() { return false; }
bool NiD3DShaderInterface::IsShaderValid() { return false; }
bool NiD3DShaderInterface::IsShaderEnabled() { return m_bIsBestImplementation; } // B79D90
void NiD3DShaderInterface::SetIsBest(bool best) { m_bIsBestImplementation = best; } // B79DA0
