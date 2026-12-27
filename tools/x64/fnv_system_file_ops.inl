#include "fnv_system_file.h"

// @fnv 0x008526d0
int BSSystemFile::Read(void* buffer, Size bytes, Size* transferred)
{
    return result = DoRead(buffer, bytes, transferred);
}

// @fnv 0x00856350
int BSSystemFile::Write(const void* buffer, Size bytes, Size* transferred)
{
    return result = DoWrite(buffer, bytes, transferred);
}

// @fnv 0x008785e0
int BSSystemFile::Seek(__int64 offset, unsigned long whence, Size* position)
{
    return result = DoSeek(offset, whence, position);
}

// @fnv 0x0065c290
int BSSystemFile::GetSize(Size& bytes)
{
    return result = DoGetSize(&bytes);
}
