"""Win32 filter destruction: separate adjustment entries, one owner per filter."""
from hashlib import sha256
from x86_doors import block, edit

FILTER = 'src/havok/physics/collide/filter/'
GROUP = FILTER + 'group/hkpgroupfilter.cpp'
CLASS = FILTER + 'group/hkpgroupfilterclass.cpp'
NULL = FILTER + 'null/hkpnullcollisionfilter.cpp'
WORLD = 'src/havok/physics/dynamics/world/hkpworld.cpp'
UTIL = 'src/havok/physics/utilities/'
DISABLED = UTIL + 'deprecated/disableentity/hkpdisableentitycollisionfilter.cpp'
CONSTRAINED = UTIL + 'collide/filter/constrainedsystem/hkpconstrainedsystemfilter.cpp'
STAGING = 'src/staging/blk_00e40000_o2.cpp'
BORDER = 'src/havok/physics/dynamics/world/broadphaseborder/hkpbroadphaseborder.cpp'
HEADER = '#include "fnv_win32_filter_delete.h"\n'
ROUTER = '''#include "hkMemoryRouter.h"
namespace FnvFilter {
extern "C" hkMemoryRouter* __cdecl hkMemoryRouter_getInstance() noexcept;
static_assert(offsetof(hkMemoryRouter, m_heap) == 0x10);
}
'''
RESET = '''{
    ray = &DAT_010c3b8c;
    rayCollection = &DAT_010c3bac;
    collection = &DAT_010c3b98;
    collidable = &DAT_010c3b80;
    primary = &DAT_0102e388;
}

'''


def replace_models(text, start, digest, replacement, end=None):
    index = text.index(start)
    last = text.index(end, index) if end else len(text)
    if sha256(text[index:last].encode()).hexdigest() != digest:
        raise ValueError('Review changed Havok filter entries ' + start)
    return text[:index] + replacement + text[last:]


def entries(owner, addresses):
    return ''.join(f'// {addr}\ntemplate struct FnvFilter::Entry<FnvFilter::{owner}, 0x{offset:x}>;\n'
                   for addr, offset in addresses)


def primary(owner, cleanup, address):
    return f'''// {address}: release via C85750 only after the complete owner is reset.
FnvFilter::{owner}* FnvFilter::{owner}::destroy(unsigned flags)
{{
    {cleanup}();
    if (flags & 1)
        hkMemoryRouter_getInstance()->heap().blockFree(this, size);
    return this;
}}

'''


def filter_delete(text, path):
    if path == BORDER:
        return border_delete(text)
    if path == DISABLED:
        text = edit(text, '    void* DeleteInstance(unsigned char flags);\n', '')
        text = block(text, 'void* __cdecl hkMemoryRouter_getInstance(void);',
                     '// Empty function that takes an unsigned int argument',
                     HEADER + ROUTER + 'static_assert(offsetof(hkpDisableEntityCollisionFilter, m_disabledEntities) == 0x34);\n'
                     + primary('Disabled', 'destruct', 'DFF930'))
        # E46880 enters with the listener subobject and passes that
        # pointer, not the enclosing filter, to C9C670.
        text = edit(text, 'entity->removeEntityListener(this);',
                    'entity->removeEntityListener_00c9c670(static_cast<hkpEntityListener*>(this));')
        return replace_models(text, '// sub ecx,8; jmp target  ==  MSVC adjustor thunk:',
                              'df91e0cbfeb81575100b3fcf3e7f27e8bf16a943fe679f28122362e6d77975f2',
                              entries('Disabled', [('DFF960', 8), ('DFF970', 12), ('DFF980', 16),
                                                   ('DFF990', 48), ('DFF9A0', 20)]))
    if path == CONSTRAINED:
        text = block(text, 'struct FnvCpu_FUN_00dffb00_CpuAllocator\n',
                     '// Keep the original inline owner calculation',
                     HEADER + ROUTER + primary('Constrained', 'destruct', 'DFFB00'))
        return replace_models(text, '// Adjustor thunk for FUN_00dffb30',
                              'b03a904dcb5de8e295706fd513b3c37a7ac72b0ba31b4e72347b3b44a0b923d5',
                              entries('Constrained', [('DFFB30', 8), ('DFFB40', 12), ('DFFB50', 16),
                                                      ('DFFB60', 48), ('DFFB70', 20)]))
    if path == STAGING:
        return listener_bodies(text)
    if path == GROUP:
        text = block(text, 'struct FUN_00e48a80_struct\n', '// Local extension: the shared group header',
                     HEADER + '// E48A80\nvoid FnvFilter::Group::InitGroupFilterPointers()\n' + RESET)
        return replace_models(text, '// sub ecx,0x10; jmp target  ==  MSVC adjustor thunk for a virtual',
                              'a53720d7548a2b68766ce2e43fcf087297ca60bcdaaaa537dfda483d61254528',
                              entries('Group', [('E00C00', 16), ('E00C10', 20), ('E00C20', 8), ('E00C30', 12)]))
    if path == CLASS:
        return replace_models(text, 'struct CpuAllocator\n',
                              'e4e033f0ddc77152a4be468d4bb13dc24cbcdaf32b49e9c2512b11db99a9a90c',
                              HEADER + ROUTER + primary('Group', 'InitGroupFilterPointers', 'E00C40'))
    if path == NULL:
        return block(text, 'struct FUN_00cfa860\n', 'extern "C" unsigned __int64 __rdtsc(void);',
                     HEADER + '// CFA860\nvoid FnvFilter::Null::destruct()\n' + RESET)
    if path == WORLD:
        text = block(text, 'namespace fnv_00c982e0 {', 'namespace fnv_00c98370 {',
                     HEADER + ROUTER + primary('Null', 'destruct', 'C982E0'))
        return replace_models(text, '// FUN_00c98310 : MSVC',
                              '487ca359b98fcb4fa6d9ab567eea320f558347d4d92e7df53598628b5766ceb8',
                              entries('Null', [('C98310', 20), ('C98320', 8), ('C98330', 12), ('C98340', 16)]),
                              '#include <math.h>')
    return text


