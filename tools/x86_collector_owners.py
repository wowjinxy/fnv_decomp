"""Win32 CD point collector lifetime and linear-cast variant ownership."""
from hashlib import sha256
from x86_curve_owners import definition
from x86_doors import edit

CPU = 'src/havok/physics/collide/query/multithreaded/collisionquery/cpu/'
OWNER = CPU + 'hkpcpuworldgetclosestpointsjob_gs_ehsc_nogs_noehsc_variant.cpp'
PAIR = CPU + 'hkpcpuworldgetclosestpointsjob.cpp'
CAST = CPU + 'hkpcpuworldlinearcastjob.cpp'
JOB = CPU + 'hkpcpuworldlinearcastjob_ehsc_noehsc_variant_rtm_variant.cpp'
AGENT = 'src/havok/physics/collide/agent/'
PROXY = 'src/havok/physics/utilities/charactercontrol/characterproxy/hkpcharacterproxy'
# Number of local base definitions. These include inline copies not
# reported individually by LINK (some do not initialize the distance).
USERS = {
    AGENT + 'miscagent/bv/hkpbvagent.cpp': 2,
    AGENT + 'miscagent/transform/hkptransformagent.cpp': 1,
    AGENT + 'util/linearcast/hkpiterativelinearcastagent_rtm_variant.cpp': 1,
    JOB: 3,
    PROXY + '.cpp': 3,
    PROXY + '_gs_nogs_variant.cpp': 2,
    'src/staging/blk_00d20000_od_o2_nood_variant.cpp': 2,
    'src/staging/blk_00de0000_od_o2_gs_nood_nogs_variant.cpp': 2,
}


def collector_owners(text, path):
    if path in (PAIR, OWNER):
        # The job's hkCpuWorldGetClosestPointsCollector already emits
        # DF6DB0 (-4) and DF6DC0 (-8) into its two secondary vtables.
        # Both reach DF6DD0, the flag-taking scalar deleting destructor.
        # Neither of the matching-only void signatures models that ABI.
        first = text.index('// FUN_00df6db0 - base-class adjustment thunk')
        end = text.index('typedef float hkReal;', first) if path == OWNER else len(text)
        if sha256(text[first:end].encode()).hexdigest() != {
            PAIR: '8d289309e7489ec4e29ccc495618edab523d0a3763d1d477a238e712ed316d29',
            OWNER: '46d3c54be53059a929988ecbf584219e05283dad7e61f4dac0f22f95cbb6ba8e',
        }[path]:
            raise ValueError(f'Review changed closest-point destructor models: {path}')
        text = text[:first] + text[end:]
    if path == OWNER:
        # DF6B91 and DF737E load 0104DA48 (7F7FFFEE), not FLT_MAX.
        return edit(text, 'void hkpCdPointCollector::reset()', '''static_assert(sizeof(hkpCdPointCollector) == 8);
static_assert(offsetof(hkpCdPointCollector, m_earlyOutDistance) == 4);
void hkpCdPointCollector::reset()''')
    if path == CAST:
        # DF71F5 calls C85750; heap at +10, blockFree at slot +8.
        first = text.index('struct S_00df71d0_Heap\n')
        end = text.index('struct S_00df71d0_B0\n', first)
        text = edit(text, text[first:end], '''#include "hkMemoryRouter.h"
extern "C" hkMemoryRouter* __cdecl hkMemoryRouter_getInstance() noexcept;
static_assert(offsetof(hkMemoryRouter, m_heap) == 0x10);

''')
        text = edit(text, 'hkMemoryRouter_getInstance()->heap().ReleaseBlock(p, n);',
                    'hkMemoryRouter_getInstance()->heap().blockFree(p, static_cast<int>(n));')
        return edit(text, 'FUN_00df71d0::FUN_00df71d0()',
                    'static_assert(sizeof(FUN_00df71d0) == 0x90);\nFUN_00df71d0::FUN_00df71d0()')
    if path == JOB:
        # This unit supplies DF7340. Its unused second model of the
        # DF71B0 thunk and DF71D0 destructor has different base classes.
        first = text.index('struct DF71B0Primary {')
        end = text.index('typedef float hkReal;', first)
        if sha256(text[first:end].encode()).hexdigest() != 'e437ba3fd8ecedefef61e97319c1aea849fa0b58af58906f41eba5ce4f4199c0':
            raise ValueError('Review changed linear cast variant')
        text = text[:first] + text[end:]
    if path in USERS:
        lines = [s for s in text.splitlines() if 'hkpCdPointCollector::' in s]
        if len(lines) != USERS[path]:
            raise ValueError(f'Review changed collector definitions: {path}')
        for line in lines:
            text = edit(text, definition(text, line), '')
    return text
