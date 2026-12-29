#pragma once

#include "fnv_native_allocator.h"
#include "NiTPointerAllocator.h"
#include <new>

// The pool's first word is the bucket link. PC 0066B0D0 releases
// a replaced reference while the old pointer is still observable.
namespace AudioMapStorage
{
template<class T> void Store(void*& slot, T* value) { slot = value; }
inline void Store(void*& slot, const NiPointer<NiAVObject>& value)
{
    auto* old = static_cast<NiAVObject*>(slot);
    if (old == value.m_pObject)
        return;
    if (old)
        old->NiRefObject::DecRef();
    slot = value.m_pObject;
    if (value.m_pObject)
        value.m_pObject->NiRefObject::AcquireReference();
}

template<class T> void Read(void* value, T*& result) { result = static_cast<T*>(value); }
inline void Read(void* value, NiPointer<NiAVObject>& result)
{
    result = static_cast<NiAVObject*>(value);
}
}

// PC 00AE7B40 / 00AE7BC0 / 00AE7C40
template<class T> BSAudioMap<T>::BSAudioMap()
{
    bucketCount = 37;
    // Same raw storage pair as 00AA1070 / 00AA10F0 and the audio stack.
    buckets = static_cast<Entry**>(FnvMemory::Allocate(bucketCount * sizeof(Entry*)));
    for (unsigned i = 0; i < bucketCount; ++i)
        buckets[i] = nullptr;
}

template<class T> BSAudioMap<T>::~BSAudioMap()
{
    RemoveAll();
    FnvMemory::Free(buckets);
}

template<class T> void BSAudioMap<T>::SetValue(Entry* item, unsigned key, T value)
{
    item->m_key = key;
    AudioMapStorage::Store(item->m_val, value);
}

template<class T> BSUIntPointerMap::Entry* BSAudioMap<T>::NewItem()
{
    return ::new (NiTPointerAllocator<unsigned>().Allocate()) Entry{};
}

// 00A0D7C0 / 00AE8EF0. Only the moving-reference map owns its value.
template<class T> void BSAudioMap<T>::DeleteItem(Entry* item)
{
    AudioMapStorage::Store(item->m_val, T{});
    item->~Entry();
    NiTPointerAllocator<unsigned>().Deallocate(item);
}

// 00AE91F0: detach each node before calling either policy, and leave
// the old count visible until the entire traversal has finished.
template<class T> void BSAudioMap<T>::RemoveAll()
{
    for (unsigned i = 0; i < bucketCount; ++i)
        while (auto* item = buckets[i]) {
            buckets[i] = item->m_pkNext;
            ClearValue(item);
            DeleteItem(item);
        }
    count = 0;
}

template<class T> void BSAudioMap<T>::SetAt(unsigned key, T value)
{
    Entry*& head = buckets[KeyToHashIndex(key)];
    for (auto* item = head; item; item = item->m_pkNext) {
        if (IsKeysEqual(key, item->m_key)) {
            AudioMapStorage::Store(item->m_val, value);
            return;
        }
    }
    auto* item = NewItem();
    SetValue(item, key, value);
    item->m_pkNext = head;
    head = item;
    ++count;
}

template<class T> bool BSAudioMap<T>::RemoveAt(unsigned key)
{
    auto** link = &buckets[KeyToHashIndex(key)];
    while (auto* item = *link) {
        if (IsKeysEqual(key, item->m_key)) {
            *link = item->m_pkNext;
            ClearValue(item);
            DeleteItem(item);
            --count;
            return true;
        }
        link = &item->m_pkNext;
    }
    return false;
}

template<class T> bool BSAudioMap<T>::GetAt(unsigned key, T& value) const
{
    void* result;
    if (!BSUIntPointerMap::GetAt(key, result))
        return false;
    AudioMapStorage::Read(result, value);
    return true;
}

template<class T> void BSAudioMap<T>::GetNext(Entry*& pos, unsigned& key, T& value) const
{
    void* result;
    BSUIntPointerMap::GetNext(pos, key, result);
    AudioMapStorage::Read(result, value);
}
