#include "fnv_win32_ik_io.h"

// 01097D34 / 00A44380: the PC factory leaves eArm untouched.
const NiRTTI BSGrabIKNote::ms_RTTI("BSGrabIKNote", &BSAnimNote::ms_RTTI);
const NiRTTI* BSGrabIKNote::GetRTTI() const { return &ms_RTTI; }
BSGrabIKNote::BSGrabIKNote() : BSAnimNote(1), fGain(0), eState(0) {}
NiObject* __cdecl BSGrabIKNote_CreateObject() { return new BSGrabIKNote; }

NiObject* BSGrabIKNote::MakeClone(CloningProcess& cloning)
{
    auto* dest = new BSGrabIKNote;
    CopyMembers(dest, cloning);
    dest->eArm = eArm;
    dest->fGain = fGain;
    dest->eState = eState;
    return dest;
}

bool BSGrabIKNote::IsEqual(NiObject* other) const
{
    if (!BSAnimNote::IsEqual(other))
        return false;
    auto* note = static_cast<BSGrabIKNote*>(other);
    return eArm == note->eArm && fGain == note->fGain && eState == note->eState;
}

void BSGrabIKNote::LoadBinary(NiStream& stream)
{
    BSAnimNote::LoadBinary(stream);
    FnvNoteIO::Read(stream, eArm);
    FnvNoteIO::Read(stream, fGain);
    FnvNoteIO::Read(stream, eState);
}

void BSGrabIKNote::SaveBinary(NiStream& stream)
{
    BSAnimNote::SaveBinary(stream);
    FnvKeyIO::WriteWord(&stream, &eArm);
    FnvKeyIO::WriteWord(&stream, &fGain);
    FnvKeyIO::WriteWord(&stream, &eState);
}

bool BSGrabIKNote::ParseTextKey(const FnvAnimTextKey* key)
{
    BSAnimNote::ParseTextKey(key);
    const char* p = key->text;
    if (std::strncmp(p, "GrabIK", 6))
        return true;
    if (!p[6] || !p[7])
        return false;
    if (p[6] == ' ' && (p[7] == 'R' || p[7] == 'L'))
        eArm = p[7] == 'R';
    return ParseGain(p + 8, fGain, eState);
}

void BSGrabIKNote::GetViewerStrings(NiViewerStringsArray* strings)
{
    BSAnimNote::GetViewerStrings(strings);
    if (eArm == 0)
        FnvNoteIO::Label(strings, "Arm", "Left");
    if (eArm <= 1)
        FnvNoteIO::Label(strings, "Arm", "Right");
    FnvNoteIO::Label(strings, "Arm", "");
    ShowGain(strings, fGain, eState);
}
