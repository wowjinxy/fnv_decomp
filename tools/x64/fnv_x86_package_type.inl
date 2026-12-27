// 0041CA90: MOVSX, not MOVZX. Include in the namespace that owns
// TESPackage; the MiddleHighProcess unit has its own scoped declaration.
static_assert(sizeof(TESPackage) == 0x80 && offsetof(TESPackage, type) == 0x20);
static_assert(offsetof(TESPackage, PackData) == 0x1c);
int TESPackage::GetPackType()
{
    return static_cast<signed char>(type);
}
