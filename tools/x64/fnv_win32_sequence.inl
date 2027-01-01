#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiSequence.h"
#include "NiRTTI.h"
#include "NiTextKeyExtraData.h"
#include "NiTransformController.h"
#include "fnv_native_allocator.h"
#include "fnv_native_stream_bytes.h"
#include "fnv_win32_screen_arrays.h"
#include <cstring>

const NiRTTI NiSequence::ms_RTTI("NiSequence", &NiObject::ms_RTTI);

using TransformSlot = NiPointer<NiTransformController>;
using TransformSlots = NiTArray<TransformSlot, NiTNewInterface<TransformSlot>>;
using NameSlots = NiTArray<char*, NiTMallocInterface<char*>>;

template<> TransformSlots::NiTArray(unsigned capacity, unsigned grow)
{
    m_usMaxSize = static_cast<unsigned short>(capacity);
    m_usSize = m_usESize = 0;
    m_usGrowBy = static_cast<unsigned short>(grow);
    m_pBase = m_usMaxSize ? FnvScreenCamera::Allocate<TransformSlot>(m_usMaxSize) : nullptr;
}
template<> TransformSlots::~NiTArray() { FnvScreenCamera::Release(m_pBase); }
template<> NiTObjectArray<TransformSlot>::NiTObjectArray(unsigned capacity, unsigned grow)
    : TransformSlots(capacity, grow) {}

template<> NameSlots::NiTArray(unsigned capacity, unsigned grow)
{
    m_usMaxSize = static_cast<unsigned short>(capacity);
    m_usSize = m_usESize = 0;
    m_usGrowBy = static_cast<unsigned short>(grow);
    m_pBase = m_usMaxSize ? static_cast<char**>(_NiMalloc_00aa1070(m_usMaxSize * sizeof(char*))) : nullptr;
}
template<> NameSlots::~NiTArray() { _NiFree_00aa10f0(m_pBase); }
template<> NiTPrimitiveArray<char*>::NiTPrimitiveArray(unsigned capacity, unsigned grow)
    : NameSlots(capacity, grow) {}

namespace {
char* CopySequenceName(const char* name)
{
    const unsigned length = std::strlen(name) + 1;
    auto* result = static_cast<char*>(_NiMalloc_00aa1070(length));
    strcpy_s(result, length, name);
    return result;
}

// 0096AD30 resizes the pointer array only. The sequence owns the strings.
void ResizeNames(NameSlots& a, unsigned capacity)
{
    if (capacity == a.m_usMaxSize)
        return;
    if (capacity < a.m_usSize) {
        for (unsigned i = capacity; i < a.m_usSize; ++i)
            if (a.m_pBase[i])
                --a.m_usESize;
        a.m_usSize = static_cast<unsigned short>(capacity);
    }
    auto* old = a.m_pBase;
    a.m_usMaxSize = static_cast<unsigned short>(capacity);
    a.m_pBase = capacity ? static_cast<char**>(_NiMalloc_00aa1070(a.m_usMaxSize * sizeof(char*))) : nullptr;
    for (unsigned i = 0; i < a.m_usMaxSize; ++i)
        a.m_pBase[i] = i < a.m_usSize ? old[i] : nullptr;
    _NiFree_00aa10f0(old);
}

void AssignName(NameSlots& a, unsigned index, char* name)
{
    if (index >= a.m_usSize) {
        a.m_usSize = static_cast<unsigned short>(index + 1);
        if (name)
            ++a.m_usESize;
    } else if (!!name != !!a.m_pBase[index]) {
        if (name)
            ++a.m_usESize;
        else
            --a.m_usESize;
    }
    a.m_pBase[index] = name;
}
}

// 00A47BD0 / 00A47F20
NiSequence::NiSequence(const char* name, unsigned capacity, unsigned grow)
    : m_pcName(nullptr), m_kStringArray(0, 1), m_kControllers(0, 1), m_uiSequenceValue(0)
{
    if (name)
        m_pcName = CopySequenceName(name);
    ResizeNames(m_kStringArray, capacity);
    m_kStringArray.m_usGrowBy = static_cast<unsigned short>(grow);
    FnvScreenCamera::Resize(m_kControllers, capacity);
    m_kControllers.m_usGrowBy = static_cast<unsigned short>(grow);
}

NiObject* __cdecl NiSequence_CreateObject()
{
    void* storage = NiMemObject::operator new(sizeof(NiSequence));
    return storage ? ::new (storage) NiSequence(nullptr, 12, 12) : nullptr;
}

// 00A478F0: RemoveAt leaves a hole. Drop the returned reference before
// freeing its matching name, then let the members unwind in reverse order.
NiSequence::~NiSequence()
{
    _NiFree_00aa10f0(m_pcName);
    auto& names = m_kStringArray;
    auto& slots = m_kControllers;
    for (unsigned i = 0; i < slots.m_usSize; ++i) {
        {
            TransformSlot removed(slots.m_pBase[i]);
            slots.m_pBase[i] = nullptr;
            if (removed.m_pObject)
                --slots.m_usESize;
            if (i + 1 == slots.m_usSize)
                --slots.m_usSize;
        }
        char* name = nullptr;
        if (i < names.m_usSize) {
            name = names.m_pBase[i];
            AssignName(names, i, nullptr);
            if (i + 1 == names.m_usSize)
                --names.m_usSize;
        }
        _NiFree_00aa10f0(name);
    }
}

template<> void NameSlots::SetSize(unsigned capacity) { ResizeNames(*this, capacity); }

// 00A473D0. The storage belongs to the sequence, not the input stream.
void NiSequence::SetName(const char* name)
{
    _NiFree_00aa10f0(m_pcName);
    m_pcName = nullptr;
    if (name)
        m_pcName = CopySequenceName(name);
}

// 00A47A20. Retain the incoming controller across array reallocation.
unsigned NiSequence::AddNameControllerPair(const char* name, NiTransformController* controller)
{
    const unsigned index = m_kStringArray.m_usSize;
    char* copy = CopySequenceName(name);
    if (index >= m_kStringArray.m_usMaxSize)
        ResizeNames(m_kStringArray, index + m_kStringArray.m_usGrowBy);
    AssignName(m_kStringArray, index, copy);
    TransformSlot value(controller);
    if (index >= m_kControllers.m_usMaxSize)
        FnvScreenCamera::Resize(m_kControllers, index + m_kControllers.m_usGrowBy);
    FnvScreenCamera::Assign(m_kControllers, index, value);
    return index;
}

// 00A47660: each name, including an empty one, has its own link ID.
void NiSequence::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    m_pcName = nullptr;
    stream.ReadCString(m_pcName);
    FnvStartup::ReadStreamValue(stream, m_uiSequenceValue);
    stream.ReadLinkID();
    unsigned count;
    FnvStartup::ReadStreamValue(stream, count);
    ResizeNames(m_kStringArray, count);
    for (unsigned i = 0; i < count; ++i) {
        char* name = nullptr;
        stream.ReadCString(name);
        AssignName(m_kStringArray, i, name);
        stream.ReadLinkID();
    }
}

// 00A47AE0: resolve the text keys first, then the transform in each slot.
void NiSequence::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
    m_spTextKeyData = static_cast<NiTextKeyExtraData*>(stream.GetLoadedObject());
    const unsigned count = m_kStringArray.m_usSize;
    FnvScreenCamera::Resize(m_kControllers, count);
    for (unsigned i = 0; i < count; ++i) {
        TransformSlot value(static_cast<NiTransformController*>(stream.GetLoadedObject()));
        FnvScreenCamera::Assign(m_kControllers, i, value);
    }
}
