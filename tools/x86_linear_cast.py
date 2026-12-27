"""Route the Win32 forwarder and the direct/inverse cast tables to their mapped entries."""
from x86_doors import edit
from x86_curve_owners import definition


LIST = 'src/havok/physics/collide/agent/compoundagent/list/hkplistagent.cpp'
CONVEX = 'src/havok/physics/collide/agent/deprecated/convexlist/hkpconvexlistagent.cpp'
AGENTS = 'src/staging/blk_00d20000_o2.cpp'
REGISTER = 'src/staging/blk_00d40000_o2.cpp'
SHAPE = 'src/havok/physics/collide/agent/compoundagent/shapecollection/hkpshapecollectionagent.cpp'
COLLECTION = '#include "fnv_win32_hk_collection_cast.h"\n'
HEADER = '#include "fnv_win32_hk_linear_cast.h"\n'
DIRECT = 'hkpShapeCollectionAgent_staticLinearCast'
INVERSE = DIRECT + '_UpdateState_00d34810'
FORWARD = 'hkpConvexListAgent_ForwardCall_00d36930'
QUALIFIED = '::fnv_00d34810::' + INVERSE


def linear_cast(text, path):
    if path == SHAPE:
        layout = definition(text, 'struct CollisionAgentContext\n{')
        return edit(text, layout + ';', COLLECTION)
    if path not in (LIST, CONVEX, AGENTS, REGISTER):
        return text
    if path == LIST:
        text = edit(text, 'void __cdecl ' + FORWARD + '(int a1, int a2, int a3, int a4, int a5);', '')
    else:
        prefix = ('' if path == REGISTER else 'extern "C" ') + 'void __cdecl '
        text = edit(text, prefix + INVERSE + '();', '')
        if path == CONVEX:
            text = edit(text, prefix + INVERSE + '(int, int, int, int, int);', '')
            text = edit(text, prefix + FORWARD + '()', prefix + FORWARD +
                        '(int bodyA, int bodyB, int input, int collector, int startCollector)')
            call = QUALIFIED + '(bodyA, bodyB, reinterpret_cast<const fnv_00d34810::Input_d2e9*>(input), collector, startCollector);'
            text = edit(text, INVERSE + '();', call)
            text = edit(text, INVERSE + '(bodyA, bodyB, input, collector, startCollector);', call)
        else:
            text = edit(text, prefix + DIRECT + '();', '')
            text = edit(text, '&' + INVERSE + ';', '&' + QUALIFIED + ';', 2 if path == AGENTS else 1)
        if path == AGENTS:
            text = edit(text, 'void __cdecl ' + DIRECT +
                        '(int a1, int a2, Input_d2e9* input, Record_d2e9* collector, Record_d2e9* startCollector);',
                        '''static_assert(sizeof(Input_d2e9)==0x70 && offsetof(Input_d2e9, m_key)==0x50, "linear cast input");
static_assert(sizeof(Record_d2e9)==0x30 && offsetof(Record_d2e9, m_key)==0x10 &&
              offsetof(Record_d2e9, m_uiFilterValue)==0x20, "flipped collector");''')
            text = edit(text, DIRECT + '(a1, a2, &local, &rec,',
                        '::' + DIRECT + '(reinterpret_cast<const hkpCdBody*>(a1), '
                        'reinterpret_cast<const hkpCdBody*>(a2), '
                        'reinterpret_cast<const CollisionAgentContext*>(&local), &rec,', 2)
            # Child-agent references in this staging unit are compiled
            # with the class forward declaration. Only the two direct
            # users need the collection unit's concrete struct layout.
            start = text.index('namespace fnv_00d34810 {')
            end = text.index('}  // namespace fnv_00d34810', start) + len('}  // namespace fnv_00d34810')
            flipped = text[start:end]
            text = text[:start] + text[end:]
            table = definition(text, 'void __cdecl hkpListAgent_initAgentFunc(void* apObject)')
            text = edit(text, table, 'void __cdecl hkpListAgent_initAgentFunc(void* apObject);')
            table = edit(table, '&hkpListAgent_createListAAgent;', 'static_cast<void (__cdecl*)()>(&hkpListAgent_createListAAgent);')
            text += '\n' + COLLECTION + flipped + '\n' + table + '\n'
        elif path == REGISTER:
            text = COLLECTION + text
    return HEADER + text
