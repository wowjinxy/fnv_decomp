#pragma once
#include "fnv_win32_hk_type_info.h"

// PC DBA990: hkDataObject::Value::asInt forwards the handle to slot 12.
struct S_00dba990_Target {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual const char* v11(void* arg) = 0;
    virtual int v12(void* arg) = 0;
    virtual void v13() = 0;
    virtual const float* v14(void* arg, int count) = 0;
    virtual float v15(void* arg) = 0;
    virtual void v16(void* arg, __int64 value) = 0;
    virtual void v17(void* arg, const float* data, int count) = 0;
    virtual void v18() = 0;
    virtual void v19(void* arg, float value) = 0;
    virtual void v20(void* arg, const char* text) = 0;
};
struct S_00dba990 {
    S_00dba990_Target* m_pFlagTarget;
    void* m_arg;
    int asInt() const;
    float asReal() const;
    const float* asVector(int count) const;
    const char* asString() const;
    void setInt(int value);
    void setInt64(__int64 value);
    void setReal(float value);
    void setVector(const float* data, int count);
    void setString(const char* text);
};
static_assert(sizeof(S_00dba990) == 8 && offsetof(S_00dba990, m_arg) == 4);
