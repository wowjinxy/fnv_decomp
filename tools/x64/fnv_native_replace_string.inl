// PC 0x0044A8C0: the character assignment used by the 0x0044A880
// end-of-string operation. The existing declaration takes references.
namespace fnv_0044a880 {
void __cdecl std_char_traits_char_assign(char& destination, const char& source)
{
    destination = source;
}
}

// PC 0x0044A970, called by ReplaceSubstring (0x007AB0A0). Use this
// receiver's own storage; the other string projections are distinct types.
namespace fnv_007ab0a0 {
using ReplaceString = std::basic_string<char, std::char_traits<char>, std::allocator<char>>;

static_assert(offsetof(ReplaceString, _Bx) == sizeof(void*), "proxy precedes storage");
static_assert(sizeof(ReplaceString::_Bx) == 16, "inline string capacity");
static_assert(offsetof(ReplaceString, _Mysize) == sizeof(void*) + 16, "string size");
static_assert(offsetof(ReplaceString, _Myres) == sizeof(void*) + 20, "string capacity");
static_assert(sizeof(ReplaceString) == sizeof(void*) + 24, "string layout");

char* ReplaceString::_Myptr()
{
    return _Myres >= 16u ? _Bx._Ptr : _Bx._Buf;
}

// PC 0x0044AB90 compares addresses, including for unrelated input buffers.
bool ReplaceString::_Inside(const char* source)
{
    if (!source || reinterpret_cast<uintptr_t>(source) < reinterpret_cast<uintptr_t>(_Myptr()) ||
        reinterpret_cast<uintptr_t>(_Myptr() + _Mysize) <= reinterpret_cast<uintptr_t>(source))
        return false;
    else
        return true;
}

// PC 0x0044A880: the caller already selected and sized the storage.
void ReplaceString::_Eos(unsigned int size)
{
    char zero = 0;
    _Mysize = size;
    fnv_0044a880::std_char_traits_char_assign(_Myptr()[size], zero);
}
}  // namespace fnv_007ab0a0
