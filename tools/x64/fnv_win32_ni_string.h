#pragma once

// The transient NiString owns a counted buffer, unlike NiFixedString's
// interned handle. Only the operations used by the animation keys are here.
class NiString
{
public:
    explicit NiString(const char* text);
    NiString(const NiString&) = delete;
    NiString& operator=(const NiString&) = delete;
    ~NiString();
    bool ToFloat(float& value) const;

private:
    char* m_kHandle;
};
static_assert(sizeof(NiString) == 4);
