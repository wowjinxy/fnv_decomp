// Win32 01098F4C. The controller owns sequence references, not the name keys.
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiSequence.h"
#include "NiTimeController.h"
#include "NiTransformController.h"
#include "NiTextKeyExtraData.h"
#include "NiRTTI.h"
#include "MemoryManager.h"
#include "fnv_native_allocator.h"
#include "fnv_native_stream_bytes.h"

using FnvPooledValue = NiPointer<NiSequence>;
#include "fnv_win32_pooled_string_map.inl"

extern MemoryManager g_memoryManager;
extern NiRTTI DAT_011f49e4;
class NiKeyframeManager : public NiTimeController {
public:
    static const NiRTTI ms_RTTI;
    NiKeyframeManager() : m_kMap(37, false) {}
    ~NiKeyframeManager() override = default;
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    void Update(NiUpdateData&) override {}
    bool TargetIsRequiredType() const override { return HasAVObjectTarget(); }
    bool Add(const char* file, const char* name, unsigned index);
    FnvPooledMap m_kMap;
};
static_assert(offsetof(NiKeyframeManager, m_kMap) == 0x34 && sizeof(NiKeyframeManager) == 0x48);
const NiRTTI NiKeyframeManager::ms_RTTI("NiKeyframeManager", &DAT_011f49e4);

namespace {
// 00A4D780: primitive arrays with growth increment one.
template<class T> using KFArray = NiTArray<T, NiTMallocInterface<T>>;
struct LegacySequenceData {
    KFArray<unsigned> values;
    KFArray<char*> names;
    KFArray<unsigned> counts;
    KFArray<char*> keys;
};
static_assert(sizeof(LegacySequenceData) == 0x40);
LegacySequenceData* pending; // 011F3FB0: shared by LoadBinary and LinkObject
}

// 00A4DAC0. The PC assigns the supplied name again before borrowing the key.
bool NiKeyframeManager::Add(const char* file, const char* name, unsigned index)
{
    NiPointer<NiSequence> sequence;
    NiSequence::CreateFromKFFile(file, index, sequence, name);
    if (!sequence.m_pObject)
        return false;
    if (name)
        sequence.m_pObject->SetName(name);
    m_kMap.SetAt(sequence.m_pObject->m_pcName, sequence);
    return true;
}

// 00A4DB80
void NiKeyframeManager::LoadBinary(NiStream& stream)
{
    NiTimeController::LoadBinary(stream);
    using FnvStartup::ReadStreamValue;
    const bool legacy = stream.m_uiNifFileVersion < 0x04010003;
    unsigned count, deferred = 0;
    ReadStreamValue(stream, count);
    for (unsigned i = 0; i < count; ++i) {
        unsigned char external;
        ReadStreamValue(stream, external);
        if (!legacy && !external) {
            stream.ReadLinkID();
            ++deferred;
            continue;
        }

        char* name = nullptr;
        stream.ReadCString(name);
        if (external) {
            char* file = nullptr;
            unsigned index;
            stream.ReadCString(file);
            ReadStreamValue(stream, index);
            Add(file, name, index);
            _NiFree_00aa10f0(legacy ? file : name);
            _NiFree_00aa10f0(legacy ? name : file);
        } else {
            // Legacy PC allocates the shared temporary inside this branch.
            pending = ::new (g_memoryManager.Allocate(sizeof(LegacySequenceData))) LegacySequenceData;
            pending->names.Add(name);
            unsigned value, pairs;
            ReadStreamValue(stream, value);
            pending->values.Add(value);
            stream.ReadLinkID();
            ReadStreamValue(stream, pairs);
            pending->counts.Add(pairs);
            for (unsigned j = 0; j < pairs; ++j) {
                char* key = nullptr;
                stream.ReadCString(key);
                pending->keys.Add(key);
                stream.ReadLinkID();
            }
        }
    }
    if (!legacy)
        stream.SetLinkIDCount(deferred);
}

// 00A4D810
void NiKeyframeManager::LinkObject(NiStream& stream)
{
    NiTimeController::LinkObject(stream);
    if (stream.m_uiNifFileVersion >= 0x04010003) {
        const unsigned n = stream.GetLinkID();
        for (unsigned i = 0; i < n; ++i) {
            auto* sequence = static_cast<NiSequence*>(stream.GetLoadedObject());
            m_kMap.SetAt(sequence->m_pcName, sequence);
        }
        return;
    }

    unsigned pair = 0;
    for (unsigned i = 0; i < pending->counts.m_usSize; ++i) {
        auto* sequence = new NiSequence(pending->names.m_pBase[i], 12, 12);
        _NiFree_00aa10f0(pending->names.m_pBase[i]);
        sequence->m_uiSequenceValue = pending->values.m_pBase[i];
        sequence->m_spTextKeyData = static_cast<NiTextKeyExtraData*>(stream.GetLoadedObject());
        for (unsigned j = 0; j < pending->counts.m_pBase[i]; ++j) {
            auto* key = pending->keys.m_pBase[pair++];
            sequence->AddNameControllerPair(key, static_cast<NiTransformController*>(stream.GetLoadedObject()));
            _NiFree_00aa10f0(key);
        }
        m_kMap.SetAt(sequence->m_pcName, sequence);
    }
    pending->~LegacySequenceData();
    g_memoryManager.Deallocate(pending);
    pending = nullptr;
}
