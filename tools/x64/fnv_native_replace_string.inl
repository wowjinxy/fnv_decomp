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
}  // namespace fnv_007ab0a0
