"""Wire the two owners of the end-of-step listener and the convex piece entry."""
from x86_doors import block, edit

ROOT = 'src/havok/physics/'
UTIL = ROOT + 'dynamics/collide/contactlistener/util/'
CALLBACK = UTIL + 'hkpcollisioncallbackutil.cpp'
STEP = UTIL + 'hkpendofstepcallbackutil.cpp'
WORLD = ROOT + 'dynamics/world/util/aabbtree/hkpaabbtreeworldmanager.cpp'
PIECE = ROOT + 'collide/shape/deprecated/convexpiecemesh/hkpconvexpieceshape.cpp'

FREE = '''        hkMemoryRouter* pHolder = hkMemoryRouter_getInstance();
        hkMemoryAllocator* pAllocator = reinterpret_cast<hkMemoryAllocator*>(pHolder->m_heap);
        pAllocator->blockFree(this, m_uSize);'''

LISTENER = '''
static_assert(sizeof(FUN_00d0b0d0) == 0x38);
static_assert(offsetof(FUN_00d0b0d0, m_kFirst) == 0x14);
static_assert(offsetof(FUN_00d0b0d0, m_kSecond) == 0x20);
static_assert(offsetof(FUN_00d0b0d0, m_kThird) == 0x2c);
void destroyStepListener(FUN_00d0b0d0* listener)
{
    listener->~FUN_00d0b0d0();
}
'''

COLLISION = '''static_assert(offsetof(FUN_00d0b1e0, unk04) == 4);
static_assert(offsetof(FUN_00d0b1e0, unk08) == 8 && offsetof(FUN_00d0b1e0, unk0c) == 12);
static_assert(sizeof(FUN_00d0b1e0) == 0x14);

// @fnv 0x00d0b1e0
FUN_00d0b1e0* FUN_00d0b1e0::Destroy(unsigned flags)
{
    fnv_00d0b0d0::destroyStepListener(reinterpret_cast<fnv_00d0b0d0::FUN_00d0b0d0*>(this + 1));
    unk0c = &DAT_010cb1c4;
    unk08 = &DAT_010cb1e4;
    unk00 = &DAT_0102e388;
    if (flags & 1)
        hkMemoryRouter::getInstance().heap().blockFree(this, unk04);
    return this;
}

'''


def secondary(name, address, owner, target, flags, offset):
    return f'''struct {name} {{ {owner}* Destroy({flags} flags); }};
// @fnv 0x{address}
{owner}* {name}::Destroy({flags} flags)
{{
    auto* base = reinterpret_cast<unsigned char*>(this) - {offset};
    return reinterpret_cast<{owner}*>(base)->{target}(flags);
}}

'''


def callback_entries(text, path):
    if path not in (PIECE, CALLBACK, STEP, WORLD):
        return text
    if path == PIECE:
        start = text.rindex('// sub ecx,0x14; jmp Destroy')
        if text[start:].count('// @fnv ') != 1 or '// @fnv 0x00e60c20' not in text[start:]:
            raise ValueError('Review convex piece secondary')
        text = text[:start] + '''static_assert(offsetof(FUN_00e60c30_cls, m_p14) == 0x14);
static_assert(offsetof(FUN_00e60c30_cls, m_uSize) == 4);
''' + secondary('ConvexPieceEntry', '00e60c20', 'FUN_00e60c30_cls', 'Destroy',
                'unsigned char', 'offsetof(FUN_00e60c30_cls, m_p14)')
        return edit(text, FREE, '        hkMemoryRouter::getInstance().heap().blockFree(this, m_uSize);')
    text = '#include "fnv_win32_step_listener.h"\n' + text
    if path == WORLD:
        end = '}  // namespace fnv_00d0b0d0'
        return edit(text, end, LISTENER + end)
    if path == CALLBACK:
        text = block(text, '    struct Base\n    {\n        void FUN_00d0b0d0();',
                     'extern int DAT_0102e388;', '    FUN_00d0b1e0* Destroy(unsigned flags);\n};\n')
        text = block(text, 'extern "C" void* __cdecl hkMemoryRouter_getInstance();',
                     'struct CallbackTarget\n', COLLISION)
        entries = secondary('CollisionListener8', '00d0b1c0', 'FUN_00d0b1e0', 'Destroy',
                            'unsigned', 'offsetof(FUN_00d0b1e0, unk08)')
        entries += secondary('CollisionListener12', '00d0b1d0', 'FUN_00d0b1e0', 'Destroy',
                             'unsigned', 'offsetof(FUN_00d0b1e0, unk0c)')
        return '#include "hkMemoryRouter.h"\n' + block(
            text, '// sub ecx,8; jmp target: MSVC adjustor', 'struct hkMemory\n', entries)
    text = edit(text, '    void FUN_00d0b0d0();', '')
    text = edit(text, '    FUN_00d0b0d0();', '''    const unsigned size = m_uSize;
    fnv_00d0b0d0::destroyStepListener(reinterpret_cast<fnv_00d0b0d0::FUN_00d0b0d0*>(this));''')
    text = edit(text, FREE, '        hkMemoryRouter::getInstance().heap().blockFree(this, size);')
    return block(text, '// sub ecx,8; jmp FUN_00d9ee20', 'struct NotifyProperties\n',
                 '''static_assert(sizeof(fnv_00d9ee20::FUN_00d9ee20_cls) == 8);
static_assert(offsetof(fnv_00d9ee20::FUN_00d9ee20_cls, m_uSize) == 4);
''' + secondary('StepListenerEntry', '00d9ee10', 'fnv_00d9ee20::FUN_00d9ee20_cls',
                'hkpEndOfStepCallbackUtil_Destroy', 'unsigned char', 'sizeof(fnv_00d9ee20::FUN_00d9ee20_cls)'))
