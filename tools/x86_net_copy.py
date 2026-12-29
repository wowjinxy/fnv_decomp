"""Win32 named-object clone, including the shared fixed-string write."""
from x86_doors import block, edit

NET = 'src/gamebryo2.2/corelibs/nimain/niobjectnet.cpp'


def net_copy(text, path):
    if path != NET:
        return text
    text = edit(text, 'extern NiFixedString EmptyFS;', '')
    text = edit(text, '*reinterpret_cast<char**>(&EmptyFS)',
                'NiGlobalStringTable::ms_pcEmptyString', 2)
    end = '}  // namespace fnv_00a5c290'
    return block(text, 'namespace fnv_00a5c290 {', end, '''
#include "../nianimation/nitransformcontroller_types_NiCloningProcess.h"
#include "fnv_native_allocator.h"

// @fnv 0x00a5c290
void NiObjectNET::CopyMemberData(NiObjectNET* dest, CloningProcess& process)
{
    NiObject::CopyMemberData(dest, process);
    if (process.m_eCloneCopyMode == COPY_EXACT)
        AssignFixedString(reinterpret_cast<char*>(dest), 0, &m_kName.m_kHandle);
    else if (process.m_eCloneCopyMode == COPY_UNIQUE && m_kName.m_kHandle)
    {
        const unsigned bytes = strlen(m_kName.m_kHandle) + 2;
        auto* name = static_cast<char*>(_NiMalloc_00aa1070(bytes));
        strcpy_s(name, bytes, m_kName.m_kHandle);
        name[bytes - 2] = process.m_bExactType;
        name[bytes - 1] = 0;
        {
            NiFixedString suffixed(static_cast<const char*>(name));
            AssignFixedString(reinterpret_cast<char*>(dest), 0, &suffixed.m_kHandle);
        }
        _NiFree_00aa10f0(name);
    }

    for (unsigned short i = 0; i < m_usExtraDataSize; ++i)
    {
        auto* extra = m_ppkExtra[i];
        if (extra && extra->IsCloneable())
            dest->AddExtraData(static_cast<NiExtraData*>(extra->MakeClone(process)));
    }
    if (m_spControllers)
    {
        auto* cloned = static_cast<NiTimeController*>(m_spControllers->MakeClone(process));
        if (dest->m_spControllers != cloned)
        {
            if (dest->m_spControllers)
                dest->m_spControllers->DecRefCount();
            dest->m_spControllers = cloned;
            if (cloned)
                cloned->IncRefCount();
        }
    }
}
''').replace(end, '')
