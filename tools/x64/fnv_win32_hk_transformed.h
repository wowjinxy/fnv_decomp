#pragma once
#include <cstddef>
class hkpCdBody;
class hkMotionState;

// CFE1D0. The result borrows either the original body or a caller scratch
// slot. The shared flag is only written when a transform is encountered.
const hkpCdBody* __cdecl hkAgentMachine_processTransformedShapes(
    const hkpCdBody* body, hkpCdBody* bodies, hkMotionState* motion,
    unsigned int slots, unsigned char* flag);
