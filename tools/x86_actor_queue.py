"""Connect the path manager's two-base queue to its existing constructor."""
from hashlib import sha256
from x86_doors import block, edit

MANAGER = 'src/fallout_shared/pathfinding/pathmanager'
STAGE = 'src/staging/blk_00'
QUEUE = '''#include "ActorPathingMessageQueue.h"
// 008DF9B0: NiRefObject (+14h) before the list. Constructor 008DF900
// emits the 00905B90 secondary entry and 008DF980 (size 1Ch).
ActorPathingMessageQueue::~ActorPathingMessageQueue() = default;
'''


def actor_queue(text, path):
    if path == MANAGER + '_decls.h':
        return edit(text, '    ~ActorPathingMessage();',
                    '    ActorPathingMessage();\n    ~ActorPathingMessage();')
    if path == MANAGER + '.cpp':
        text = block(text, 'struct SpObst\n', 'void _Deallocate(void*);\nstruct Holder006e9f90', '')
        end = 'FUN_009055c0::~FUN_009055c0()\n{\n    F55C0Item kItem;\n    while (Pop(kItem))\n    {\n    }\n}'
        text = block(text, '// Destructor: pop and discard every queued item', end, '')
        return edit(text, end, '#include "fnv_win32_actor_queue.inl"')
    if path == STAGE + '8c0000_od.cpp':
        text = block(text, 'extern "C" void __cdecl _delete(void* p, unsigned int size);', 'struct NiFixedStr\n', '')
        return block(text, 'struct B8DF9B0Queue\n', '// Forward a reference\'s base form', '')
    if path == STAGE + '900000_o2.cpp':
        if sha256(text.encode()).hexdigest() != '66ef84f49285ac270595a60b27c7347bca56c51787e2a8a6ffd8e027e71581f9':
            raise ValueError('Check 00905B90 coverage')
        return QUEUE
    if path == STAGE + '900000_od.cpp':
        # 00905930 is the compiler-generated list deleting entry in 010883F8.
        return block(text, 'struct FUN_009055c0_Class\n', 'struct FUN_00905960_Class\n', '')
    return text
