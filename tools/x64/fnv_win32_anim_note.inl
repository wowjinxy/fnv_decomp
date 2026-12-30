#include "fnv_win32_ik_io.h"
#include "fnv_win32_ni_string.h"

// 01097BF4: the base keeps NiObject's return-this MakeClone and LinkObject.
const NiRTTI BSAnimNote::ms_RTTI("BSAnimNote", &NiObject::ms_RTTI);
const NiRTTI* BSAnimNote::GetRTTI() const { return &ms_RTTI; }
BSAnimNote::~BSAnimNote() = default;

// 00A44850: register the clone before copying the note fields.
void BSAnimNote::CopyMembers(BSAnimNote* dest, CloningProcess& cloning)
{
    NiObject::CopyMemberData(dest, cloning);
    dest->eType = eType;
    dest->fTime = fTime;
}

bool BSAnimNote::IsEqual(NiObject* other) const
{
    if (!NiObject::IsEqual(other))
        return false;
    auto* note = static_cast<BSAnimNote*>(other);
    return eType == note->eType && fTime == note->fTime;
}

// 00A44A30 / 00A84C70 / 00A44A90
void BSAnimNote::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    FnvNoteIO::Read(stream, eType);
    FnvNoteIO::Read(stream, fTime);
}

bool BSAnimNote::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}

void BSAnimNote::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    FnvKeyIO::WriteWord(&stream, &eType);
    FnvKeyIO::WriteWord(&stream, &fTime);
}

// 00A44930 always records the time, even for an unrelated text key.
bool BSAnimNote::ParseTextKey(const FnvAnimTextKey* key)
{
    fTime = key->time;
    return true;
}

// Common tail of 00A44050 / 00A44430. The state starts after exactly
// four gain characters. Bound the temporary instead of reading stack bytes.
bool BSAnimNote::ParseGain(const char* p, float& gain, int& state)
{
    if (*p != ' ')
        return false;
    ++p;
    char field[5]{};
    unsigned n = 0;
    for (; n < 4 && p[n]; ++n)
        field[n] = p[n];
    if (!NiString(field).ToFloat(gain))
        return false;
    if (n == 4 && p[4] == ' ')
    {
        if (!std::strncmp(p + 5, "Start", 5))
            state = 1;
        if (!std::strncmp(p + 5, "Stop", 4))
            state = 2;
    }
    return true;
}

void BSAnimNote::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiGetViewerString_00a7d550("Time", fTime));
    if (eType == 1)
        FnvNoteIO::Label(strings, "Type", "GrabIK");
    FnvNoteIO::Label(strings, "Type", "AnimNote");
}

void BSAnimNote::ShowGain(NiViewerStringsArray* strings, float gain, int state)
{
    AppendViewerString(*strings, NiGetViewerString_00a7d550("Gain", gain));
    // Both PC switches fall through. Start emits all three labels.
    if (state == 1)
        FnvNoteIO::Label(strings, "State", "Start");
    if (state == 1 || state == 2)
        FnvNoteIO::Label(strings, "State", "Stop");
    FnvNoteIO::Label(strings, "State", "None");
}
