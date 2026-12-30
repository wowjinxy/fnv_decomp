#include "fnv_win32_ik_io.h"

// 01097C8C / 00A43FB0
const NiRTTI BSLookIKNote::ms_RTTI("BSLookIKNote", &BSAnimNote::ms_RTTI);
const NiRTTI* BSLookIKNote::GetRTTI() const { return &ms_RTTI; }
BSLookIKNote::BSLookIKNote() : BSAnimNote(2), fGain(0), eState(0) {}
NiObject* __cdecl CreateLookIKNote() { return new BSLookIKNote; }

NiObject* BSLookIKNote::MakeClone(CloningProcess& cloning)
{
    auto* dest = new BSLookIKNote;
    CopyMembers(dest, cloning);
    dest->fGain = fGain;
    dest->eState = eState;
    return dest;
}

bool BSLookIKNote::IsEqual(NiObject* other) const
{
    if (!BSAnimNote::IsEqual(other))
        return false;
    auto* note = static_cast<BSLookIKNote*>(other);
    return fGain == note->fGain && eState == note->eState;
}

void BSLookIKNote::LoadBinary(NiStream& stream)
{
    BSAnimNote::LoadBinary(stream);
    FnvNoteIO::Read(stream, fGain);
    FnvNoteIO::Read(stream, eState);
}

void BSLookIKNote::SaveBinary(NiStream& stream)
{
    BSAnimNote::SaveBinary(stream);
    FnvKeyIO::WriteWord(&stream, &fGain);
    FnvKeyIO::WriteWord(&stream, &eState);
}

bool BSLookIKNote::ParseTextKey(const FnvAnimTextKey* key)
{
    BSAnimNote::ParseTextKey(key);
    const char* p = key->text;
    return std::strncmp(p, "LookIK", 6) != 0 || ParseGain(p + 6, fGain, eState);
}

void BSLookIKNote::GetViewerStrings(NiViewerStringsArray* strings)
{
    BSAnimNote::GetViewerStrings(strings);
    ShowGain(strings, fGain, eState);
}
