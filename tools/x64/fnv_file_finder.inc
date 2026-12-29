// Included by the native overlay of bssystem/filefinder.cpp.
#include "fnv_file_finder.h"
#include "fnv_loose_files.h"
#if defined(_M_IX86)
#include <memory>
#endif

bool ArchiveManager_FindFile(const char* path, unsigned int type);
namespace fnv_00af5fa0 {
BSFile* ArchiveManager_GetFile(const char* path, unsigned int bufferSize, unsigned int type);
}
extern bool DAT_011acdf8;
extern bool DAT_011acdf9;
bool DAT_011f81e0;
extern "C" {
FileFinder* g_fileFinder = nullptr;
bool NiFile_DefaultFileAccessFunc(const char*, NiFile::OpenMode);
NiFile* NiFile_DefaultFileCreateFunc(const char*, NiFile::OpenMode, unsigned);
}
NiFile* (*DAT_011ac224)(const char*, NiFile::OpenMode, unsigned) = NiFile_DefaultFileCreateFunc;
bool (*DAT_011ac228)(const char*, NiFile::OpenMode) = NiFile_DefaultFileAccessFunc;
void NiFile_SetFileCreateFunc(NiFile* (*callback)(const char*, NiFile::OpenMode, unsigned int));

namespace {
constexpr size_t PathCapacity = 260;
constexpr unsigned SkipArchive = 1, SkipDirect = 2, SkipSearchPaths = 4, AutoArchiveType = 0xffff;

BSFile* OpenWritable(const FnvStartup::LooseFilePaths& loose, const char* name, NiFile::OpenMode mode, unsigned size)
{
    const auto& base = loose.BaseDirectory();
    const auto path = FnvStartup::LooseFilePaths::IsAbsolute(name) ? std::string(name) : base + "\\" + name;
    auto* file = new BSFile(path.c_str(), mode, size, false);
    if (file->IsGood() || file->Open(false, false))
        return file;
    delete file;
    return nullptr;
}

}

// 0x00afdc60 and 0x00afdda0. The original stored paths in an array of
// 32-bit pointers; the same search order now uses a native container.
bool FileFinder::Initialize(const char* directory, int logging)
{
    if (!loose.SetBase(directory))
        return false;
    fileLogging = logging;
    return true;
}

void FileFinder::AddPath(const char* path)
{
    loose.AddPath(path);
}

bool FileFinder::FindLoose(const char* path, char (&resolved)[260], bool direct, bool search) const
{
    return loose.Resolve(path, resolved, direct, search);
}

std::vector<std::string> FileFinder::FindPluginArchiveNames(const char* plugin, bool hasMasters) const
{
    if (loose.BaseDirectory().empty())
        return {};
    return FnvStartup::FindPluginArchives(loose.BaseDirectory() + "\\Data", plugin, hasMasters);
}

// 0x00afe220, 0x00afe0d0 and 0x00456a20.
unsigned FileFinder::FileFinder_LookForFile(char* path, unsigned flags, unsigned type)
{
    if (!FnvStartup::LooseFilePaths::IsAbsolute(path) && !(flags & SkipArchive) && DAT_011acdf8 &&
        ArchiveManager_FindFile(path, type))
    {
        return ARCHIVE;
    }
    if (!DAT_011acdf8 || DAT_011acdf9)
        flags &= ~(SkipDirect | SkipSearchPaths);
    char resolved[PathCapacity];
    if (loose.Resolve(path, resolved, !(flags & SkipDirect), !(flags & SkipSearchPaths)))
    {
        strcpy_s(path, PathCapacity, resolved);
        return HARDDRIVE;
    }
    return NOTFOUND;
}

FileFinder::FILE_LOCATION FileFinder::GetFileLocation(char* fileName, char* filePath, unsigned flags, unsigned type)
{
    char path[PathCapacity]{};
    if (fileName && fileName[0])
    {
        if (!FnvStartup::LooseFilePaths::IsAbsolute(fileName))
        {
            if (fileName[0] == '.' && (fileName[1] == '\\' || fileName[1] == '/'))
            {
                fileName += 2;
                flags |= SkipSearchPaths;
            }
            if (fileName[0] == '\\')
                ++fileName;
        }
        if (strlen(fileName) < sizeof(path))
            strcpy_s(path, fileName);
    }
    const auto found = path[0] ? static_cast<FILE_LOCATION>(FileFinder_LookForFile(
        path, flags, type == 0xffffffffu ? AutoArchiveType : type)) : NOTFOUND;
    if (filePath)
        strcpy_s(filePath, PathCapacity, found == NOTFOUND ? "" : path);
    return found;
}

