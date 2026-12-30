#include "NiTextKeyExtraData.h"
#include "fnv_native_nistream.h"

// A46C20. The parent registers the clone before retaining the name. Only
// an exact text-key instance gets its array copied by this implementation.
void NiTextKeyExtraData::CopyMembers(NiTextKeyExtraData* copy, CloningProcess& process)
{
    NiExtraData::CopyMembers_00a7b330(copy, &process);
    copy->m_uiNumKeys = m_uiNumKeys;
    if (!m_uiNumKeys || GetRTTI() != &ms_RTTI) {
        copy->m_pKeys = nullptr;
        return;
    }
    copy->m_pKeys = new TimedTextEntry[m_uiNumKeys];
    for (unsigned i = 0; i < m_uiNumKeys; ++i) {
        copy->m_pKeys[i].m_fTime = m_pKeys[i].m_fTime;
        FnvNif::AssignFixedString(copy->m_pKeys[i].m_kText, m_pKeys[i].m_kText);
    }
}
