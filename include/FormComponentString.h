#pragma once

// PC 00408DA0: the component owns the buffer. Only a null pointer selects
// the shared empty string (01011584); a non-null blank buffer is borrowed.
inline char* FormComponentString(char* buffer)
{
    static char empty[] = "";
    return buffer ? buffer : empty;
}
