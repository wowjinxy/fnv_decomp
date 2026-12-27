#pragma once
#include <stddef.h>

// PC BSSystemFile is not a NiFile or a polymorphic stream. The first
// word is the last public operation's result, not a vtable or a handle.
class BSSystemFile {
public:
    using Size = unsigned __int64;
    BSSystemFile(const char* path, int access, int mode, bool async);
    ~BSSystemFile();
    BSSystemFile(const BSSystemFile&) = delete;
    BSSystemFile& operator=(const BSSystemFile&) = delete;

    int Read(void* buffer, Size bytes, Size* transferred);
    int Write(const void* buffer, Size bytes, Size* transferred);
    int Seek(__int64 offset, unsigned long whence, Size* position);
    int GetSize(Size& bytes);
    static int GetFileSize(const char* path, Size& bytes);

    int result;
    int accessMode;
    int openMode;
    bool allowAsync;
    void* handle;

    int OpenFile(const char* path);
    int DoRead(void* buffer, Size bytes, Size* transferred);
    int DoWrite(const void* buffer, Size bytes, Size* transferred);
    int DoSeek(__int64 offset, unsigned long whence, Size* position);
    int DoGetSize(Size* bytes);
    int DoFlush();
    void Close();
};
static_assert(sizeof(BSSystemFile) == 0x14);
static_assert(offsetof(BSSystemFile, result) == 0);
static_assert(offsetof(BSSystemFile, accessMode) == 4);
static_assert(offsetof(BSSystemFile, openMode) == 8);
static_assert(offsetof(BSSystemFile, allowAsync) == 0x0c);
static_assert(offsetof(BSSystemFile, handle) == 0x10);
