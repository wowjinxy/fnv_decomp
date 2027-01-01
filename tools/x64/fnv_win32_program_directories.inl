// 010F0CC4, slots 16..27. The two creators OR their inputs as-is; the
// upper bits of the minor version are not masked on the PC.
unsigned NiD3DShaderFactory::GetMinorPixelShaderVersion(unsigned v) { return v & 255; }
unsigned NiD3DShaderFactory::GetMajorPixelShaderVersion(unsigned v) { return (v >> 8) & 255; }
unsigned NiD3DShaderFactory::CreatePixelShaderVersion(unsigned major, unsigned minor)
{
    return ((0xffffff00u | major) << 8) | minor;
}
unsigned NiD3DShaderFactory::GetMinorVertexShaderVersion(unsigned v) { return v & 255; }
unsigned NiD3DShaderFactory::GetMajorVertexShaderVersion(unsigned v) { return (v >> 8) & 255; }
unsigned NiD3DShaderFactory::CreateVertexShaderVersion(unsigned major, unsigned minor)
{
    return ((0xfffffe00u | major) << 8) | minor;
}
const char* NiD3DShaderFactory::GetRendererString() { return "DX9"; }

// E91F20..E91FA0: the program factory can be absent. Do not change the
// supplied iterator unless E92FE0/E93000 is actually called.
const char* NiD3DShaderFactory::GetFirstProgramDirectory(void*& iter)
{
    auto* programs = NiD3DShaderProgramFactory_GetInstance();
    return programs ? programs->GetFirstName(iter) : nullptr;
}
const char* NiD3DShaderFactory::GetNextProgramDirectory(void*& iter)
{
    auto* programs = NiD3DShaderProgramFactory_GetInstance();
    return programs ? programs->GetNextName(iter) : nullptr;
}
void NiD3DShaderFactory::AddProgramDirectory(const char* path)
{
    if (auto* programs = NiD3DShaderProgramFactory_GetInstance())
        programs->AddProgramDirectory(path);
}
void NiD3DShaderFactory::RemoveProgramDirectory(const char* path)
{
    if (auto* programs = NiD3DShaderProgramFactory_GetInstance())
        programs->RemoveProgramDirectory(path);
}
void NiD3DShaderFactory::RemoveAllProgramDirectories()
{
    if (auto* programs = NiD3DShaderProgramFactory_GetInstance())
        programs->RemoveAllProgramDirectories();
}
