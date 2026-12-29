"""PC BSSimpleArray lifetime paths for follower distances, recipes and idle forms."""
from x86_curve_owners import definition
from x86_doors import edit

FOLLOWER = 'src/staging/blk_00640000_od.cpp'
CTX = FOLLOWER[:-4] + '_ctx_variant.cpp'
RECIPE = 'src/staging/blk_00720000_od.cpp'
IDLE = 'src/staging/blk_00900000_od.cpp'
HIGH = 'src/fallout/ai/highprocess.cpp'
SIMPLE = 'src/unmapped/bssimplearray.cpp'


def trivial_arrays(text, path):
    if path == 'src/bsshader/shadowscenelight.cpp':
        # The 00479110/40 owner also emits the deleting destructor.
        # Keep the separate inlined kProcessedNodes release at 00B9F2B7.
        ctor = 'template <class T, unsigned int Growth> inline BSSimpleArray<T, Growth>::BSSimpleArray()'
        text = edit(text, ctor, '''template <> BSSimpleArray<NiNode*>::BSSimpleArray();
template <> BSSimpleArray<NiNode*>::~BSSimpleArray();
''' + ctor)
        return edit(text, definition(text, 'template <> inline BSSimpleArray<NiNode*>::~BSSimpleArray()'), '')
    if path == 'src/staging/blk_00460000_od.cpp':
        return edit(text, '// @fnv 0x00479110', '''#include "fnv_win32_node_array.inl"
// @fnv 0x00479110''')
    if path == SIMPLE:
        text = '#include "fnv_win32_reference_arrays.inl"\n' + text
        # All 58 global Clear relocations have matching 8454F0 calls.
        # 72BA80 merely iterates trivial elements. 6A8500 calls slot 2
        # on the current table (which can differ between array types).
        text = '#include "fnv_win32_trivial_array.h"\n' + text
        text = edit(text, definition(text, 'struct FUN_008454f0\n'),
                    'struct FUN_008454f0 : FnvArray::Storage { void Clear(bool); }')
        text = edit(text, definition(text, 'void FUN_008454f0::Clear('),
                    '''void FUN_008454f0::Clear(bool freeStorage)
{
    FnvArray::Storage::Clear(freeStorage);
}''')
        return edit(text, 'struct GlobalObject_00869f00\n{\n    void Clear(bool);\n};',
                    '''struct GlobalObject_00869f00 : FnvArray::Storage
{
    void Clear(bool);
    void ResetPointer();
    void InitFromGlobal();
    void InitFromGlobal_fnv_00905910();
};
void GlobalObject_00869f00::Clear(bool freeStorage)
{
    FnvArray::Storage::Clear(freeStorage);
}''')
    if path not in (FOLLOWER, CTX, RECIPE, IDLE, HIGH):
        return text
    text = '#include "fnv_win32_trivial_array.h"\n' + text
    if path == HIGH:
        text = edit(text, 'struct Y0042f7d0\n{\n    void* vt;\n    void FUN_0042fcb0(int, int);',
                    'struct Y0042f7d0 : FnvArray::Array<FnvArray::Idle>\n{')
        return edit(text, '    vt = &DAT_010159d4;\n    FUN_0042fcb0(a, a);',
                    '    InitializeArray(unsigned(a));')

    # All three destructors call 8454F0(true), not 869F00. Keep the
    # mapped entry points, giving them one identical class declaration.
    decl = definition(text, 'struct GlobalObject_00869f00\n')
    text = edit(text, decl, '''struct GlobalObject_00869f00 : FnvArray::Storage
{
    void Clear(bool);
    void ResetPointer();
    void InitFromGlobal();
    void InitFromGlobal_fnv_00905910();
}''')
    if path != CTX:
        text = edit(text, definition(text, 'void GlobalObject_00869f00::Clear('), '')
    if path in (FOLLOWER, CTX):
        text = edit(text, 'struct FUN_006442b0_class\n{\n    void* vftable;',
                    'struct FUN_006442b0_class : FnvArray::Array<FnvArray::Follower>\n{')
        text = edit(text, definition(text, 'struct FUN_006443d0 : GlobalObject_00869f00'), '''struct FUN_006443d0
{
    void* Destroy(unsigned flags);
}''')
        if path == CTX:
            return text
        text = edit(text, '''    vftable = &DAT_0104f3e8;
    ((Helper_00644400*)this)->BSSimpleArray_NavMeshTriangle_1024_InitialSetup(aiValue, aiValue);''',
                    '    InitializeArray(unsigned(aiValue));')
        text = edit(text, '    p = &DAT_0104f3e8;\n    Clear(true);',
                    '    methods = FnvArray::Array<FnvArray::Follower>::Table();\n    Clear(true);')
        return edit(text, 'FUN_006443d0::~FUN_006443d0()\n{}', '''void* FUN_006443d0::Destroy(unsigned flags)
{
    reinterpret_cast<GlobalObject_00869f00*>(this)->ResetPointer();
    if (flags & 1) FormHeapFreeAndLog_00401030(this);
    return this;
}''')
    if path == RECIPE:
        text = edit(text, 'struct StandIn\n{\n    void* vtable;',
                    'struct StandIn : FnvArray::Array<FnvArray::Recipe>\n{')
        text = edit(text, '''    vtable = &DAT_01070660;
    reinterpret_cast<AX*>(this)->BSSimpleArray_float_1024_InitialSetup(0, 0);''',
                    '    InitializeArray(0);')
        text = edit(text, '    p = &DAT_01070660;\n    Clear(true);',
                    '    methods = FnvArray::Array<FnvArray::Recipe>::Table();\n    Clear(true);')
        return edit(text, '''    this->GlobalObject_0072ce30::~GlobalObject_0072ce30();
    if (flags & 1)
        operator delete(this);''', '''    reinterpret_cast<GlobalObject_00869f00*>(this)->InitFromGlobal();
    if (flags & 1)
        FormHeapFreeAndLog_00401030(this);''')

    text = edit(text, '#define InitFromGlobal InitFromGlobal_fnv_00905910\n', '')
    text = edit(text, 'void GlobalObject_00869f00::InitFromGlobal()',
                'void GlobalObject_00869f00::InitFromGlobal_fnv_00905910()')
    text = edit(text, '    m_p = &DAT_010159d4;\n    Clear(true);',
                '    methods = FnvArray::Array<FnvArray::Idle>::Table();\n    Clear(true);')
    return edit(text, '''    ((GlobalObject_00869f00*)this)->InitFromGlobal();
    if (flags & 1)
        operator delete(this);''', '''    reinterpret_cast<GlobalObject_00869f00*>(this)->InitFromGlobal_fnv_00905910();
    if (flags & 1)
        FormHeapFreeAndLog_00401030(this);''')
