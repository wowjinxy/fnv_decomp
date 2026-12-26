#include "fnv_native_havok_base.h"
#include "hkError.h"
#include "hkErrStream.h"
#include <cstring>
#include <intrin.h>

static_assert(offsetof(hkReferencedObject, m_referenceCount) == 6);

// @fnv 0x00cb1660
void __cdecl hkReferenceCountError(const void* object, const char* why)
{
    alignas(16) char text[512] = {};
    hkErrStream stream(text, sizeof(text));
    // The caller can be diagnosing an object during destruction. Read
    // only the signed count, without dispatching through its vtable.
    short refs;
    std::memcpy(&refs, static_cast<const char*>(object) + 6, sizeof(refs));
    hkOstream& output = stream;
    output << "Reference count error on object " << object << " with ref count of ";
    output.WriteInt(refs) << " in " << why << ".\n"
        << " * Are you calling delete instead of removeReference?\n"
        << " * Have you called removeReference too many times?\n"
        << " * In a multithreaded environment, what is the hkReferencedObject lock mode you use (see setLockMode())?\n"
        << " * Is this a valid object?\n"
        << " * Do you have more than 32768 references? (unlikely)\n";
    if (DAT_01268360->message(hkError::MESSAGE_ERROR, 0x2c66f2d8, text,
                              ".\\System\\Error\\hkError.cpp", 33))
        __debugbreak();
}

// @fnv 0x00cb1750
void __cdecl _hkErrorMessage(const char* message)
{
    alignas(16) char text[512] = {};
    hkErrStream stream(text, sizeof(text));
    stream.ProcessAndReturnValue_00cc01c0(message);
    if (DAT_01268360->message(hkError::MESSAGE_ERROR, 0x2636fe25, text,
                              ".\\System\\Error\\hkError.cpp", 40))
        __debugbreak();
}
