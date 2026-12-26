#pragma once
#include <cstddef>

namespace InvalidateTimDetail {
struct Input;
struct alignas(16) Node {
    unsigned char command;
    unsigned char agentType;
    unsigned char opaque[0x16];
    float time;
    int reserved;
};
struct TimNode : Node {
    float normal[4];
};
using Invalidate = void (__cdecl*)(Node*, void*, const Input&);
struct Method {
    Invalidate invalidate;
    unsigned char other[0x4c];
};
struct Input {
    Method* methods;
};
static_assert(offsetof(Node, time) == 0x18 && sizeof(Node) == 0x20);
static_assert(offsetof(TimNode, normal) == 0x20 && sizeof(TimNode) == 0x30);
static_assert(sizeof(Method) == 0x50 && offsetof(Method, invalidate) == 0);
static_assert(sizeof(Input) == 4 && offsetof(Input, methods) == 0);
}

void __cdecl hkAgentNnMachine_InvalidateTimInAgent(
    InvalidateTimDetail::Node*, const InvalidateTimDetail::Input&);
