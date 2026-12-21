#pragma once

#include "SETTING_VALUE.h"

template <class T> class NiTPrimitiveArray;

// RTTI: .?AVSetting@@ (a class).
// pdb: class Setting, size 0xc, 2 members
class Setting
{
public:
    SETTING_VALUE uValue;
    const char* pKey;

    Setting();
    Setting(const char* key, float value);
    Setting(const char* key, int value);
    Setting(const char* key, char* value);

    virtual ~Setting();
    virtual bool IsPrefSetting();

    bool IsPrefSetting() const;
    const char* Name();
    const char* GetString();
    const char* String();
    float* Float();
    int* Int();
    // PC 00408D60. Nullable callers must not invoke a member on a null this.
    static bool* GetBoolValueAddress(Setting* setting)
    {
        if (setting)
            return &setting->uValue.b;
        // PC 01202800 is shared, writable and reset on each missing lookup.
        static bool missing;
        missing = false;
        return &missing;
    }
    bool* Bool();
    float* GetFloat();
    const unsigned char* Get();
    unsigned int* GetPtr();
    unsigned int GetUInt();
    unsigned int GetFormatSize();
    bool GetBoolValue();
    bool IsFlagSet_00403e60(unsigned int value);

    unsigned int Setting_DataType();
    Setting& SetStringAndPromoteKeyOwnership(const char* value);
    Setting& AssignStringValue(const char* value);
    void FUN_00404950();
    void* FUN_004049a0(unsigned int flags);
    void Setting_GetViewerStrings(NiTPrimitiveArray<char*>* apStringsA);
    float* Setting_Float_00403e20();
    int* Setting_Int();
    const char* FUN_00403df0();
    bool* FUN_00408d60();
    const char* FUN_004c69f0();
    void ProcessAndReturnValue_0045ce80(int value);
};
