
// Functions are listed by their @fnv annotations; compile flags inferred from the PC code.

void* __cdecl _NiMalloc_00aa1070(unsigned int a);
void* __cdecl memmove(void* d, const void* s, size_t n);
#include "../../../../include/NiShaderError.h"

// Allocates a buffer of size b, copies a into it, stores the pointer and size in c and d, and returns false with an error if a or b is zero.
// @fnv 0x00e98370
// pdb: NiD3DShaderProgramCreatorObj::LoadShaderCodeFromBuffer | NiD3DShaderProgramCreatorObj.obj | retail, string-set bridge, high
// pdb params: pvBuffer, uiBufferSize, pvCode, uiCodeSize, pvConstantData, uiConstantSize, bRecoverable
bool __stdcall CopyShaderBuffer(int pvBuffer, int uiBufferSize, int* pvCode, int* uiCodeSize, int* pvConstantData, int* uiConstantSize, int bRecoverable)
{
    *pvCode = 0;
    *uiCodeSize = 0;
    *pvConstantData = 0;
    *uiConstantSize = 0;
    if (pvBuffer != 0 && uiBufferSize != 0)
    {
        void* pBuffer = _NiMalloc_00aa1070((unsigned int)uiBufferSize);
        *pvCode = (int)pBuffer;
        memmove(pBuffer, (const void*)pvBuffer, (unsigned int)uiBufferSize);
        *uiCodeSize = uiBufferSize;
        return true;
    }
    NiShaderFactory_ReportError(1, bRecoverable, "Invalid shader buffer\n");
    return false;
}

extern "C" const char str_010f1338[];
extern "C" const char str_010f1628[];
extern "C" const char str_010f12a8[];

extern "C" void* __cdecl FUN_00ec61c0(void* d, int v, unsigned int n);
extern "C" void __cdecl _NiFree_00aa10f0(void* p);
bool __cdecl NiD3DShaderProgramFactory_ResolveShaderFileName(const char* pcOriginalName, char* pcTrueName, unsigned int uiStringLen);

extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char*, unsigned int, unsigned int, void*,
                                                             unsigned int, unsigned int, void*);
extern "C" __declspec(dllimport) unsigned int __stdcall GetFileSize(void*, unsigned int*);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void*, void*, unsigned int, unsigned int*, void*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);


// Resolves a file path, opens it, reads its entire contents into a newly allocated buffer, and returns the buffer and size via out parameters.
// @fnv 0x00e981f0
// src: XBOX_PDB 0x00e981f0
// pdb: NiD3DShaderProgramCreatorObj::LoadShaderCodeFromFile | NiD3DShaderProgramCreatorObj.obj | retail, string-set bridge, high
// pdb params: pcFileName, pvCode, uiCodeSize, pvConstantData, uiConstantSize, bRecoverable
// pdb locals: dwBytesRead, acShaderPath, hFile, pbyData, dwSize
bool __stdcall NiD3DShaderProgramCreatorObj_LoadShaderCodeFromFile(const char* pcFileName, void** pvCode, unsigned int* uiCodeSize,
                            unsigned int* pvConstantData, unsigned int* uiConstantSize, int bRecoverable)
{
    char szResolvedPath[0x104];
    void* hFile;
    unsigned int uiFileSize;
    unsigned int uiBytesRead;
    void* pBuffer;

    *pvCode = 0;
    *uiCodeSize = 0;
    *pvConstantData = 0;
    *uiConstantSize = 0;

    if (pcFileName == 0 || *pcFileName == 0)
    {
        NiShaderFactory_ReportError(1, bRecoverable, str_010f12a8);
        return false;
    }

    if (!NiD3DShaderProgramFactory_ResolveShaderFileName(pcFileName, szResolvedPath, 0x104))
    {
        NiShaderFactory_ReportError(1, bRecoverable, str_010f1338, pcFileName);
        return false;
    }

    hFile = CreateFileA(szResolvedPath, 0x80000000, 1, 0, 3, 0, 0);
    if (hFile == (void*)-1)
    {
        NiShaderFactory_ReportError(1, bRecoverable, str_010f1628, szResolvedPath);
        return false;
    }

    uiFileSize = GetFileSize(hFile, 0);
    pBuffer = _NiMalloc_00aa1070(uiFileSize + 4);
    if (pBuffer == 0)
    {
        return false;
    }
    FUN_00ec61c0(pBuffer, 0, uiFileSize + 4);
    ReadFile(hFile, pBuffer, uiFileSize, &uiBytesRead, 0);
    CloseHandle(hFile);
    if (uiBytesRead != uiFileSize)
    {
        _NiFree_00aa10f0(pBuffer);
        return false;
    }
    *uiCodeSize = uiFileSize;
    *pvCode = pBuffer;
    return true;
}
