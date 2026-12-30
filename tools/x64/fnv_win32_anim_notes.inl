// 01097DD4: equality and viewer are jumps to NiObject. The PC factory
// constructs the base and sets the vtable; it doesn't clear the two fields.
#include "NiRTTI.h"
#include <cstddef>
static_assert(sizeof(BSAnimNotes) == 0x10);
static_assert(offsetof(BSAnimNotes, NoteA) == 8);
static_assert(offsetof(BSAnimNotes, usNumNotes) == 0xc);
static_assert(sizeof(BSAnimNotes::usNumNotes) == 2);
extern MemoryManager g_memoryManager;

// 00FB4E80 installs 011F3F00 under 011F4418.
const NiRTTI BSAnimNotes::ms_RTTI("BSAnimNotes", &NiObject::ms_RTTI);
const NiRTTI* BSAnimNotes::GetRTTI() const { return &ms_RTTI; }

NiObject* __cdecl BSAnimNotes_CreateObject()
{
    return new BSAnimNotes;
}

// 00A44970 deletes each owned note, not just its reference.
BSAnimNotes::~BSAnimNotes()
{
    for (unsigned i = 0; i < usNumNotes; ++i)
        delete NoteA[i];
    g_memoryManager.Deallocate(NoteA);
}

// 00A44AF0 queues one link ID per entry; resolution is a separate pass.
void BSAnimNotes::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    auto* in = stream.m_pkIstr;
    unsigned width = sizeof(usNumNotes);
    in->m_uiAbsoluteCurrentPos += in->m_pfnRead(in, &usNumNotes, width, &width, 1);
    if (usNumNotes)
        NoteA = static_cast<NiObject**>(g_memoryManager.Allocate(sizeof(*NoteA) * usNumNotes));
    for (unsigned i = 0; i < usNumNotes; ++i)
        stream.ReadLinkID();
}

// 00A449C0
void BSAnimNotes::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
    for (unsigned i = 0; i < usNumNotes; ++i)
    {
        NoteA[i] = stream.GetLoadedObject();
        NoteA[i]->IncRefCount();
    }
}

// 00A44B80
void BSAnimNotes::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    auto* out = stream.m_pkOstr;
    unsigned width = sizeof(usNumNotes);
    out->m_uiAbsoluteCurrentPos += out->m_pfnWrite(out, &usNumNotes, width, &width, 1);
    for (unsigned i = 0; i < usNumNotes; ++i)
        stream.SaveLinkID(NoteA[i]);
}
