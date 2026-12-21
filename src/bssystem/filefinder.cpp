#define FNV64_BSSIMPLELIST_CUSTOM_NEW
#define FNV64_BSSIMPLELIST_CUSTOM_DELETE
#include "../../include/BSSimpleList.h"
// bssystem/filefinder.cpp: FileFinder, Loader_S (12 functions)

#include "../../include/MemoryManager.h"
#include "../../include/BSFile.h"
#include "../../include/IOManager.h"
#include "../../include/OSGlobals.h"
#include "filefinder_filefinder_decls.h"
#include "../../include/Archive.h"
#include "archive_lookup.h"
#include <cstring>

__forceinline void* BSFile::operator new(size_t size)
{
    return g_memoryManager.Allocate(size);
}

// Returns the file location from g_fileFinder's lookup for fileName, or NOTFOUND when g_fileFinder is null.
// @fnv 0x00456a20
// pdb: FileFinder::Exist | FileFinder.obj | retail, upstream name already matches, high
// pdb params: apName, apFilePath, aiFlags, aiArchiveType
// pdb locals: pexistFileName, eres, pext, cpext, ilen
FileFinder::FILE_LOCATION __cdecl FileFinder::Exist(const char* apName, char* apFilePath, unsigned int aiFlags,
                                                    unsigned int aiArchiveType)
{
    FILE_LOCATION result;
    if (g_fileFinder)
        result = g_fileFinder->GetFileLocation((char*)apName, apFilePath, aiFlags, aiArchiveType);
    else
        result = NOTFOUND;
    return result;
}

// @fnv 0x00afe0d0
// pdb: FileFinder::Locate | TES.obj | debug, call graph, medium
// pdb params: apName, apFilePath, aiFlags, aiArchiveType
FileFinder::FILE_LOCATION FileFinder::GetFileLocation(char* fileName, char* filePath, unsigned int flags,
                                                      unsigned int archiveType)
{
    char path[260];
    char unused[4];
    FILE_LOCATION result;

    if (archiveType == 0xffffffff)
        archiveType = 0xffff;
    unused[0] = 0;
    result = NOTFOUND;

    if (fileName[1] == ':')
    {
        flags |= 5;
    }
    else if (fileName[0] == '.' && fileName[1] == '\\')
    {
        flags |= 4;
        fileName += 2;
    }

    if (fileName[0] == '\\')
        strcpy_s(path, 260, fileName + 1);
    else
        strcpy_s(path, 260, fileName);

    result = (FILE_LOCATION)FileFinder_LookForFile(path, flags, archiveType);
    if (result == NOTFOUND)
    {
        if (filePath)
            filePath[0] = 0;
    }
    else if (filePath)
    {
        strcpy_s(filePath, 260, path);
    }
    return result;
}

// Resolves name through g_fileFinder and returns a BSFile or archive file for the given mode, buffer size and archive type, or null.
// @fnv 0x00afdf20
// pdb: FileFinder::GetFile | FileFinder.obj | retail, upstream name already matches, high
// pdb params: apName, aeMode, aiSize
BSFile* FileFinder::GetFile(const char* apName, NiFile::OpenMode aeMode, unsigned int aiSize, unsigned int aiArchiveType)
{
    // These local identifiers preserve MSVC9 stack-slot ordering.
    bool bFileFound;
    FILE_LOCATION pFile;     // Location returned by GetFileLocation.
    BSFile* pInputFile = 0;  // Resulting file stream.
    char cFileName[780];
    if (g_fileFinder)
    {
        if (aeMode == 1)
        {
            pInputFile = new BSFile(apName, (int)aeMode, aiSize, false);
        }
        else
        {
            pFile = g_fileFinder->GetFileLocation((char*)apName, cFileName, 0, aiArchiveType);
            bFileFound = false;
            if (pFile != NOTFOUND)
            {
                if (pFile == ARCHIVE)
                {
                    if (!pInputFile)
                        pInputFile = ArchiveManager::GetFile(cFileName, aiSize, aiArchiveType);
                    else
                        bFileFound = true;
                }
                else
                {
                    pInputFile = new BSFile(cFileName, (int)aeMode, aiSize, false);
                    static_cast<BSFile*>(pInputFile)->Open(false, false);
                }
            }
        }
    }
    return pInputFile;
}

