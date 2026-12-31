// C1F500 destroys records before geometry, then the emitter base.
NiPSysMeshEmitter::NiPSysMeshEmitter()
    : geometry(1, 2), records(0, 1), velocityMode(0), emissionMode(0)
{
    direction.x = 1.0f;
    direction.y = direction.z = 0.0f;
}
NiPSysMeshEmitter::~NiPSysMeshEmitter() = default;

// @fnv 0x00c1f790
void NiPSysMeshEmitter::AddGeometryEmitter(NiGeometry* item)
{
    if (!item)
        return;
    geometry.AddFirstEmpty(NiPointer<NiGeometry>(item));
    auto* skin = item->m_spSkinInstance.m_pObject;
    auto* partition = skin ? skin->m_pkSkinMeshPartition.m_pObject : nullptr;
    auto* entry = new NiSkinnedEmitterData;
    if (partition)
        entry->partition = partition;
    AddFirstSlot(records, NiPointer<NiSkinnedEmitterData>(entry));
    if (auto* data = item->m_spModelData.m_pObject)
        data->m_ucKeepFlags |= 0x33;
}

// @fnv 0x00c1f970
NiObject* __cdecl CreateNiPSysMeshEmitterObject()
{
    return new NiPSysMeshEmitter;
}

// @fnv 0x00c1f880
NiObject* NiPSysMeshEmitter::MakeClone(CloningProcess& process)
{
    auto* copy = new NiPSysMeshEmitter;
    CopyEmitterMembers(this, copy, process);
    copy->geometry.SetSize(geometry.m_usSize);
    copy->velocityMode = velocityMode;
    copy->emissionMode = emissionMode;
    copy->direction = direction;
    return copy;
}

// @fnv 0x00c1f8f0
void NiPSysMeshEmitter::ProcessClone(CloningProcess& process)
{
    NiPSysModifier::ProcessClone(process);
    NiObject* mapped = nullptr;
    process.m_pCloneMap->GetAt(this, mapped);
    auto* copy = static_cast<NiPSysMeshEmitter*>(mapped);
    for (unsigned i = 0; i < geometry.m_usESize; ++i) {
        auto* child = geometry.m_pBase[i].m_pObject;
        if (child) {
            auto* target = process.m_pCloneMap->GetAt(child, mapped) ?
                static_cast<NiGeometry*>(mapped) : child;
            copy->AddGeometryEmitter(target);
        }
    }
}

// @fnv 0x00c1e850
void NiPSysMeshEmitter::LoadBinary(NiStream& stream)
{
    NiPSysEmitter::LoadBinary(stream);
    stream.ReadLinkArray();
    FnvStartup::ReadStreamValue(stream, velocityMode);
    FnvStartup::ReadStreamValue(stream, emissionMode);
    direction.LoadBinary(stream);
}

// @fnv 0x00c1f990
void NiPSysMeshEmitter::LinkObject(NiStream& stream)
{
    NiPSysModifier::LinkObject(stream);
    const unsigned count = stream.GetLinkID();
    if (count) {
        geometry.SetSize(count);
        for (unsigned i = 0; i < count; ++i)
            AddGeometryEmitter(static_cast<NiGeometry*>(stream.GetLoadedObject()));
    }
}

// @fnv 0x00c1e8e0
void NiPSysMeshEmitter::SaveBinary(NiStream& stream)
{
    NiPSysEmitter::SaveBinary(stream);
    const unsigned count = geometry.m_usSize;
    FnvStartup::WriteStreamValue(stream, count);
    for (unsigned i = 0; i < count; ++i)
        stream.SaveLinkID(geometry.m_pBase[i].m_pObject);
    FnvStartup::WriteStreamValue(stream, velocityMode);
    FnvStartup::WriteStreamValue(stream, emissionMode);
    direction.SaveBinary(&stream);
}

// @fnv 0x00c1d6b0
bool NiPSysMeshEmitter::IsEqual(NiObject* object) const
{
    if (!NiPSysEmitter::IsEqual(object))
        return false;
    auto* other = static_cast<NiPSysMeshEmitter*>(object);
    if (geometry.m_usSize != other->geometry.m_usSize)
        return false;
    for (unsigned i = 0; i < geometry.m_usSize; ++i) {
        auto* a = geometry.m_pBase[i].m_pObject;
        auto* b = other->geometry.m_pBase[i].m_pObject;
        if ((a == nullptr) != (b == nullptr) || (a && !a->IsEqual(b)))
            return false;
    }
    return velocityMode == other->velocityMode && emissionMode == other->emissionMode &&
        !(direction != other->direction);
}

// @fnv 0x00c1f050
void NiPSysMeshEmitter::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiPSysEmitter::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    for (unsigned i = 0; i < geometry.m_usESize; ++i)
        if (auto* item = geometry.m_pBase[i].m_pObject)
            AppendViewerString(*strings, NiGetViewerString_00a7d5e0("Emitter Object", item->m_kName.m_kHandle));
    static const char* const modes[] = {
        "NI_EMIT_FROM_VERTICES", "NI_EMIT_FROM_FACE_CENTER", "NI_EMIT_FROM_EDGE_CENTER",
        "NI_EMIT_FROM_FACE_SURFACE", "NI_EMIT_FROM_EDGE_SURFACE"
    };
    static const char* const velocities[] = {
        "NI_VELOCITY_USE_NORMALS", "NI_VELOCITY_USE_RANDOM", "NI_VELOCITY_USE_DIRECTION"
    };
    AppendViewerString(*strings, NiGetViewerString_00a7d5e0("m_eEmissionType",
        emissionMode < 5 ? modes[emissionMode] : "UNKNOWN!!!"));
    AppendViewerString(*strings, NiGetViewerString_00a7d5e0("m_eInitVelocityType",
        velocityMode < 3 ? velocities[velocityMode] : "UNKNOWN!!!"));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_kEmissionAxis.x", direction.x));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_kEmissionAxis.y", direction.y));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_kEmissionAxis.z", direction.z));
}

// @fnv 0x00c1f5f0
void NiPSysMeshEmitter::GetPositionAndDirection(NiPoint3& position, NiPoint3& velocity)
{
    const unsigned count = geometry.m_usESize;
    if (!count)
        return;
    const float random = static_cast<float>(std::rand() / 32767.0);
    unsigned index = static_cast<unsigned>(random * count);
    if (index == count)
        --index;
    if (index >= geometry.m_usESize)
        return;
    auto* item = geometry.m_pBase[index].m_pObject;
    if (!item)
        return;
    auto* skin = item->m_spSkinInstance.m_pObject;
    auto* entry = index < records.m_usESize ? records.m_pBase[index].m_pObject : nullptr;
    if (skin && entry && !entry->partition.m_pObject)
        entry->EnsureSkinPartition(item);
    switch (emissionMode) {
    case 1: case 3:
        if (skin) EmitFromSkinnedFace(entry, item, position, velocity);
        else EmitFromFace(item, position, velocity);
        break;
    case 2: case 4:
        if (skin) EmitFromSkinnedEdge(entry, item, position, velocity);
        else EmitFromEdge(item, position, velocity);
        break;
    default:
        if (skin) EmitFromSkinnedVertex(entry, item, position, velocity);
        else EmitFromVertex(item, position, velocity);
        break;
    }
}
