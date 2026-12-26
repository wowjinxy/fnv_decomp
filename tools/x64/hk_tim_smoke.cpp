#include <fnv_win32_hk_tim.h>
#include <cassert>
#include <cstring>
#include <initializer_list>

using namespace InvalidateTimDetail;
static Method methods[0x49 + 256]{};
static Input input{methods};
static TimNode node;
static unsigned calls, offset;

static void __cdecl observe(Node* entry, void* data, const Input& owner)
{
    ++calls;
    assert(entry == &node && &owner == &input);
    assert(data == reinterpret_cast<unsigned char*>(&node) + offset);
    if (offset == 48) {
        assert(entry->time == -1.0f);
        for (float value : node.normal) assert(value == 0);
    }
}

int main()
{
    for (unsigned type : {0u, 7u, 255u}) {
        auto& callback = methods[0x49 + type].invalidate;
        for (bool enabled : {false, true}) {
            callback = enabled ? observe : nullptr;
            for (unsigned c = 0; c < 256; ++c) {
                std::memset(&node, 0x55, sizeof(node));
                node.command = static_cast<unsigned char>(c);
                node.agentType = static_cast<unsigned char>(type);
                TimNode expected = node;
                const bool tim = c == 4 || c == 12;
                const bool shortForm = c == 2 || c == 6 || c == 10 || c == 14;
                if (tim) {
                    expected.time = -1.f;
                    for (float& v : expected.normal) v = 0;
                }
                calls = 0;
                offset = tim ? 48 : 32;
                hkAgentNnMachine_InvalidateTimInAgent(&node, input);
                assert(calls == unsigned(enabled && (tim || shortForm)));
                assert(std::memcmp(&expected, &node, sizeof(node)) == 0);
            }
        }
        callback = nullptr;
    }
}
