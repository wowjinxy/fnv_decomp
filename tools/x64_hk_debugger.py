"""Win32 Havok debugger arrays and listener subobjects."""
import re

DEBUGGER = 'src/havok/common/visualize/hkvisualdebugger.cpp'
CONTEXT = 'src/havok/physics/utilities/visualdebugger/hkpphysicscontext.cpp'


def debugger_calls(source, path):
    def change(old, new, n=1):
        nonlocal source
        if source.count(old) != n:
            raise ValueError(f'Review debugger calls in {path}: {old}')
        source = source.replace(old, new)

    # CD12E0, CD1330, CD13C0 (twice), CD2470, CD22F0 and CD2530:
    # C85750 returns the thread router; C90940 grows the array via its heap.
    source = re.sub(r'^(?:extern )?void (?:__cdecl )?ResizeAudioStream\([^;\n]*\);\n',
                    '', source, flags=re.M)
    if path == DEBUGGER:
        change('ResizeAudioStream(router->m_heap,', 'hkArrayUtil::_reserveMore(router->heap(),')
        change('void* heap = hkMemoryRouter::getInstance().m_heap;',
               'hkMemoryAllocator& heap = hkMemoryRouter::getInstance().heap();')
        change('fnv_00cd1330::ResizeAudioStream(heap,', 'hkArrayUtil::_reserveMore(heap,')
        change('ResizeAudioStream(router.m_heap,', 'hkArrayUtil::_reserveMore(router.heap(),')
        change('    hkVisualDebuggerTrackedObject& e =', '''    static_assert(sizeof(hkVisualDebuggerTrackedObject) == 12);
    static_assert(offsetof(hkVisualDebugger, m_trackedObjects) == 0x28);
    static_assert(offsetof(hkVisualDebugger, m_trackCallbacks) == 0x34);
    static_assert(offsetof(hkVisualDebugger, m_trackCallbackHandles) == 0x40);
    hkVisualDebuggerTrackedObject& e =''')
        return source

    source = '#include <hkVisualDebugger.h>\n#include <hkMemoryRouter.h>\n' + source
    change('AllocatorState* state = hkMemoryRouter_getInstance();',
           'auto& state = hkMemoryRouter::getInstance();')
    change('AllocatorState* holder = hkMemoryRouter_getInstance();',
           'auto& holder = hkMemoryRouter::getInstance();', 2)
    change('ResizeAudioStream(state->allocator,', 'hkArrayUtil::_reserveMore(state.heap(),')
    change('ResizeAudioStream(holder->allocator,', 'hkArrayUtil::_reserveMore(holder.heap(),', 2)

    # CD10A0: retain the callback ABI and the original -50/-54/-58/-5C
    # receiver adjustments. The value is the object, not an object ID.
    source, count = re.subn(r'struct (?:Owner|CD1FA0Target|FUN_00cd10a0_Class)\n'
                            r'\{\n    void UntrackObject\([^;]*\);\n};\n', '', source)
    if count != 4:
        raise ValueError('Review the debugger removal receivers')
    change('Owner* owner = *(Owner**)', 'hkVisualDebugger* owner = *(hkVisualDebugger**)', 2)
    change('(*(Owner**)', '(*(hkVisualDebugger**)')
    change('CD1FA0Target* m_target;', 'hkVisualDebugger* m_target;', 2)
    change('FUN_00cd10a0_Class*', 'hkVisualDebugger*', 2)
    change('->UntrackObject(value);', '->removeTrackedObject(reinterpret_cast<void*>(value));', 3)
    change('->UntrackObject(constraint);', '->removeTrackedObject(constraint);')
    change('->UntrackObject((int)&this->m_elements[idx]);', '->removeTrackedObject(&this->m_elements[idx]);')
    # CD1F70 tags the phantom with the address of its embedded collidable,
    # not the four bytes stored there. Its listener starts 0x54 past the owner.
    start = source.index('struct CD1F70Stats\n')
    stop = source.index('class CD1F70Primary\n', start)
    source = source[:start] + 'struct CD1F70Stats;\nextern hkClass g_0126902c;\n' + source[stop:]
    change('CD1F70Collection* m_kPhantoms;', 'hkVisualDebugger* m_kPhantoms;')
    change('// If the collection pointer is set, forwards stats to its child-stats collector under the "Phantoms" name.',
           '''static_assert(sizeof(CD1F70Primary) == 0x58 && offsetof(CD1F70Primary, m_kPhantoms) == 4);
static_assert(sizeof(CD1FA0Primary) == 0x58 && offsetof(CD1FA0Primary, m_target) == 4);''')
    change('m_kPhantoms->AddStat(stats, g_CD1F70Parent, "Phantoms", &stats->m_childStats);',
           '''m_kPhantoms->addTrackedObject(stats, &g_0126902c, "Phantoms",
                                     reinterpret_cast<unsigned long>(stats) + 0x10);''')
    change('// @fnv 0x00cd2080', '''static_assert(offsetof(S_00cd2080_Class, m_target) == 0x0c);
static_assert(offsetof(S_00cd2080_Class, m_elements) == 0x78);
static_assert(sizeof(S_00cd2080_Element) == 0xf0);
// @fnv 0x00cd2080''')
    return source
