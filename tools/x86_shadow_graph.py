"""PC shadow graph detachment and shared four-byte array moves."""
from x86_doors import block, edit
from x86_shadow_queue import SHADER

HINGE = 'src/havok/physics/dynamics/constraint/bilateral/limitedhinge/hkplimitedhingeconstraintdata.cpp'
MOVE = 'BSSimpleArray_ShadowSceneLight_1024_MoveItems'
REMOVE = 'BSSimpleArray_ShadowSceneLight_1024_Remove'
DECL = f'void __fastcall {MOVE}(void*, int, unsigned*, unsigned*, unsigned);\n'


def shadow_graph(text, path):
    if path == HINGE:
        text = block(text, 'struct FUN_00b5aea0_self\n', 'struct FUN_00cb9ce0_cls\n', DECL)
        return block(text, f'reinterpret_cast<FUN_00b5aea0_self*>(this)->{MOVE}(',
                     '            v2(m_004);', f'''{MOVE}(this, 0, reinterpret_cast<unsigned*>(r),
                reinterpret_cast<unsigned*>(m_004), b);
''')
    if path != SHADER:
        return text
    text = edit(text, f'''struct ArrOps
{{
    void {MOVE}(unsigned* dst, unsigned* src, unsigned n);
}};
''', DECL)
    text = edit(text, f'((ArrOps*)self)->{MOVE}(', f'{MOVE}(self, 0, ', 3)
    text = edit(text, f'    void {MOVE}(int* dst, int* src, unsigned int n);\n', '')
    text = edit(text, f'{MOVE}(data + start, data + (count - m), m);',
                f'{MOVE}(this, 0, reinterpret_cast<unsigned*>(data + start),\n'
                '        reinterpret_cast<unsigned*>(data + (count - m)), m);')
    text = edit(text, 'void* __cdecl FUN_00ec7230(void*, const void*, unsigned int);\n', '')
    text = edit(text, 'FUN_00ec7230(&dst[i], &src[i], 4);', 'std::memmove(&dst[i], &src[i], 4);', 2)
    text = edit(text, f'''struct ArrOps
{{
    void {MOVE}(unsigned*, unsigned*, unsigned);
}};
''', '')
    # The PC calls B5ADE0 for room links and inlines it for portal links.
    # Both paths use slots +4/+8 and even pass count-1 on the shrink path.
    text = block(text, 'struct LocalArray\n', 'template <class T> struct LocalLink', '''struct LocalArray : FUN_00b5ade0_arr
{
    void clear()
    {
        if (data)
        {
            Free(data);
            data = nullptr;
            capacity = count = 0;
        }
    }
    unsigned find(void* p)
    {
        for (unsigned i = 0; i < count; ++i)
            if (data && data[i] == reinterpret_cast<unsigned>(p))
                return i;
        return ~0u;
    }
};
''')
    text = edit(text, f'obj->geometryLinks.{REMOVE}(index, true);',
                f'::{REMOVE}(&obj->geometryLinks, 0, index, true);')
    text = edit(text, 'links->remove(index);', f'::{REMOVE}(links, 0, index, true);')
    marker = '// When the context changes, clears five lists'
    text = edit(text, marker, '''static_assert(sizeof(LocalArray) == 0x10 && offsetof(LocalArray, data) == 4);
static_assert(offsetof(LocalObject, geometryLinks) == 0x210 && offsetof(LocalObject, lightLinks) == 0x220);
static_assert(offsetof(LocalLightData, objects) == 0xb0 && offsetof(LocalLight, data) == 0x104);
static_assert(offsetof(LocalGeometry, lights) == 0xb4 && offsetof(LocalGeometry, objects) == 0xdc);
static_assert(offsetof(LocalContext, geometries) == 0x20);

''' + marker)
    return '#include <cstring>\n#include <cstddef>\n' + text
