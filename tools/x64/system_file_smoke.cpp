#include <windows.h>
#include <cassert>
#include <cstring>
#include "fnv_system_file_ops.inl"
#include "system_bodies.inl"

int main()
{
    using Size = BSSystemFile::Size;
    constexpr Size sentinel = 0xFEDCBA9876543210ull;
    Size n = sentinel;
    assert(BSSystemFile::GetFileSize("missing", n) == 1 && !n);
    assert(BSSystemFile::GetFileSize("missing\\file", n) == 2 && !n);
    {
        BSSystemFile missing("missing", 0, 0, false);
        n = sentinel;
        assert(missing.result == 1 && missing.GetSize(n) == 4 && n == 0);
        assert(missing.DoFlush() == 4);
    }
    {
        BSSystemFile file("data", 1, 1, false);
        assert(!file.result && file.Write("abc", 0x100000003ull, &n) == 0 && n == 3);
        assert(file.DoFlush() == 0);
        assert(!file.Seek(0x100000002ll, FILE_BEGIN, &n) && n == 0x100000002ull);
        assert(!file.GetSize(n) && n == 3);
    }
    {
        BSSystemFile file("data", 1, 1, false);
        assert(!file.result && !file.Write("d", 1, &n) && n == 1);
        assert(!file.Seek(-4, FILE_END, &n) && !n);
        char buf[5] = {};
        n = sentinel;
        assert(!file.Read(buf, 0x100000004ull, &n) && n == 4 && !strcmp(buf, "abcd"));
        assert(!file.Read(buf, 1, &n) && !n);
        n = sentinel;
        assert(file.Seek(-1, FILE_BEGIN, &n) == 4 && n == sentinel && file.result == 4);
        assert(!file.GetSize(n) && !file.result && n == 4);
    }
    {
        BSSystemFile file("data", 0, 0, false);
        n = sentinel;
        assert(!file.result && file.Write("x", 1, &n) == 4 && n == sentinel);
    }
    {
        BSSystemFile file("data", 1, 0, true);
        char byte = 0;
        assert(!file.result && file.Read(&byte, 1, &n) == 4 && n == sentinel);
        assert(file.Write("y", 1, &n) == 4 && n == sentinel);
        assert(file.Seek(0, FILE_BEGIN, &n) == 4 && n == sentinel);
        assert(!file.GetSize(n) && n == 4);
    }
    assert(!BSSystemFile::GetFileSize("data", n) && n == 4);
    {
        BSSystemFile exists("data", 2, 4, false);
        assert(exists.result == 4);
        BSSystemFile truncate("data", 2, 3, false);
        assert(!truncate.result && !truncate.GetSize(n) && !n);
    }
    unsigned char pixels[32], scratch[24];
    for (unsigned i = 0; i < sizeof pixels; ++i) pixels[i] = static_cast<unsigned char>(i);
    {
        BSSystemFile bmp("file.bmp", 2, 2, false);
        assert(!bmp.result);
        Encode(bmp, 4, 2, 4, pixels, scratch);
        assert(!bmp.result);
    }
    // Exclusive reopen also checks that the destructor closed the file.
    HANDLE h = CreateFileA("file.bmp", GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr);
    unsigned char actual[79] = {};
    DWORD read = 0;
    assert(h != INVALID_HANDLE_VALUE && ReadFile(h, actual, sizeof actual, &read, nullptr));
    assert(CloseHandle(h) && read == 78);
    const unsigned char expected[78] = {
        'B','M',78,0,0,0,0,0,0,0,54,0,0,0,40,0,0,0,4,0,0,0,2,0,0,0,1,0,24,0,
        0,0,0,0,24,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        16,17,18,20,21,22,24,25,26,28,29,30,0,1,2,4,5,6,8,9,10,12,13,14
    };
    assert(!memcmp(actual, expected, sizeof expected));
}
