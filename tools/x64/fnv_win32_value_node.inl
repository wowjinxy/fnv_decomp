#include "fnv_win32_value_node.h"
#include "fnv_win32_value_type.h"
#include "fnv_native_stream_bytes.h"
#include "NiRTTI.h"
#include <cstring>
#include <cstdlib>

extern const NiRTTI cellBSNodeType;
const NiRTTI FnvValue::Type("BSValueNode", &cellBSNodeType);
const NiRTTI* BSValueNode::GetRTTI() const { return &FnvValue::Type; }

bool FnvValue::IsValue(const void* object)
{
    return object && static_cast<const NiObject*>(object)->IsKindOfType(&Type);
}

void* FnvValue::Cast(void* object)
{
    return static_cast<NiObject*>(object)->DynamicCast(&Type);
}

// 009EE040, after a type check on 01202DE8. Other uses of this
// four-byte read need not be value nodes.
int FnvValue::Read(const void* object)
{
    return static_cast<const BSValueNode*>(object)->value;
}

BSValueNode::BSValueNode() : value(0), fieldB4(0) {}
NiObject* BSValueNode_CreateObject() { return new BSValueNode; }

// C437C0 -> C43850: the clone does not inherit +B4.
NiObject* BSValueNode::MakeClone(CloningProcess& process)
{
    auto* dest = new BSValueNode;
    BSNiNode::CopyMemberData(dest, &process);
    dest->value = value;
    dest->flags = flags;
    return dest;
}

bool BSValueNode::IsEqual(NiObject* other) const
{
    if (!NiNode::IsEqual(other))
        return false;
    auto* rhs = static_cast<BSValueNode*>(other);
    return value == rhs->value && flags == rhs->flags;
}

// C438A0 / C43950: old records have no flag byte. Writers always emit it.
void BSValueNode::LoadBinary(NiStream& stream)
{
    NiNode::LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, value);
    if (stream.m_BSStreamHeader.uiVersion > 24)
        FnvStartup::ReadStreamValue(stream, flags);
}

void BSValueNode::SaveBinary(NiStream& stream)
{
    NiNode::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, value);
    FnvStartup::WriteStreamValue(stream, flags);
}

void BSValueNode::UpdateWorldData(NiUpdateData& update)
{
    NiAVObject::UpdateWorldData(update);
    if (flags & 1)
        m_kWorld.m_Rotate.MakeIdentity();
}

// C43BE0: '#' and '@' belong to the suffix, but conversion still
// starts at the first byte of that suffix and uses decimal strtol.
bool BSValueNode::ParseNameForValue()
{
    const char* name = m_kName.m_kHandle;
    const char* suffix = name + std::strlen(name);
    while (suffix > name) {
        const char ch = suffix[-1];
        if ((ch < '0' || ch > '9') && ch != '#' && ch != '@')
            break;
        --suffix;
    }
    value = std::strtol(suffix, nullptr, 10);
    return *suffix != 0;
}
