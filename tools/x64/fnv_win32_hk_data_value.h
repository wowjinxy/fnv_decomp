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
    virtual void v11() = 0;
    virtual int v12(void* arg) = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual float v15(void* arg) = 0;
    virtual void v16(void* arg, __int64 value) = 0;
};
struct S_00dba990 {
    S_00dba990_Target* m_pFlagTarget;
    void* m_arg;
    int asInt() const;
    float asReal() const;
    void setInt(int value);
};
static_assert(sizeof(S_00dba990) == 8 && offsetof(S_00dba990, m_arg) == 4);
