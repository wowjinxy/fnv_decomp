#pragma once

// The save stream stores an index or a tagged runtime ID, high byte first.
// This object is also embedded in unaligned reference-location records.
class BGSNumericIDIndex
{
public:
    BGSNumericIDIndex();
    void SetNumericID(unsigned int formID);
    unsigned int GetNumericID();
    bool IsZero();

private:
    unsigned char m_ucIDByte0, m_ucIDByte1, m_ucIDByte2;
};

static_assert(sizeof(void*) != 4 || sizeof(BGSNumericIDIndex) == 3, "Win32 packed form ID");
