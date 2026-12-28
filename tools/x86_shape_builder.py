"""One native owner for the four Win32 shape-builder call sequences."""
from x86_doors import block, edit
from x86_phantom_world import PHANTOM
from x86_viewer_motion import VARIANT

STAGING = 'src/staging/blk_00dc0000_o2.cpp'
DEBUG = 'src/staging/blk_00de0000_o2.cpp'
SWEPT = PHANTOM.replace('phantomdisplayviewer', 'swepttransformdisplayviewer_gs_ehsc_nogs_noehsc_variant')
ENTRY = 'src/havok/physics/utilities/visualdebugger/viewer/hkpshapedisplaybuilder_gs_nogs_variant.cpp'
SHAPES = ENTRY.replace('_gs_nogs_variant', '_gs_ehsc_nogs_noehsc_variant_rtm_variant')
HEADER = '#include "fnv_win32_shape_builder.h"\n'
ENV = 'hkpShapeDisplayBuilder_hkpShapeDisplayBuilderEnvironment_hkpShapeDisplayBuilderEnvironment'

INIT = '''
#include <new>

FUN_00de10b0_cls::FUN_00de10b0_cls(const FUN_00ddfb70_cls& env)
    : environment(env), current(nullptr) {}

// @fnv 0x00ddfb80
FUN_00ddfb80_s* __fastcall hkpShapeDisplayBuilder_hkpShapeDisplayBuilder(
    FUN_00ddfb80_s* self, int, const void* src) {
    ::new (&self->builder) FnvPhysics::ShapeBuilder(*static_cast<const FUN_00ddfb70_cls*>(src));
    return self;
}

'''

DELETE = '''
#include <cstring>
// @fnv 0x00de10b0
FUN_00de10b0_cls::~FUN_00de10b0_cls() = default;
void FUN_00de10b0_cls::operator delete(void* storage) noexcept {
    unsigned short bytes;
    std::memcpy(&bytes, static_cast<char*>(storage) + 4, sizeof(bytes));
    hkMemoryRouter::getInstance().heap().blockFree(storage, bytes);
}

'''

BUILD = '''
void FnvPhysics::buildGeometry(const void* shape, void* out) {
    FUN_00ddfb70_cls env;
    env.hkpShapeDisplayBuilder_hkpShapeDisplayBuilderEnvironment_hkpShapeDisplayBuilderEnvironment();
    FUN_00ddfb80_s storage;
    auto* memory = hkpShapeDisplayBuilder_hkpShapeDisplayBuilder(&storage, 0, &env);
    auto* builder = &memory->builder;
    reinterpret_cast<Node*>(builder)->hkpShapeDisplayBuilder_buildDisplayGeometries(
        const_cast<void*>(shape), static_cast<XfResult*>(out));
    builder->~ShapeBuilder();
}
'''


def shape_builder(text, path):
    if path == STAGING:
        text = block(text, 'struct FUN_00ddfb70_cls\n', '// @fnv 0x00ddfb70', HEADER)
        text = block(text, 'extern int DAT_010d8094;', '// FUN_00dc1660:', INIT)
        return block(text, 'struct FUN_00ddfbb0_cls\n', '// @fnv 0x00ddfbb0', '')
    if path == DEBUG:
        text = block(text, 'struct FUN_00de10b0_cls\n', 'namespace fnv_00dfed30 {', DELETE)
        text = block(text, 'struct S00de0fe0_Obj10\n', 'struct S00de0fe0_C983Obj\n', '')
        text = block(text, '// src: HAVOK_LIB 0x00ddfb70\n', '// Fills a local pointer array', '')
        text = edit(text, '    void __thiscall ' + ENV + '();\n', '')
        text = block(text, '    S00de0fe0_Local local;', '    ((S00de0fe0_C983Obj*)', '''
    S00de0fe0_Arr array{nullptr, 0, int(0x80000000u)};
    static_assert(sizeof(array) == 12);
    FnvPhysics::buildGeometry(reinterpret_cast<void*>(arg1), &array);

''')
        return HEADER + text.replace('local.arr.', 'array.').replace('(int*)&local.arr,', '(int*)&array,')
    if path == SHAPES:
        return block(text, 'struct Node\n', '// @fnv 0x00ddfd10', '''
#include "fnv_win32_shape_dispatch.h"
static_assert(sizeof(Array<Display*>) == sizeof(XfResult));
static_assert(offsetof(Array<Display*>, size) == 4 && offsetof(Array<Display*>, capacity) == 8);
''')
    if path == ENTRY:
        text = block(text, 'struct XfResult\n', '// @fnv 0x00de0f90', '''
#include <new>
#include <cstring>
#include "fnv_win32_shape_dispatch.h"
''')
        text = edit(text, '    resetX();\n    displayGeometries->m_04 = 0;\n    applyX(shape, &t, displayGeometries);',
                    '''    reinterpret_cast<FUN_00ddfbb0_cls*>(this)->ClearField10();
    displayGeometries->count = 0;
    alignas(16) Transform identity;
    std::memcpy(&identity, &t, sizeof(identity));
    hkpShapeDisplayBuilder_buildShapeDisplay(static_cast<const BaseShape*>(shape), identity,
                                            *reinterpret_cast<Array<Display*>*>(displayGeometries));''')
        return text + BUILD
    if path == VARIANT:
        text = block(text, 'struct S65_Val\n', 'struct S65_Elem\n', '')
        text = block(text, 'struct S65_Work\n', 'union S65_V4\n', '')
        return HEADER + block(text, '            S65_Val val;', '            for (int i = vec.count - 1;', '''
            static_assert(offsetof(S65_Vec, count) == 4 && offsetof(S65_Vec, inlineBuf) == 12);
            FnvPhysics::buildGeometry(key, &vec);
''')
    if path == PHANTOM:
        text = block(text, 'struct Vw66530Obj\n', 'struct Vw66530Disp\n', '')
        text = edit(text, '    Vw66530Col col;\n    Vw66530Obj o;\n', '')
        return HEADER + block(text, '    o.' + ENV + '();', '    for (int i = entries.m_iElementCount - 1;', '''
    static_assert(sizeof(entries) == 12 && offsetof(decltype(entries), m_iElementCount) == 4);
    FnvPhysics::buildGeometry(reinterpret_cast<void*>(root), &entries);
''')
    if path == SWEPT:
        text = block(text, 'struct TmpA {', 'struct Reporter {', '')
        return HEADER + block(text, ' TmpA ta; ta.' + ENV + '();', '    for (int j = list.m_iElementCount - 1;', '''
    static_assert(sizeof(list) == 12 && offsetof(decltype(list), m_iElementCount) == 4);
    FnvPhysics::buildGeometry(reinterpret_cast<void*>(a->unk10), &list);
''')
    return text
