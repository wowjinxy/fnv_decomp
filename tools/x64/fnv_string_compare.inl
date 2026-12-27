// Win32 00EC6DA0 compares unsigned bytes through the first NUL.
// The PC CRT returns exactly -1/0/+1, not the raw byte difference.
int __cdecl FUN_00ec6da0(const char* lhs, const char* rhs)
{
    const auto* a = reinterpret_cast<const unsigned char*>(lhs);
    const auto* b = reinterpret_cast<const unsigned char*>(rhs);
    while (*a == *b) {
        if (!*a)
            return 0;
        ++a;
        ++b;
    }
    return *a < *b ? -1 : 1;
}