def border_delete(text):
    text = block(text, 'class BSAudio;\nnamespace fnv_00d0bb20 {', 'extern int DAT_010cd3c4;',
                 HEADER + 'namespace fnv_00d0bb20 {\n')
    text = edit(text, '    int m_vptr00;\n    int unk04;',
                '    int m_vptr00;\n    unsigned short size;\n    short references;')
    text = edit(text, '    void Destroy();\n};\n\nstatic inline void ResetBaseVptrs',
                '    void Destroy();\n    FUN_00d0bb20_cls* destroy(unsigned flags);\n};\n\nstatic inline void ResetBaseVptrs')
    text = block(text, 'static inline void ResetBaseVptrs', '// @fnv 0x00d0bb20', '''static_assert(offsetof(FUN_00d0bb20_cls, size) == 4);
static_assert(offsetof(FUN_00d0bb20_cls, m_entries) == 0x18);
static_assert(offsetof(FUN_00d0bb20_cls, m_pData) == 0x38);
static_assert(offsetof(FUN_00d0bb20_cls, m_uCapBits) == 0x40);

''')
    text = block(text, '    hkMemoryRouter* pAudioHolder =', '    m_vptr10 = (int)&DAT_010ccf7c;', '''    auto& heap = hkMemoryRouter_getInstance().heap();
    m_iArrayLength = 0;
    if (!(m_uCapBits & 0x80000000u))
        heap.bufFree(m_pData, (m_uCapBits & 0x3fffffffu) * 4);
    m_pData = nullptr;
    m_uCapBits = 0x80000000u;
''')
    return replace_models(text, '// hkpBroadPhaseBorder (the RTTI name',
                          '51ac5dd94aa21a691778b285c9ae6246d68414e79fc51eefae2e56ccb7ac66fe', '''
// D0BBF0 calls D0BB20 even if storage is retained.
namespace fnv_00d0bb20 {
FUN_00d0bb20_cls* FUN_00d0bb20_cls::destroy(unsigned flags)
{
    Destroy();
    if (flags & 1)
        hkMemoryRouter_getInstance().heap().blockFree(this, size);
    return this;
}
}
// D0BBC0 / D0BBD0 / D0BBE0
template struct FnvFilter::Entry<fnv_00d0bb20::FUN_00d0bb20_cls, 8>;
template struct FnvFilter::Entry<fnv_00d0bb20::FUN_00d0bb20_cls, 12>;
template struct FnvFilter::Entry<fnv_00d0bb20::FUN_00d0bb20_cls, 16>;
''')


def listener_bodies(text):
    text = block(text, 'struct FUN_00c905b0_class {', 'extern int DAT_010e7874;',
                 '#include "hkReferencedObject.h"\n')
    text = block(text, 'struct FUN_00e46b80_class {', 'struct FUN_00e46e80 {', '''
// E46B80: release the attached reference with the derived tables
// still active, then restore the listener and filter interfaces.
void FnvFilter::Constrained::destruct()
{
    primary = &DAT_010e7874;
    collidable = &DAT_010e7868;
    collection = &DAT_010e7854;
    rayCollection = &DAT_010e7848;
    ray = &DAT_010e783c;
    listener = &DAT_010e781c;
    if (reference)
        reference->removeReference();
    listener = &DAT_010cb1e4;
    ray = &DAT_010c3b8c;
    rayCollection = &DAT_010c3bac;
    collection = &DAT_010c3b98;
    collidable = &DAT_010c3b80;
    primary = &DAT_0102e388;
}

''')
    text = block(text, 'struct AllocationHeap {', 'struct CBase0 {', HEADER + ROUTER + '''
static_assert(sizeof(hkArrayBase<hkpEntity*>) == 12);
static_assert(offsetof(hkpEntity, m_extendedListeners) == 0x214);
''')
    text = edit(text, 'm_kActorEntries.m_data[i]->removeEntityListener(this);',
                'm_kActorEntries.m_data[i]->removeEntityListener_00c9c670(static_cast<hkpEntityListener*>(this));')
    return edit(text, '    HkArray_ClearAndRelease(m_kActorEntries);\n}', '''    auto& heap = FnvFilter::hkMemoryRouter_getInstance()->heap();
    const unsigned cap = m_kActorEntries.m_iCapacityState;
    m_kActorEntries.m_iElementCount = 0;
    if (!(cap & 0x80000000u))
        heap.bufFree(m_kActorEntries.m_data, (cap & 0x3fffffffu) * 4);
    m_kActorEntries.m_data = nullptr;
    m_kActorEntries.m_iCapacityState = 0x80000000u;
}

static_assert(sizeof(FUN_00e46900) == 0x40);
static_assert(offsetof(FUN_00e46900, m_kActorEntries) == 0x34);
void FnvFilter::Disabled::destruct()
{
    auto* owner = reinterpret_cast<FUN_00e46900*>(this);
    owner->FUN_00e46900::~FUN_00e46900();
}''')
