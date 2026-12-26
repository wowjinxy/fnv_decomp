#include "fnv_native_havok_base.h"
#include "fnv_native_havok_builders.h"
#include "fnv_native_havok_compat.h"
#include "fnv_native_havok_ref.h"
#include "fnv_native_havok_types.h"
#include "fnv_native_havok_trace.h"
#if defined(_M_IX86)
#include "fnv_win32_hk_tracer.h"
#endif
#include "hkVtableClassRegistry.h"
#include "hkProcessFactory.h"

#include <iterator>
#include <stdexcept>

namespace FnvHavok {
// These are deliberately typed native entry points. The existing matching
// definitions still use incompatible x86 storage or vtable representations.
// Each factory must construct its real object and publish only a typed alias
// to the slot read by its users. Do not replace required factories with null.
hkReferencedObject* CreateVersionPatchManager();
hkReferencedObject* CreateDebugDisplay();
}

namespace {
using namespace FnvHavok;

hkReferencedObject* LoadRetailBuiltinTypes()
{
    if (!hkSingleton<hkTypeInfoRegistry>::s_instance || !hkSingleton<hkClassNameRegistry>::s_instance ||
        !hkSingleton<hkVtableClassRegistry>::s_instance)
        return nullptr;
    const auto catalog = RetailGameReflection();
    if (catalog.classCount != RetailClassCount || catalog.typeCount != RetailTypeCount)
        throw std::logic_error("The required retail Havok catalog is incomplete");
    return CreateBuiltinTypeRegistry(catalog);
}

// Reverse retail CRT registration order (head at 0x01268790), verified
// against the 18 static nodes in the PC image. Unported factories stay
// required in strict game links; the smoke links base.cpp, not this TU.
enum : std::size_t { DummyIndex = 13 };
Singleton retailSingletons[] = {
    {"hkpUserConvexRadiusBuilder", CreateUserConvexRadiusBuilder, nullptr, PublishUserConvexRadiusBuilder}, // 0x00DE43E0
    {"hkpUserShapeDisplayBuilder", CreateUserShapeDisplayBuilder, nullptr, PublishUserShapeDisplayBuilder}, // 0x00DDFCD0
    {"hkProcessFactory", CreateProcessFactory, nullptr, PublishProcessFactory}, // 0x00DD9550
    {"hkSystemClock", CreateSystemClock, nullptr, PublishSystemClock}, // 0x00DD8FA0
    {"hkSerializeDeprecated", CreateSerializeDeprecated, nullptr, PublishSerializeDeprecated}, // 0x00DBA610
    {"hkVersionPatchManager", CreateVersionPatchManager}, // 0x00DBA1E0
    {"hkTypeInfoRegistry", CreateTypeInfoRegistry, nullptr, PublishTypeInfoRegistry}, // 0x00DB7A20
    {"hkDefaultClassNameRegistry", CreateDefaultClassNameRegistry, nullptr, PublishDefaultClassNameRegistry}, // 0x00DB79C0
    {"hkVtableClassRegistry", CreateVtableClassRegistry, nullptr, PublishVtableClassRegistry}, // 0x00DB7960
#if defined(_M_IX86)
    {"hkStackTracer", nullptr, nullptr, FnvHkTrace::unpublish},
#else
    {"hkStackTracer", nullptr},
#endif
    {"hkTraceStream", CreateTraceStream, nullptr, PublishTraceStream}, // 0x00D87B90
    {"hkpUserShapePhantomTypeIdentifier", CreateUserShapePhantomTypeIdentifier, nullptr,
     PublishUserShapePhantomTypeIdentifier}, // 0x00D66730
    {"hkBuiltinTypeRegistry", LoadRetailBuiltinTypes, nullptr, PublishBuiltinTypeRegistry}, // 0x00D47820
    {"hkDummySingleton", CreateDummySingleton}, // 0x00CBB9C0
    {"hkFileSystem", nullptr},
    {"hkError", nullptr},
    {"hkDebugDisplay", CreateDebugDisplay}, // 0x00C99F80
    {"hkReferencedObjectLock", CreateReferencedObjectLock, nullptr, PublishReferencedObjectLock}, // 0x00C903E0
};

void CallRetailStartupSlot()
{
    if (!retailSingletons[DummyIndex].instance)
        throw std::logic_error("Havok dummy singleton was not initialized");
    CallDummySingleton(*retailSingletons[DummyIndex].instance);
}
}

int FnvHavok::StartRetailBaseSystem(hkMemoryRouter* router)
{
    return StartBaseSystem(router, PrintHavokMessage, nullptr, retailSingletons, std::size(retailSingletons),
                           CallRetailStartupSlot);
}
