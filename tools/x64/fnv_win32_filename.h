#pragma once
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

// 00AA27D0 splits into five buffers. Both image conversion paths use
// the final buffer for the platform directory, not the extension.
class FileNameComponents {
public:
    char m_acFolderPath[256];
    char m_acDriveLetter[3];
    char m_acExtension[256];
    char m_acBaseName[256];
    char m_acDirectoryComponent[256];

    FileNameComponents(const char*);
    int SetFullPath(const char*);
    bool BuildFullPath(char*, unsigned int);
    void SetDrive(const char* path) { strcpy_s(m_acDriveLetter, 3, path); }
    void SetDir(const char* path) { strcpy_s(m_acFolderPath, 256, path); }
    void SetPlatformSubDir(const char* path) { strcpy_s(m_acDirectoryComponent, 256, path); }
    const char* GetDir() const { return m_acFolderPath; }
};
static_assert(sizeof(FileNameComponents) == 0x403);
static_assert(offsetof(FileNameComponents, m_acDriveLetter) == 0x100);
static_assert(offsetof(FileNameComponents, m_acExtension) == 0x103);
static_assert(offsetof(FileNameComponents, m_acBaseName) == 0x203);
static_assert(offsetof(FileNameComponents, m_acDirectoryComponent) == 0x303);

char* __cdecl SafeStrcat(char*, unsigned int, const char*);
bool __cdecl NiPath_Standardize(char*);
