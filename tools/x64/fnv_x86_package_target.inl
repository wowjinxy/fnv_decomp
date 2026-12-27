// 00671D10 on a TESPackage: the pointer is borrowed. Other receivers
// at the same address include Script, which returns its bytecode instead.
static_assert(offsetof(TESPackage, pPackTarg) == 0x30);
static_assert(sizeof(TESPackage::TargetData) == sizeof(PackageTargetRecord));
static_assert(sizeof(PackageTargetRecord) == 0x10);
static_assert(offsetof(TESPackage::TargetData, targetType) == offsetof(PackageTargetRecord, eTargType));
static_assert(offsetof(TESPackage::TargetData, target) == offsetof(PackageTargetRecord, m_pWorldReferenceInfo));
static_assert(offsetof(TESPackage::TargetData, count) == offsetof(PackageTargetRecord, iValue));
static_assert(offsetof(TESPackage::TargetData, unk0C) == offsetof(PackageTargetRecord, fAcquireRadius));

PackageTargetRecord* TESPackage::GetTarget()
{
    return reinterpret_cast<PackageTargetRecord*>(pPackTarg);
}
