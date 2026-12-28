"""Win32 screen effects: restore the two independent node/camera/texture sets."""
from x86_doors import block, edit
from x86_media_access import GLOBALS, GLOBAL_HEADER
from x86_menu_roots import MAIN, SCENE, GETTERS, DESTROY

CUSTOM = 'src/fallout_shared/screencustomsplatter.cpp'
NORMAL = 'src/fallout_shared/screensplatter.cpp'
HEADER = '#include "fnv_win32_splatter.h"\n'


def splatter(text, path):
    if path in (GLOBALS, GLOBAL_HEADER):
        for address, target in [('011c7810', 'NiNode'), ('011c781c', 'NiCamera'),
                                ('011c786c', 'NiNode'), ('011c7840', 'NiCamera')]:
            if path == GLOBALS:
                text = edit(text, f'GlobalObject_00633c90 g_{address}(0);',
                            f'NiPointer<{target}> DAT_{address}(0);')
            else:
                text = edit(text, f'extern GlobalObject_00633c90 g_{address};\n', '')
        if path == GLOBAL_HEADER:
            return HEADER + text
        for start, slot, next_init in (('00f416c0', '011c7804', '00f416f0'),
                                       ('00f41820', '011c7860', '00f41850')):
            marker = f'// @fnv 0x{next_init}'
            text = edit(text, marker, f'// @fnv 0x{start}\nNiPointer<NiTexture> DAT_{slot}[3];\n' + marker)
        return text
    if path == SCENE:
        return text + '''
#include "NiTexture.h"
#include "fnv_win32_splatter.inl"
template NiPointer<NiCamera>::NiPointer(NiCamera*);
template NiPointer<NiTexture>::NiPointer();
'''
    if path == DESTROY:
        text = block(text, 'struct GlobalObject_004aff00\n', 'struct FUN_004dfe80_Class', '')
        text = block(text, 'extern char DAT_011c77e8;', 'void* __cdecl operator new(size_t uiSize);', '')
        return edit(text, 'extern NiPointer<NiTexture> DAT_011c7804[];', HEADER)
    if path == CUSTOM:
        text = block(text, '// These allocations use the original sized exception-cleanup entry point.',
                     'extern unsigned int DAT_011c77dc;', HEADER)
        text = edit(text, 'extern unsigned char DAT_011c77e8, DAT_011c77e9;', 'extern unsigned char DAT_011c77e9;')
        for decl in ('NiNode> DAT_011c7810', 'NiNode> DAT_011c781c',
                     'NiTexture> DAT_011c7804, DAT_011c7808, DAT_011c780c'):
            text = edit(text, 'extern NiPointer<' + decl + ';\n', '')
        text = edit(text, 'reinterpret_cast<NiPointer<NiAVObject>&>(DAT_011c7810) = new SplatterNode(0);',
                    'DAT_011c7810 = new NiNode(0);')
        text = edit(text, 'reinterpret_cast<NiPointer<NiAVObject>&>(DAT_011c781c)', 'DAT_011c781c')
        text = edit(text, 'reinterpret_cast<NiCamera*>(DAT_011c781c.operator->())', 'DAT_011c781c', 2)
        # Both PC calls target 00440460 on NiAVObject. NiCamera declares
        # an unrelated hiding overload in the water reconstruction.
        text = edit(text, 'DAT_011c781c->NiAVObject_SetTranslate(',
                    'DAT_011c781c->NiAVObject::NiAVObject_SetTranslate(')
        for index, address in enumerate(('011c7804', '011c7808', '011c780c')):
            text = edit(text, '&DAT_' + address + ',', f'&DAT_011c7804[{index}],', 2)
        return text
    if path == NORMAL:
        text = block(text, '// @fnv 0x004e0800', 'void __cdecl CallWithParam(int);', '')
        text = edit(text, 'extern unsigned char DAT_011c7834;', HEADER)
        for decl in ('NiAVObject> DAT_011c786c', 'NiAVObject> DAT_011c7840', 'NiTexture> DAT_011c7860',
                     'NiTexture> DAT_011c7864', 'NiTexture> DAT_011c7868'):
            text = edit(text, 'extern NiPointer<' + decl + ';\n', '')
        text = edit(text, 'reinterpret_cast<NiAVObject*>(new NiCamera())', 'new NiCamera()')
        text = edit(text, 'reinterpret_cast<NiAVObject*>(new NiSortAdjustNode(0))', 'new NiNode(0)')
        for cast, count in [('NiCamera', 2), ('NiNode', 2), ('NiAVObject', 1)]:
            text = edit(text, f'reinterpret_cast<{cast}*>(DAT_011c7840.operator->())', 'DAT_011c7840', count)
        text = edit(text, 'DAT_011c7840->NiAVObject_SetTranslate(',
                    'DAT_011c7840->NiAVObject::NiAVObject_SetTranslate(')
        for index, address in enumerate(('011c7860', '011c7864', '011c7868')):
            text = edit(text, '&DAT_' + address + ',', f'&DAT_011c7860[{index}],')
        return text
    if path == MAIN:
        text = block(text, 'struct GO871\n', '// Returns false if g_011c7810', HEADER)
        for address, function, result, slot in (
                ('00874690', 'ScreenSplatter_GetCamera', 'NiCamera', '011c7840'),
                ('008746b0', 'ScreenCustomSplatter_GetCamera', 'NiCamera', '011c781c'),
                ('008746a0', 'ScreenCustomSplatter_GetCurrentRoot', 'NiNode', '011c7810')):
            ns = 'namespace fnv_' + address
            text = block(text, ns + ' {', '}  // ' + ns,
                         f'{ns} {{\n// @fnv 0x{address}\n{result}* {function}() {{ return DAT_{slot}; }}\n')
        return edit(text, 'g_011c7810', 'DAT_011c7810', 3)
    if path == GETTERS:
        text = block(text, 'namespace fnv_005bac20 {', '}  // namespace fnv_005bac20', HEADER + '''
namespace fnv_005bac20 {
// @fnv 0x005bac20
bool __cdecl ScreenSplatter_IsActiveSplatter()
{
    return DAT_011c786c && DAT_011c786c->NiNode_GetChildCount() > 0;
}
''')
        return block(text, 'namespace fnv_005bac50 {', '}  // namespace fnv_005bac50', '''namespace fnv_005bac50 {
// @fnv 0x005bac50
NiNode* ScreenSplatter_GetRoot() { return DAT_011c786c; }
''')
    return text
