// AA0390. The base and map constructors own the live-object count,
// 37 zeroed buckets, and both virtual tables.
static_assert(sizeof(NiShaderFactory) == 0x24);
static_assert(offsetof(NiShaderFactory, m_kGlobalConstantMap) == 0x08);
static_assert(offsetof(NiShaderFactory, m_pfnClassCreate) == 0x18);
static_assert(offsetof(NiShaderFactory, m_pfnRunParser) == 0x1c);
static_assert(offsetof(NiShaderFactory, m_pfnErrorCallback) == 0x20);

NiShaderFactory::NiShaderFactory()
    : m_kGlobalConstantMap(37), m_pfnClassCreate(nullptr),
      m_pfnRunParser(nullptr), m_pfnErrorCallback(nullptr) {}

// These are the PC base implementations, not the D3D overrides. In particular,
// AA05A0 switches to this table before dispatching slots 8 and 13 via the global.
NiShader* NiShaderFactory::RetrieveShader(const char*, unsigned, bool) { return nullptr; } // B57FC0
NiShader* NiShaderFactory::FindShader(const char*, unsigned) { return nullptr; } // A8F410
bool NiShaderFactory::ReleaseShaderFromLibrary(NiShader*) { return false; } // C9A420
bool NiShaderFactory::ReleaseShaderByName(const char*, unsigned) { return false; } // AA00C0
void NiShaderFactory::InsertShader(NiShader*, unsigned) {} // D070A0
void NiShaderFactory::RemoveShader(const char*, unsigned) {} // D070A0
void NiShaderFactory::RemoveAllShaders() {} // A29680
bool NiShaderFactory::IsDefaultImplementation(NiShader*) { return false; } // C9A420
void NiShaderFactory::InsertLibrary(NiShaderLibrary*) {} // A89AF0
NiShaderLibrary* NiShaderFactory::FindLibrary(const char*) { return nullptr; } // A38DE0
void NiShaderFactory::RemoveLibrary(const char*) {} // A89AF0
void NiShaderFactory::RemoveAllLibraries() {} // A29680
NiShaderLibrary* NiShaderFactory::GetFirstLibrary() { return nullptr; } // E7CD40
NiShaderLibrary* NiShaderFactory::GetNextLibrary() { return nullptr; } // E7CD40
