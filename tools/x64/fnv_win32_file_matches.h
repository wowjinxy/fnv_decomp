#pragma once
#include <cstddef>
#include "MemoryManagerGlobals.h"

// The file finder owns the node allocation convention, not the filename strings.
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
static_assert(sizeof(FileMatchList) == 8 && offsetof(FileMatchList, next) == 4);

FileMatchList* FileFinder_BuildFileList(const char*, const char*, unsigned int, FileMatchList*);
bool __cdecl FindDialogueFile(char*);