struct FUN_00afe220_shell : public FileFinder
{
    int FileFinder_LookForFile(char*, unsigned int, unsigned int);
};

int __cdecl FUN_00ecbf05(const char*, int);
unsigned int __cdecl _strlen(const char*);
int __cdecl __strnicmp(const char*, const char*, unsigned int);
int __cdecl _strcpy_s(char*, unsigned int, const char*);
int __cdecl _strcat_s(char*, unsigned int, const char*);
extern bool DAT_011acdf8;
extern bool DAT_011acdf9;
struct PathArr_S
{
    void* pVtbl;
    const char** pData;
    unsigned int uiSize;
    __forceinline unsigned int GetSize() const
    {
        unsigned int r = uiSize;
        return r;
    }
};
__forceinline unsigned int StrLenFI(const char* s)
{
    unsigned int n = _strlen(s);
    return n;
}
struct FinderCalls_S
{
    bool IsFlag2Clear(unsigned int, unsigned int);
    bool IsFlag4Clear(unsigned int, unsigned int);
};

// @fnv 0x00afe220
// src: COMMUNITY 0x00afe220
// pdb: FileFinder::LookForFile | FileFinder.obj | retail, upstream name already matches, high
// pdb params: apFilePath, aiFlags
int FUN_00afe220_shell::FileFinder_LookForFile(char* apFilePath, unsigned int aiFlags, unsigned int aiArchiveType)
{
    char acFullPath[260];
    if (!(aiFlags & 1) && ArchiveManager_FindFile(apFilePath, aiArchiveType))
        return 2;
    if (!DAT_011acdf8 || DAT_011acdf9)
        aiFlags = 0;
    if (reinterpret_cast<FinderCalls_S*>(this)->IsFlag2Clear(aiFlags, aiArchiveType) &&
        FUN_00ecbf05(apFilePath, 0) != -1)
        return 1;
    if (reinterpret_cast<FinderCalls_S*>(this)->IsFlag4Clear(aiFlags, aiArchiveType))
    {
        unsigned int uiPathCount = reinterpret_cast<PathArr_S*>(this)->GetSize();
        for (unsigned int uiIndex = 0; uiIndex < uiPathCount; uiIndex++)
        {
            const char* pcPrefix = reinterpret_cast<PathArr_S*>(this)->pData[uiIndex];
            if (pcPrefix && __strnicmp(apFilePath, pcPrefix, StrLenFI(pcPrefix)))
            {
                _strcpy_s(acFullPath, 0x104, pcPrefix);
                _strcat_s(acFullPath, 0x104, apFilePath);
                if (FUN_00ecbf05(acFullPath, 0) != -1)
                {
                    _strcpy_s(apFilePath, 0x104, acFullPath);
                    return 1;
                }
            }
        }
    }
    return 0;
}

int __cdecl _sprintf_s(char*, unsigned int, const char*, ...);
bool __cdecl TESRenderer_GetFullScreen();
// The shared classes lack these out-of-line accessors; a single fastcall argument preserves their ECX-only ABI.
// IOManager's 0x18 getter and 0x64 queue call bind to 0x004491f0 and 0x00446da0; OSGlobals' window getter is 0x0044ddc0.
int __fastcall GetBackgroundLoadingCount(IOManager* manager);
int __fastcall GetPendingLoadingTaskCount(IOManager* manager);
void* __fastcall GetLoadingStatusWindow(OSGlobals* globals);
extern IOManager* DAT_01202d98;
extern OSGlobals* g_osGlobals;
extern const char* DAT_011a2fe8;
extern bool DAT_011c3bfc;
struct Loader_S
{
    int CallVirtual17();
    int ModelLoader_GetBackgroundCloningCount();
    void UpdateLoadingStatus();
};