FileFinder::FILE_LOCATION FileFinder::Exist(const char* name, char* path, unsigned flags, unsigned type)
{
    return g_fileFinder ? g_fileFinder->GetFileLocation(const_cast<char*>(name), path, flags, type) : NOTFOUND;
}

// 0x00afdf20: the archive manager keeps ownership and constructs its own stream.
BSFile* FileFinder::GetFile(const char* name, NiFile::OpenMode mode, unsigned size, unsigned type)
{
    if (!name || !g_fileFinder)
        return nullptr;
    if (mode == NiFile::WRITE_ONLY || mode == NiFile::APPEND_ONLY)
        return OpenWritable(g_fileFinder->loose, name, mode, size);
    if (mode != NiFile::READ_ONLY)
        return nullptr;
    char resolved[PathCapacity];
    const auto location = Exist(name, resolved, 0, type);
    if (location == ARCHIVE)
    {
        if (auto* file = fnv_00af5fa0::ArchiveManager_GetFile(resolved, size, type == 0xffffffffu ? AutoArchiveType : type))
            return file;
        if (!g_fileFinder->FindLoose(name, resolved, true, true))
            return nullptr;
    }
    else if (location != HARDDRIVE)
        return nullptr;
    auto* stream = new BSFile(resolved, mode, size, false);
    if (!stream->Open(false, false))
    {
        delete stream;
        return nullptr;
    }
    return stream;
}

NiFile* FileFinder::GetFile(const char* path, int mode, unsigned size, unsigned type)
{
    return mode >= NiFile::READ_ONLY && mode <= NiFile::APPEND_ONLY
         ? GetFile(path, static_cast<NiFile::OpenMode>(mode), size, type) : nullptr;
}

namespace FnvStartup {
BSFile* OpenGameFile(const char* path, int mode, unsigned size, unsigned type)
{
    return mode >= NiFile::READ_ONLY && mode <= NiFile::APPEND_ONLY
         ? FileFinder::GetFile(path, static_cast<NiFile::OpenMode>(mode), size, type) : nullptr;
}
}

NiFile* FileFinder_GetFile_(const char* path, int mode, unsigned size)
{
    return FileFinder::GetFile(path, static_cast<NiFile::OpenMode>(mode), size, AutoArchiveType);
}

namespace {
NiFile* CreateStream(const char* path, NiFile::OpenMode mode, unsigned size)
{
    return FileFinder::GetFile(path, mode, size, AutoArchiveType);
}
bool AccessStream(const char* path, NiFile::OpenMode mode)
{
    if (mode == NiFile::READ_ONLY)
        return FileFinder::Exist(path, nullptr, 0, AutoArchiveType) != FileFinder::NOTFOUND;
    return NiFile_DefaultFileAccessFunc(path, mode);
}
}

bool FnvStartup::InitializeFileFinder(const char* baseDirectory, int logging, bool secondary)
{
#if defined(_M_IX86)
    // 00AFDC60 publishes one finder. Keep native reconfiguration of a live
    // finder; only a successful first initialization transfers ownership.
    if (!g_fileFinder)
    {
        auto finder = std::make_unique<FileFinder>();
        if (!finder->Initialize(baseDirectory, logging))
            return false;
        g_fileFinder = finder.release();
    }
    else if (!g_fileFinder->Initialize(baseDirectory, logging))
        return false;
#else
    static FileFinder finder;
    if (!finder.Initialize(baseDirectory, logging))
        return false;
    if (!g_fileFinder)
        g_fileFinder = &finder;
#endif
    NiFile_SetFileCreateFunc(CreateStream);
    NiFile_SetFileAccessFunc(AccessStream);
    DAT_011f81e0 = secondary;
    return true;
}
#if defined(_M_IX86)
// 0086BD00 -> 0086BD40(1) -> 00AFDCF0. The native container owns
// the search strings. Do not unregister NiFile callbacks on shutdown.
void FnvStartup::DestroyFileFinder()
{
    auto* finder = g_fileFinder;
    if (!finder)
        return;
    finder->ClearSearchPaths();
    if (g_fileFinder == finder)
        g_fileFinder = nullptr;
    delete finder;
}
#endif
void FnvStartup::RegisterSearchPath(const char* path)
{
    if (g_fileFinder)
        g_fileFinder->AddPath(path);
}
bool FnvStartup::ResolveLooseFile(const char* path, char (&resolved)[260], unsigned flags)
{
    resolved[0] = 0;
    return g_fileFinder && g_fileFinder->FindLoose(path, resolved, !(flags & SkipDirect), !(flags & SkipSearchPaths));
}

std::vector<std::string> FnvStartup::FindPluginArchiveNames(const char* plugin, bool hasMasters)
{
    return g_fileFinder ? g_fileFinder->FindPluginArchiveNames(plugin, hasMasters) : std::vector<std::string>{};
}
