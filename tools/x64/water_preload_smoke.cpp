// Record services outside TES::CreateTextureImage. No renderer or game files.
#if !defined(_M_IX86) || defined(NDEBUG)
#error Requires Win32 and enabled assertions
#endif
#include <cassert>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <intrin.h>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "AutoMemContext.h"
#include "Setting.h"
#include "TES.h"
#include "TESDataHandler.h"
#include "TESWaterForm.h"
#include "NiSourceTexture.h"
#include "FormComponentString.h"
#include "BSShaderTextureDefaults.h"
#include "BSTexturePalette.h"
#include "FnvWarning.h"
#include "src/bssystem/filefinder_filefinder_decls.h"
#include "fnv_native_allocator.h"
#include "fnv_native_nirefobject.inl"
#include "fnv_native_string_table.inl"

namespace {
// Only fields touched by the extracted methods are live; engine constructors
// and virtual teardown require the full game. Keep an external texture ref.
template<class T> struct Storage {
    alignas(T) unsigned char bytes[sizeof(T)]{};
    T* get() { return reinterpret_cast<T*>(bytes); }
};
Storage<Setting> gate;
Storage<TESDataHandler> handler;
Storage<TES> loader;
struct Request {
    const char* path;
    NiSourceTexture* cached;
    NiSourceTexture* created;
    FileFinder::FILE_LOCATION location;
    bool archiveOnly;
};
Request requests[2];
unsigned calls;
unsigned refsBeforeCreate;
int expectedContext;
const char* remaining;

// An unexpected call or reordering fails even when the returned pointer matches.
void Record(char event)
{
    assert(FnvMemory::Context() == expectedContext);
    assert(*remaining == event);
    ++remaining;
}

void Expect(const char* events, int context)
{
    calls = 0;
    remaining = events;
    expectedContext = context;
}
}

Setting& g_011c7b98 = *gate.get();
TESDataHandler* g_dataHandler = handler.get();
TES* g_TES = loader.get();

bool __cdecl FindTextureByPath(const char* path, NiTexture** output)
{
    Record('L');
    assert(output && !*output && calls < 2);
    const Request& request = requests[calls++];
    assert(path == request.path);
    if (!request.cached)
        return false;
    request.cached->IncRefCount(); // Palette gives the caller one owned reference.
    *output = request.cached;
    return true;
}

FileFinder::FILE_LOCATION __cdecl FileFinder::Exist(const char* path, char* output, unsigned flags, unsigned mask)
{
    Record('F');
    const auto& request = requests[calls - 1];
    assert(path == request.path && !output);
    assert(flags == (request.archiveOnly ? 6u : 0u));
    assert(mask == (request.archiveOnly ? 2u : 0xffffu));
    return request.location;
}

NiSourceTexture* NiSourceTexture::Create(const NiFixedString& path, NiTexture::TextureFormatPreferences& prefs,
                                         bool first, bool second)
{
    Record('C');
    const auto& request = requests[calls - 1];
    assert(path.m_kHandle && !std::strcmp(path.m_kHandle, request.path));
    assert(&prefs == &DAT_011a9598 && first && !second);
    refsBeforeCreate = request.created ? request.created->GetRefCount() : 0;
    return request.created;
}

void __cdecl TextureFileEntrySetter::SetTexture(NiTexture* texture, const BSFileEntry* entry)
{
    Record('R');
    assert(!entry && texture && texture == requests[calls - 1].created);
    assert(texture->GetRefCount() == refsBeforeCreate + 1);
}

int __cdecl Warning(const char* format, ...)
{
    Record('W');
    va_list args;
    va_start(args, format);
    char message[256];
    const int count = std::vsnprintf(message, sizeof(message), format, args);
    va_end(args);
    assert(count > 0 && std::strstr(message, "TES::CreateTextureImage"));
    assert(std::strstr(message, requests[calls - 1].path));
    return 0;
}

#include "water_preload_bodies.inl"

