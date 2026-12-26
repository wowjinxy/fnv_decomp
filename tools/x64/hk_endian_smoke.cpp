#include <cassert>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <fnv_native_havok_memory.h>
#include <fnv_native_havok_services.h>
#include <hkMemoryRouter.h>
#include <havok/hkpSerializedAgentNnEntry.h>

// Test identities only, consumed by the production key lookup.
#define KEY(fn, n) static void fn() { std::exit(n); }
KEY(hkBoxBoxAgent3_process, 1)
KEY(hkCapsuleTriangleAgent3_process, 2)
KEY(hkPredGskAgent3_process, 3)
KEY(hkPredGskCylinderAgent3_process, 4)
KEY(hkConvexListAgent3_process, 5)
KEY(hkListAgent3_process, 6)
KEY(hkBvTreeAgent3_process, 7)
KEY(process_00d35770, 8)
KEY(hkpCollectionAgent3_process, 9)
#undef KEY
#include <contact_dispatch.inl>

static Context dispatcher;
static Context* context = &dispatcher;

static void reverseWord(unsigned char* data, int off)
{
    unsigned char copy[4];
    memcpy(copy, data + off, 4);
    for (int i = 0; i < 4; ++i)
        data[off+i] = copy[3-i];
}

static void properties()
{
    unsigned char bytes[68], expected[68];
    for (int i = 0; i < sizeof(bytes); ++i) bytes[i] = static_cast<unsigned char>(i + 1);
    memcpy(expected, bytes, sizeof(bytes));
    for (int start : {1, 33})
        for (int offset : {0, 4, 8, 16, 20, 24})
            reverseWord(expected, start + offset);

    hkpSerializedAgentNnEntry saved;
    saved.m_nnEntryData[0] = 0;
    saved.m_atom.m_numUserDatasForBodyA = 1;
    saved.m_atom.m_numUserDatasForBodyB = 2;
    saved.m_atom.m_contactPointPropertiesStriding = 32;
    saved.m_propertiesStream.m_data = bytes + 1;
    saved.m_propertiesStream.m_iElementCount = 65;
    saved.m_propertiesStream.m_iCapacityState = 0x80000041;
    memset(saved.m_endianCheckBuffer, 0, 4);
    swapContactEndian(&context, &saved);
    assert(!memcmp(bytes, expected, sizeof(bytes)));
    assert(!memcmp(saved.m_endianCheckBuffer, "\3\1\0\0", 4) && saved.m_version == 1);
    swapContactEndian(&context, &saved);
    for (int i = 0; i < sizeof(bytes); ++i) assert(bytes[i] == i + 1);
}

static void commands()
{
    dispatcher.entries[13].key = reinterpret_cast<unsigned>(hkCapsuleTriangleAgent3_process);
    for (bool outer : {true, false}) {
        for (int op = 0; op <= 15; ++op) {
            alignas(16) unsigned char data[160], expected[160];
            for (int i = 0; i < 160; ++i) data[i] = static_cast<unsigned char>(i);
            data[0] = op;
            data[1] = 13;
            data[3] = 112;
            memcpy(expected, data, 160);
            bool shortForm = op == 2 || op == 3 || op == 10 || op == 11;
            bool longForm = (op >= 4 && op <= 6) || (op >= 12 && op <= 14);
            int size = -1;
            bool nested = true;
            ProcessInput(&context, reinterpret_cast<Input*>(data), nullptr, outer, &size, &nested);
            assert(!nested);
            if (shortForm || longForm) {
                assert(size == 112);
                if (!outer) {
                    reverseWord(expected, 4);
                    reverseWord(expected, 8);
                }
                if (longForm)
                    for (int base = outer ? 24 : 12; base < (outer ? 48 : 32); base += 4)
                        if (!outer || base != 28) reverseWord(expected, base);
                int payload = (outer ? 32 : 16) + (longForm ? 16 : 0);
                for (int off : {0, 2, 4}) {
                    expected[payload + off] = payload + off + 1;
                    expected[payload + off + 1] = payload + off;
                }
                for (int off : {8, 12, 16, 20, 24}) reverseWord(expected, payload + off);
            } else {
                assert(size == (op < 2 ? 16 : -1));
            }
            assert(!memcmp(data, expected, sizeof(data)));
        }
    }
}

static void nested()
{
    struct Sector {
        int used;
        int pad[3];
        unsigned char bytes[496];
    } parent{}, leaf{};
    dispatcher.entries[2].key = reinterpret_cast<unsigned>(hkListAgent3_process);
    dispatcher.entries[3].key = reinterpret_cast<unsigned>(hkPredGskAgent3_process);
    parent.used = 48;
    parent.bytes[16] = 2;
    parent.bytes[17] = 2;
    parent.bytes[19] = 32;
    leaf.used = 48;
    leaf.bytes[0] = 2;
    leaf.bytes[1] = 3;
    leaf.bytes[3] = 48;
    leaf.bytes[16] = 7;
    leaf.bytes[17] = 9;
    leaf.bytes[30] = 1; // one 8-byte item at payload + 16
    leaf.bytes[34] = 11;
    leaf.bytes[35] = 12;
    leaf.bytes[48] = 0xfe;
    auto* parentSector = reinterpret_cast<BlockE061*>(&parent);
    auto* leafSector = reinterpret_cast<BlockE061*>(&leaf);
    ListE061 child{&leafSector, 1, 0, nullptr, 0};
    // At the second record, the child's offset == cursor. Do not advance.
    struct Child {
        ListE061 track;
        int spare;
        int index, offset;
    } childEntry{child, 0, 0, 16};
    auto* embedded = reinterpret_cast<ListEntryE061*>(&childEntry);
    ListE061 root{&parentSector, 1, 0, &embedded, 1};
    Input input{};
    input.type = 2;
    input.selector = 2;
    input.component = 80;
    bool changed = false;
    int size = 0;
    ProcessInput(&context, &input, &root, true, &size, &changed);
    assert(changed && size == 80);
    assert(leaf.bytes[16] == 9 && leaf.bytes[17] == 7);
    assert(leaf.bytes[34] == 12 && leaf.bytes[35] == 11 && leaf.bytes[48] == 0xfe);
}

int main()
{
    hkMemoryRouter router;
    bhkMemoryAllocator heap;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    properties();
    commands();
    nested();
    hkMemoryRouter::replaceInstance(nullptr);
}
