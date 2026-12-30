#include "BSRangeNode.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include <cstdlib>
#include <cstring>

// PC layout, not the larger console node.
static_assert(sizeof(BSRangeNode) == 0xb0);
static_assert(offsetof(BSRangeNode, m_uFlags) == 0x30);
static_assert(offsetof(BSRangeNode, unkAC) == 0xac);
static_assert(offsetof(BSRangeNode, unkAD) == 0xad);
static_assert(offsetof(BSRangeNode, unkAE) == 0xae);
static_assert(offsetof(BSRangeNode, unkAF) == 0xaf);

// C455A0: evaluate the supplied level, not a setter for the serialized
// current byte. Only transitions notify the callback installed by TES.
bool BSRangeNode::SetCurrent(unsigned char level)
{
    const bool before = (m_uFlags & 1) == 0;
    const bool visible = level >= unkAE && level <= unkAF;
    if (before != visible) {
        m_uFlags = (m_uFlags & ~1u) | (visible ? 0u : 1u);
        if (DAT_01202e08)
            DAT_01202e08(this, visible);
    }
    return visible;
}

// C45220: A643B0 transfers one unmodified byte on each call.
void BSRangeNode::LoadBinary(NiStream& stream)
{
    NiNode::LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, unkAE);
    FnvStartup::ReadStreamValue(stream, unkAF);
    unsigned char level;
    FnvStartup::ReadStreamValue(stream, level);
    SetCurrent(level);
}

void BSRangeNode::LinkObject(NiStream& stream)
{
    NiNode::LinkObject(stream);
}

bool BSRangeNode::RegisterStreamables(NiStream& stream)
{
    return NiNode::RegisterStreamables(stream);
}

// C452F0: Min, Max, Current. Enabled is not streamed here.
void BSRangeNode::SaveBinary(NiStream& stream)
{
    NiNode::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, unkAE);
    FnvStartup::WriteStreamValue(stream, unkAF);
    FnvStartup::WriteStreamValue(stream, unkAD);
}

// C45380
bool BSRangeNode::IsEqual(NiObject* object) const
{
    if (!NiNode::IsEqual(object))
        return false;
    const auto* other = static_cast<const BSRangeNode*>(object);
    return unkAE == other->unkAE && unkAF == other->unkAF && unkAD == other->unkAD;
}

// C454C0
void BSRangeNode::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiNode::GetViewerStrings(strings);
    AppendViewerString(*strings, NiGetViewerString_00a7d410("Min", unkAE));
    AppendViewerString(*strings, NiGetViewerString_00a7d410("Max", unkAF));
    AppendViewerString(*strings, NiGetViewerString_00a7d410("Current", unkAD));
    AppendViewerString(*strings, NiGetViewerString("Enabled", unkAC != 0));
}

// C45670: parse only the numeric/dash suffix. Sort as signed integers
// before narrowing to bytes, including when the two endpoints are reversed.
void BSRangeNode::ParseNameForRanges()
{
    const char* name = m_kName.m_kHandle;
    const char* suffix = name + std::strlen(name);
    while (suffix > name && ((suffix[-1] >= '0' && suffix[-1] <= '9') || suffix[-1] == '-'))
        --suffix;
    int low = 0, high = 255;
    if (const char* dash = std::strchr(suffix, '-')) {
        if (dash != suffix)
            low = std::atoi(suffix);
        if (dash[1])
            high = std::atoi(dash + 1);
    } else if (*suffix) {
        low = high = std::atoi(suffix);
    }
    unkAE = static_cast<unsigned char>(low < high ? low : high);
    unkAF = static_cast<unsigned char>(low > high ? low : high);
}
