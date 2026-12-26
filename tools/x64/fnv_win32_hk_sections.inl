#include "fnv_win32_hk_sections.h"
#include "fnv_win32_hk_pack.h"
#include "fnv_win32_hk_dup.h"
#include "hkArray.h"
#include "hkClass.h"

const hkClass* __fastcall GetParent(const hkClass* cls);

char fnvHkTypesTag[] = "__types__";
char fnvHkDataTag[] = "__data__";
char fnvHkClassNamesTag[] = "__classnames__";

// @fnv 0x00dbdd40
int FnvHkWriterSections::sectionTagToIndex(const char* tag) {
    int index;
    if (tagIndices.get(tag, &index) == 0)
        return index;
    // The writer's +64 array owns each copy. Its +70 map only borrows it.
    char* copy = hkString_strDup_00cb1410(tag);
    index = tags.count;
    tagIndices.insert(copy, index);
    auto& heap = hkMemoryRouter::getInstance().heap();
    if (tags.count == (tags.capacity & 0x3fffffffu))
        hkArrayUtil::_reserveMore(heap, &tags, sizeof(char*));
    tags.data[tags.count++] = copy;
    return index;
}

// @fnv 0x00dbdef0
int FnvHkWriterSections::addSection(const char* tag) {
    return sectionTagToIndex(tag);
}

// @fnv 0x00dbdf30
void FnvHkWriterSections::setSectionForClass(const hkClass* type, const char* tag) {
    int index = sectionTagToIndex(tag);
    classes.insert(type->getName(), index);
}

// @fnv 0x00dbddc0
int FnvHkWriterSections::findSectionFor(void* object, const hkClass* type, const char* tag) {
    int index = pointers.LookupHashEntry(reinterpret_cast<int>(object), -1);
    if (index != -1)
        return index;
    do {
        index = classes.getOrDefault(type->getName(), -1);
        if (index != -1)
            return index;
        type = GetParent(type);
    } while (type);
    return sectionTagToIndex(tag);
}

// @fnv 0x00dbde40
void FnvHkWriterSections::addPendingWrite(void* object, const hkClass* type, void* original,
                                         const hkClass* originalType, const char* tag) {
    int index = findSectionFor(original, originalType, tag);
    auto& heap = hkMemoryRouter::getInstance().heap();
    if (pending.count == (pending.capacity & 0x3fffffffu))
        hkArrayUtil::_reserveMore(heap, &pending, sizeof(FnvHkPendingWrite));
    auto* slot = pending.data + pending.count;
    if (slot)
        *slot = {object, type, original, originalType, index, -1};
    ++pending.count;
    classCount += type == &g_0126cae8;
    objectCount += type != &g_0126cae8;
}
