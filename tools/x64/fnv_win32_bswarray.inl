// Included after the integer-array stream and allocation helpers.
namespace {
NiFixedString* weightKey; // 012043A0

void ViewExtraName(NiViewerStringsArray* strings, const NiFixedString& name)
{
    AppendNativeViewerTitle(strings, kExtra);
    AppendViewerString(*strings, NiGetViewerString_00a7d5e0("m_pcName", name.m_kHandle));
}
}

// 00A998E0 compares the presence of both buffers even at zero length.
// A weight array and an integer array use the same comparison.
bool NiIntegersExtraData::IsEqual(NiObject* other) const
{
    if (!other)
        return false;
    auto* type = other->GetRTTI();
    while (type && type != &kIntegers)
        type = type->m_pkBaseRTTI;
    if (!type)
        return false;
    const auto* rhs = static_cast<const NiIntegersExtraData*>(other);
    if (m_uiSize != rhs->m_uiSize || bool(m_piValue) != bool(rhs->m_piValue))
        return false;
    return !m_piValue || std::equal(m_piValue, m_piValue + m_uiSize, rhs->m_piValue);
}

void NiIntegersExtraData::GetViewerStrings(NiViewerStringsArray* strings)
{
    ViewExtraName(strings, m_kName);
    AppendNativeViewerTitle(strings, kIntegers);
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiSize", m_uiSize));
    for (unsigned i = 0; i < m_uiSize; ++i)
        AppendViewerString(*strings, NiGetViewerString_00a7d4d0("m_piValue[i]", m_piValue[i]));
}

// 00C616C0 / 00C61760. BSMain initializes the key after the string table.
void BSWArray::InitSDM() { weightKey = new NiFixedString("BSW"); }
void BSWArray::KillSDM()
{
    delete weightKey;
    weightKey = nullptr;
}

// Standalone NiStream loaders can run without BSMain's SDM.
BSWArray::BSWArray()
{
    if (weightKey)
        SetName(*weightKey);
    else
        SetName(NiFixedString("BSW"));
}

BSWArray::BSWArray(unsigned count, const int* values) : BSWArray()
{
    if (count && values) {
        m_piValue = AllocateExtra<int>(count);
        std::copy_n(values, count, m_piValue);
        m_uiSize = count;
    }
}

const NiRTTI* BSWArray::GetRTTI() const { return &kWeights; }
NiObject* BSWArray::MakeClone(CloningProcess&) { return this; } // 00C61420: borrowed

void BSWArray::LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    ReadExtraArray(stream, m_piValue, m_uiSize, 0x100000);
}

// 00C61490 inverts the result, not the registration's side effects.
bool BSWArray::RegisterStreamables(NiStream& stream)
{
    return !NiIntegersExtraData::RegisterStreamables(stream);
}

void BSWArray::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiIntegersExtraData::GetViewerStrings(strings);
    AppendNativeViewerTitle(strings, kWeights);
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiSize", m_uiSize));
}

BSWArray* BSWArray::Find(NiAVObject* host)
{
    auto* data = host ? host->GetExtraData(*weightKey) : nullptr;
    for (auto* type = data ? data->GetRTTI() : nullptr; type; type = type->m_pkBaseRTTI)
        if (type == &kWeights)
            return static_cast<BSWArray*>(data);
    return nullptr;
}
