#pragma once

class NiFixedString;
bool __cdecl NiShaderFactory_RegisterGlobalShaderConstant(
    const NiFixedString& key, unsigned type, unsigned bytes, const void* data);
bool __cdecl NiShaderFactory_ReleaseGlobalShaderConstant(const NiFixedString& key);

// These callers copy a pre-interned handle before releasing the constant.
void FnvReleaseShaderConstantHandle(const char* handle);
