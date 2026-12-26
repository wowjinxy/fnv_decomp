#pragma once

#include "hkReferencedObject.h"
#include "hkSingleton.h"

class hkBool;
class hkError;
// hkDefaultError is constructed outside the services translation unit.
// The empty singleton base owns no fields; publication is explicit.
template<> inline hkSingleton<hkError>::hkSingleton() = default;

// The retail hkError vtable has no concrete implementation of these six
// operations. hkDefaultError / HavokError provide the actual handlers.
class hkError : public hkReferencedObject, public hkSingleton<hkError> {
public:
    enum Message { MESSAGE_REPORT, MESSAGE_WARNING, MESSAGE_ASSERT, MESSAGE_ERROR };
    virtual ~hkError() throw();
    virtual int message(int, int, const char*, const char*, int) = 0;
    virtual void setEnabled(int, hkBool) = 0;
    virtual hkBool isEnabled(int) = 0;
    virtual void enableAll() = 0;
    virtual void beginSection(int, const char*) = 0;
    virtual void endSection() = 0;
    static hkError* s_instance;
};
