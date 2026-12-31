"""Win32 NiControllerManager stream slots 19-23 of the PC table at 0109619C."""
from x86_doors import block


def manager_stream(text):
    text = block(text, 'namespace fnv_00a2f6e0 {', 'struct ItemBinding', LINK)
    return block(text, '// The shared stream keeps its backing-stream field',
                 'struct CloneProc;', STREAM)


LINK = '''
static_assert(offsetof(NiControllerSequence, m_kName) == 0x08);
static_assert(offsetof(NiControllerSequence, m_pkOwnerManager) == 0x40);
static_assert(offsetof(NiControllerSequence, m_kAccumulationRootName) == 0x5c);
static_assert(offsetof(NiControllerManager, m_bCumulative) == 0x68);

// @fnv 0x00a2f6e0
void NiControllerManager::LinkObject(NiStream& stream)
{
    NiTimeController::LinkObject(stream);
    const unsigned count = stream.GetLinkID();
    m_kSequenceArray.SetSize(count);
    for (unsigned i = 0; i < count; ++i) {
        auto* sequence = static_cast<NiControllerSequence*>(stream.GetLoadedObject());
        if (sequence->m_pkOwnerManager)
            continue;
        sequence->m_pkOwnerManager = this;
        if (!sequence->m_kAccumulationRootName.m_kHandle)
            sequence->m_kAccumulationRootName = m_pkTarget->m_kName;
        // FB5A10 initializes 011F49E0 to the empty fixed string. The
        // inlined attach operation therefore keeps the serialized name.
        m_kSequenceArray.AddFirstEmpty(SequenceSlot(sequence));
        m_kStringMap.SetAt(sequence->m_kName.m_kHandle, sequence);
    }
}

'''


STREAM = '''
static_assert(offsetof(NiStream, m_pkIstr) == 0x24c);
static_assert(offsetof(NiStream, m_pkOstr) == 0x250);
static_assert(offsetof(NiStream, m_uiNifFileVersion) == 0xd8);
static_assert(sizeof(NiDefaultAVObjectPalette) == 0x1c);

// @fnv 0x00a2eaa0
void NiControllerManager::LoadBinary(NiStream& stream)
{
    NiTimeController::LoadBinary(stream);
    unsigned char cumulative;
    unsigned width = sizeof(cumulative);
    stream.m_pkIstr->BinaryRead(&cumulative, sizeof(cumulative), &width, 1);
    m_bCumulative = cumulative != 0;
    stream.ReadLinkArray();
    if (stream.m_uiNifFileVersion >= 0x0a010068)
        fnv_00a2efa0::SetPalette(this, static_cast<NiAVObjectPalette*>(stream.DeserializeObject()));
}

// @fnv 0x00a2f610
bool NiControllerManager::RegisterStreamables(NiStream& stream)
{
    if (!NiTimeController::RegisterStreamables(stream))
        return false;
    for (unsigned i = 0; i < m_kSequenceArray.m_usSize; ++i)
        if (auto* sequence = m_kSequenceArray.m_pBase[i].m_pObject)
            sequence->RegisterStreamables(stream);
    if (auto* palette = m_spControllerManager.m_pObject) {
        palette->RegisterStreamables(stream);
    } else {
        // A2F664 creates but does not register the fallback on this pass.
        void* storage = NiMemObject::operator new(sizeof(NiDefaultAVObjectPalette));
        fnv_00a2efa0::SetPalette(this, storage ? ::new (storage)
            NiDefaultAVObjectPalette(static_cast<NiAVObject*>(m_pkTarget), 37) : nullptr);
    }
    return true;
}

// @fnv 0x00a2e9f0
void NiControllerManager::SaveBinary(NiStream& stream)
{
    NiTimeController::SaveBinary(stream);
    const bool cumulative = m_bCumulative;
    unsigned width = sizeof(cumulative);
    stream.m_pkOstr->BinaryWrite(&cumulative, sizeof(cumulative), &width, 1);
    // The PC writes the full array size, then skips holes in the links.
    const unsigned count = m_kSequenceArray.m_usSize;
    width = sizeof(count);
    stream.m_pkOstr->BinaryWrite(&count, sizeof(count), &width, 1);
    for (unsigned i = 0; i < count; ++i)
        if (auto* sequence = m_kSequenceArray.m_pBase[i].m_pObject)
            stream.SaveLinkID(sequence);
    stream.SaveLinkID(m_spControllerManager.m_pObject);
}

// @fnv 0x00a2e320
bool NiControllerManager::IsEqual(NiObject* object) const
{
    if (!NiTimeController::IsEqual(object))
        return false;
    const auto* other = static_cast<NiControllerManager*>(object);
    if (m_kSequenceArray.m_usSize != other->m_kSequenceArray.m_usSize)
        return false;
    for (void* pos = m_kStringMap.GetFirstPos(); pos;) {
        const char* name;
        NiControllerSequence *left, *right;
        m_kStringMap.GetNext(pos, name, left);
        if (!other->m_kStringMap.GetAt(name, right) || !left->IsEqual(right))
            return false;
    }
    for (unsigned i = 0; i < m_kSequenceArray.m_usSize; ++i) {
        auto* left = m_kSequenceArray.m_pBase[i].m_pObject;
        auto* right = other->m_kSequenceArray.m_pBase[i].m_pObject;
        if (left && right ? !left->IsEqual(right) : left != right)
            return false;
    }
    return true;
}

'''