// L = palette lookup, F = file check, C = create, R = register, W = warning.
static void CheckResolution(NiSourceTexture* left, NiSourceTexture* right)
{
    const char path[] = "Water\\Direct.dds";
    NiPointer<NiSourceTexture> output(right);
    const auto resolve = [&](Request request, bool optional, const char* events, NiSourceTexture* expected) {
        requests[0] = request;
        Expect(events, FnvMemory::Context());
        g_TES->CreateTextureImage(path, output, optional, request.archiveOnly);
        assert(!*remaining && output.m_pObject == expected);
        assert(left->GetRefCount() == 1u + (left == expected));
        assert(right->GetRefCount() == 1u + (right == expected));
    };
    // A cache hit takes priority even when the requested archive has no file.
    resolve({path, left, right, FileFinder::NOTFOUND, true}, true, "L", left);
    resolve({path, left, right, FileFinder::HARDDRIVE, false}, false, "L", left);
    resolve({path, nullptr, right, FileFinder::NOTFOUND, true}, true, "LF", nullptr);
    resolve({path, nullptr, right, FileFinder::ARCHIVE, true}, true, "LFCR", right);
    resolve({path, nullptr, nullptr, FileFinder::HARDDRIVE, false}, true, "LFC", nullptr);
    // A required image still attempts creation after NOTFOUND. Warn only on failure.
    resolve({path, nullptr, left, FileFinder::NOTFOUND, false}, false, "LFCR", left);
    resolve({path, nullptr, nullptr, FileFinder::NOTFOUND, true}, false, "LFCW", nullptr);
}

int main()
{
    assert(FnvMemory::Initialize());
    Storage<TES> receiver;
    Storage<TESWaterForm> first, blank, last;
    Storage<BSSimpleList<TESWaterForm*>> secondNode, thirdNode;
    Storage<NiSourceTexture> a, b;
    auto* left = a.get();
    auto* right = b.get();
    left->IncRefCount();
    right->IncRefCount();
    CheckResolution(left, right);
    const auto preload = [&](const char* events) {
        const int previous = FnvMemory::Context();
        Expect(events, 29);
        receiver.get()->PreloadPlaceableWaterNoiseTextures();
        assert(!*remaining && FnvMemory::Context() == previous);
    };

    *g_011c7b98.Bool() = false;
    preload(""); // Empty list, even with the gate open.
    auto* head = &g_dataHandler->listWater[0];
    head->m_item = first.get();
    head->m_pkNext = secondNode.get();
    secondNode.get()->m_item = blank.get();
    secondNode.get()->m_pkNext = thirdNode.get();
    thirdNode.get()->m_item = last.get();
    char path1[] = "Water\\First.dds", path2[] = "Water\\Last.dds";
    auto& name1 = first.get()->NoiseTexture.FullNameComponent;
    auto& name2 = last.get()->NoiseTexture.FullNameComponent;
    name1.pString = path1;
    name1.sLen = sizeof(path1) - 1;
    name2.pString = path2;
    name2.sLen = sizeof(path2) - 1;
    requests[0] = {path1, left, nullptr, FileFinder::NOTFOUND, false};
    requests[1] = {path2, nullptr, right, FileFinder::HARDDRIVE, false};
    blank.get()->spNoiseTexture = left;
    first.get()->spNoiseTexture = right;

    *g_011c7b98.Bool() = true;
    preload("");
    assert(first.get()->spNoiseTexture.m_pObject == right && !last.get()->spNoiseTexture.m_pObject);
    assert(left->GetRefCount() == 2 && right->GetRefCount() == 2);

    // First pass replaces the previous image, second pass returns identical pointers.
    *g_011c7b98.Bool() = false;
    for (int pass = 0; pass < 2; ++pass)
    {
        preload("LLFCR");
        assert(first.get()->spNoiseTexture.m_pObject == left);
        assert(blank.get()->spNoiseTexture.m_pObject == left);
        assert(last.get()->spNoiseTexture.m_pObject == right);
        assert(left->GetRefCount() == 3 && right->GetRefCount() == 2);
    }

    // A failed lookup clears an old image; a missing name skips assignment entirely.
    requests[0].cached = nullptr;
    preload("LFLFCR");
    assert(!first.get()->spNoiseTexture.m_pObject && blank.get()->spNoiseTexture.m_pObject == left);
    assert(last.get()->spNoiseTexture.m_pObject == right);
    assert(left->GetRefCount() == 2 && right->GetRefCount() == 2);
    blank.get()->SetTexture(nullptr);
    last.get()->SetTexture(nullptr);
    assert(left->GetRefCount() == 1 && right->GetRefCount() == 1);
    NiGlobalStringTable_FreeUnusedStrings();
    std::puts("Win32 water preload: gate, empty list, palette, archive, creation, warnings and refcounts passed");
}