// @fnv 0x00446cb0
void Loader_S::UpdateLoadingStatus()
{
    if (!TESRenderer_GetFullScreen())
    {
        int iPost = CallVirtual17();
        int iRefs = ModelLoader_GetBackgroundCloningCount();
        int iBackground = GetBackgroundLoadingCount(DAT_01202d98);
        int iTasks = GetPendingLoadingTaskCount(DAT_01202d98);
        if (iBackground || iRefs || iPost || iTasks)
        {
            char buffer[260];
            _sprintf_s(buffer, 0x104,
                       "Loading %d references( %d background cloning ) and %d tasks( %d post processing )", iPost,
                       iRefs, iBackground, iTasks);
            DAT_011c3bfc = true;
        }
        else if (DAT_011c3bfc)
        {
            DAT_011c3bfc = false;
            SetWindowTextA(static_cast<HWND>(GetLoadingStatusWindow(g_osGlobals)), DAT_011a2fe8);
        }
    }
}

struct FUN_00afe1f0_shell : public FileFinder
{
    unsigned int FindFile(char*, unsigned int);
};

// @fnv 0x00afe1f0
unsigned int FUN_00afe1f0_shell::FindFile(char* pcPath, unsigned int uiFlags)
{
    return this->FileFinder_LookForFile(pcPath, uiFlags, 0xffff);
}

int __cdecl FileFinder_BuildFileList(int apSearchName, int apBaseFilename, int aiArchiveType, int apFileList);

// @fnv 0x00afe400
// src: COMMUNITY 0x00afe400
int __cdecl FileFinder_BuildFileList_(int a2, int a1)
{
    return FileFinder_BuildFileList(a2, a1, 0xffff, 0);
}

int __cdecl FileFinder_BuildFileList(int, int, unsigned int, int);

// @fnv 0x00afe590
// src: COMMUNITY 0x00afe590
int __cdecl FileFinder_BuildSingleFileList_1(int a1, int a2, int a3)
{
    return FileFinder_BuildFileList(a1, a2, 0xffffu, a3);
}

// @fnv 0x00afe7b0
// src: GUESS 0x00afe7b0 (confidence: medium)
bool __cdecl FileFinder_GetFileTime_Thunk(char const* a, _FILETIME& b)
{
    return FileFinder::GetFileTime(a, b, 0xffff);
}

// @fnv 0x00afe7d0
// src: COMMUNITY 0x00afe7d0
// pdb: FileFinder::GetFileTime | FileFinder.obj | retail, call graph, high
// pdb params: apFileName, arFileTime
bool FileFinder::GetFileTime(const char* apFileName, _FILETIME& arFileTime, unsigned int aiArchiveType)
{
    arFileTime = {};
    if (!apFileName || !*apFileName)
        return false;
    // Keep the archive alive while reading its name, including during a remount.
    auto owner = FnvStartup::FindArchiveOwner(apFileName, aiArchiveType);
    if (owner)
        apFileName = owner->FileName();

    // 0x00b01b60: use the last write time, not creation or access time.
    WIN32_FIND_DATAA data;
    HANDLE file = FindFirstFileA(apFileName, &data);
    if (file == INVALID_HANDLE_VALUE)
        return false;
    FindClose(file);
    arFileTime = data.ftLastWriteTime;
    return true;
}

