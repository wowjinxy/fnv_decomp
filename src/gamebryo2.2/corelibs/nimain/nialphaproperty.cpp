// Alpha construction, lifetime, clone, equality and streaming live alongside
// NiProperty in fnv_native_objectnet_stream.inl. The viewer chain is in
// niviewerstrings.cpp. Keep the independent SDM and stream thunk here.
#include "../../../../include/MemoryManagerGlobals.h"

void* _NiMalloc(unsigned int);
void* _fnv_zlib_memset(void*, int, unsigned int);
struct SdmBase
{
    unsigned int m_uiValueCount;
    void* m_data;
    int m_uiX;
    __forceinline SdmBase(unsigned int n) : m_uiValueCount(n), m_uiX(0)
    {
        m_data = _NiMalloc(0x94);
        _fnv_zlib_memset(m_data, 0, m_uiValueCount * 4);
    }
    virtual ~SdmBase()
    {}
    static void* operator new(size_t, void* p)
    {
        return p;
    }
};
struct SdmDerived : SdmBase
{
    __forceinline SdmDerived() : SdmBase(0x25)
    {}
    virtual ~SdmDerived()
    {}
};
extern SdmBase* DAT_011f5e34;
extern bool DAT_011f5d30;
// Construct SdmDerived in place (0x10 bytes on Win32), publish it and clear DAT_011f5d30.
// @fnv 0x00a8fa50
void CreateSdmDerived()
{
    void* pStorage = g_memoryManager.Allocate(sizeof(SdmDerived));
    if (pStorage)
    {
        SdmDerived* p = new (pStorage) SdmDerived();
        DAT_011f5e34 = p;
        DAT_011f5d30 = false;
        return;
    }
    DAT_011f5e34 = 0;
    DAT_011f5d30 = false;
}

void __cdecl NiSequenceStreamHelper_RegisterStreamables();

// @fnv 0x00a99e40
// src: XBOX_PDB 0x00a99e40
// pdb: NiAlphaProperty::RegisterStreamables | NiAlphaProperty.obj | debug, upstream name already matches, high
// pdb params: kStream
void __cdecl NiAlphaProperty_RegisterStreamables()
{
    NiSequenceStreamHelper_RegisterStreamables();
}

extern void NiSequenceStreamHelper_LinkObject();

// @fnv 0x00a950c0
// src: XBOX_PDB 0x00a950c0
// pdb: NiAlphaProperty::LinkObject | NiAlphaProperty.obj | debug, upstream name already matches, high
// pdb params: kStream
void NiAlphaProperty_LinkObject()
{
    NiSequenceStreamHelper_LinkObject();
}
