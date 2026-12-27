// Win32: TESFullName's vtable at 01011D54, not the folded texture/model interfaces.
static_assert(sizeof(TESFullName) == 0xC && offsetof(TESFullName, m_kName) == 4);
static_assert(sizeof(BSStringT<char>) == 8 && offsetof(BSStringT<char>, pString) == 0);

// 00591300 calls 004037D0 on the member at +4. Let C++ perform that
// destruction once, including on constructor unwind; Free is a different slot.
TESFullName::~TESFullName() = default;

// 00408DA0 and 00482720 return borrowed storage. Keep the historical
// char* ABI; the fallback at 01011584 is read-only, not an owned buffer.
char* TESFullName::GetFullName()
{
    return const_cast<char*>(m_kName.String() ? m_kName.String() : "");
}

char* TESFullName::GetFullName(TESForm* form)
{
    auto* name = dynamic_cast<TESFullName*>(form);
    return name ? name->GetFullName() : const_cast<char*>("");
}

const char* TESFullName_GetFullName(TESForm* form)
{
    return TESFullName::GetFullName(form);
}

// 0048CEE0: this asks the string for its length, including its 0xFFFF path.
unsigned int TESFullName::GetFullNameLength()
{
    return m_kName.Length();
}

// 0048CE80 and 00483710. The latter is not the destructor.
void TESFullName::Init()
{
    m_kName.Set(nullptr, 0);
}

void TESFullName::Free()
{
}

// 004870F0
void TESFullName::CopyFromBase(BaseFormComponent* component)
{
    if (auto* other = dynamic_cast<TESFullName*>(component))
        m_kName.Set(other->GetFullName(), 0);
}

// 00487140: true means different. Two empty names skip comparison.
bool TESFullName::CompareWithBase(BaseFormComponent* component)
{
    auto* other = dynamic_cast<TESFullName*>(component);
    if (!other)
        return true;
    if (!GetFullNameLength() && !other->GetFullNameLength())
        return false;
    if (GetFullNameLength() != other->GetFullNameLength())
        return true;
    return m_kName.StrCmp(other->GetFullName(), false) != 0;
}