inline void DeadQ6()
{
    int a[6];
}
class Actor;
bool __cdecl FileFinder_PlatformFindSingleFile(const char*);
size_t __cdecl strlen(const char*);
const char* __cdecl strrchr(const char*, int);
void* __cdecl _memmove(void*, const void*, unsigned int);
void __cdecl strcat_s(char*, size_t, const char*);
#include "../../include/BSSimpleList.h"
template <class T> inline BSSimpleList<T>::BSSimpleList() { m_item = 0; m_pkNext = 0; }
template <class T> inline BSSimpleList<T>::~BSSimpleList() { RemoveAll(); }
template <class T> inline bool BSSimpleList<T>::IsEmpty() { return (m_pkNext == 0 && m_item == 0) ? 1 : 0; }
template <class T> inline void* BSSimpleList<T>::operator new(size_t size) { return g_memoryManager.Allocate(size); }
template <class T> inline void BSSimpleList<T>::operator delete(void* p) { g_memoryManager.Deallocate(p); }
inline void CopyQ(char* d, const char* s, unsigned int n)
{
    _memmove(d, s, n);
}
inline void CatQ(char* d, unsigned int n, const char* s)
{
    strcat_s(d, n, s);
}
// Validates a path and name, builds a combined string, adds it to a BSSimpleList, and returns the list or null if empty.
// @fnv 0x00afe5b0
// src: COMMUNITY 0x00afe5b0
// pdb: FileFinder::BuildSingleFileList | FileFinder.obj | retail, upstream name already matches, high
// pdb params: apSearchName, apBaseFilename, apFileList
BSSimpleList<Actor*>* __cdecl FileFinder_BuildSingleFileList(const char* apSearchName, const char* apBaseFilename, int aiArchiveType, BSSimpleList<Actor*>* apFileList)
{
    BSSimpleList<Actor*>* list7 = apFileList;
    if (!list7)
        list7 = new BSSimpleList<Actor*>;
    bool ok = false;
    if (!DAT_011acdf8 || DAT_011acdf9)
        ok = FileFinder_PlatformFindSingleFile(apSearchName);
    if (!ok)
        ok = ArchiveManager_FindFile(apSearchName, aiArchiveType);
    if (ok)
    {
        unsigned int len5 = strlen(apBaseFilename);
        const char* s6 = strrchr(apBaseFilename, '\\');
        const char* sA = strrchr(apSearchName, '\\');
        if (s6 && sA)
        {
            len5 -= strlen(s6 + 1);
            unsigned int total = len5 + strlen(sA + 1) + 1;
            char* buf = new char[total];
            CopyQ(buf, apBaseFilename, len5);
            buf[len5] = 0;
            CatQ(buf, total, sA + 1);
            list7->AddHead((Actor* const&)buf);
        }
    }
    if (list7->IsEmpty())
    {
        delete list7;
        list7 = 0;
    }
    DeadQ6();
    return list7;
}

char* __cdecl strstr(const char*, const char*);
struct FileMatchList
{
    void* data;
    FileMatchList* next;
    FileMatchList()
    {
        data = 0;
        next = 0;
    }
    ~FileMatchList()
    {
        RemoveAll();
    }
    void RemoveAll()
    {
        while (next)
        {
            FileMatchList* following = next->next;
            next->next = 0;
            delete next;
            next = following;
        }
        data = 0;
    }
    bool IsEmpty() const
    {
        return next == 0 && data == 0;
    }
    static void* operator new(size_t size)
    {
        return g_memoryManager.Allocate(size);
    }
    static void operator delete(void* object)
    {
        g_memoryManager.Deallocate(object);
    }
};
FileMatchList* FileFinder_BuildSingleFileList(const char*, const char*, unsigned int, FileMatchList*);
void CollectDirectoryEntries(const char*, const char*, FileMatchList*);
void ArchiveManager_AddToFileList(FileMatchList*, const char*, const char*, unsigned int);
// Finds files matching a pattern in a directory, using wildcards or exact match, and returns a list of matches.
// @fnv 0x00afe420
// src: COMMUNITY 0x00afe420
// pdb: FileFinder::BuildFileList | FileFinder.obj | retail, upstream name already matches, high
// pdb params: apSearchName, apBaseFilename
FileMatchList* FileFinder_BuildFileList(const char* apSearchName, const char* apBaseFilename, unsigned int aiArchiveType, FileMatchList* apFileList)
{
    if (!apSearchName || !apBaseFilename)
        return 0;
    if (!strstr(apSearchName, "*") && !strstr(apSearchName, "?"))
        return FileFinder_BuildSingleFileList(apSearchName, apBaseFilename, aiArchiveType, apFileList);
    FileMatchList* matches = apFileList;
    if (!matches)
        matches = new FileMatchList;
    if (!DAT_011acdf8 || DAT_011acdf9)
        CollectDirectoryEntries(apSearchName, apBaseFilename, matches);
    ArchiveManager_AddToFileList(matches, apSearchName, apBaseFilename, aiArchiveType);
    if (matches->IsEmpty())
    {
        delete matches;
        matches = 0;
    }
    return matches;
}
