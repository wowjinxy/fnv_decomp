#include "fnv_win32_d3d_shader_types.h"
#include "NiD3DShader.h"

// A8F480, E818C0 and E7C680: return the descriptor, not its parent.
const NiRTTI FnvShaderTypes::shader("NiShader", nullptr);
const NiRTTI FnvShaderTypes::interfaceType("NiD3DShaderInterface", &shader);
const NiRTTI FnvShaderTypes::d3d("NiD3DShader", &interfaceType);
const NiRTTI* NiShader::GetRTTI() const { return &FnvShaderTypes::shader; }
const NiRTTI* NiD3DShaderInterface::GetRTTI() const { return &FnvShaderTypes::interfaceType; }
const NiRTTI* NiD3DShader::GetRTTI() const { return &FnvShaderTypes::d3d; }
