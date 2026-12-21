#include <cassert>
#include <cstddef>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include "BSFormat.h"
#include "queued_description.inl"

static_assert(sizeof(void*) == 4 && offsetof(QRequest, name) == 0x28 && offsetof(QRequest, entry) == 0x2C);

static void Check(QRequest& request, const char* expected)
{
    char storage[256];
    memset(storage, '@', sizeof(storage));
    const auto capacity = strlen(expected) + 1;
    assert(capacity + 2 <= sizeof(storage));
    assert(request.QueuedFileEntry_GetDescription(storage + 1, capacity, "mesh"));
    assert(storage[0] == '@' && storage[capacity + 1] == '@');
    assert(!memcmp(storage + 1, expected, capacity));
}

int main()
{
    QEntry entry{0, 0, 0xc000002a, 0x80000011};
    QRequest request{};
    request.entry = &entry;
    request.name = "a%b.nif";
    Check(request, "Queued mesh a%b.nif with file entry offset 17 and size 42");
    request.name = nullptr;
    Check(request, "Queued mesh with file entry offset 17 and size 42");
    request.entry = nullptr;
    request.name = "x.nif";
    Check(request, "Queued mesh x.nif");
    char text[64];
    assert(BSsprintf(text, sizeof(text), "GRASS2%03i.vso", 7) == 13);
    assert(!strcmp(text, "GRASS2007.vso"));
    const char expected[] = "Cell NONE, -1.25 2.50 0.00";
    assert(BSsprintf(text, sizeof(text), "Cell %s, %.2f %.2f %.2f", "NONE", -1.25f, 2.5f, 0.f)
           == sizeof(expected) - 1);
    assert(!strcmp(text, expected));
}
