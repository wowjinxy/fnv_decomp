"""Win32 screen effects: restore the two independent node/camera/texture sets."""
from x86_doors import block, edit
from x86_media_access import GLOBALS, GLOBAL_HEADER
from x86_menu_roots import MAIN, SCENE, GETTERS, DESTROY

CUSTOM = 'src/fallout_shared/screencustomsplatter.cpp'
NORMAL = 'src/fallout_shared/screensplatter.cpp'
HEADER = '#include "fnv_win32_splatter.h"\n'


def splatter_view(text, path):
    """Keep PC view setup shared, but give each effect its own state."""
    text = edit(text, 'extern NiPoint3 DAT_011a9478;',
                '#include "fnv_win32_scene_basis.h"\n#include "fnv_win32_splatter_view.h"')
    text = edit(text, '0.0f, 0.0f, DAT_01022960)', '0.0f, 0.0f, FnvSplatter::CameraDepth)')
    text = edit(text, 'AimAt(NiPoint3::ZERO, DAT_011a9478)', 'AimAt(NiPoint3::ZERO, FnvBasis::UnitY())')
    if path == CUSTOM:
        # BSS: node count, fade mode, fade time, extra-data name.
        text = edit(text, 'extern unsigned int DAT_011c77dc;', 'unsigned int DAT_011c77dc;')
        text = edit(text, 'extern unsigned char DAT_011c77e9;', 'unsigned char DAT_011c77e9;')
        text = edit(text, 'extern float DAT_011c77ec;', 'float DAT_011c77ec;')
        text = edit(text, 'extern NiFixedString* DAT_011c77e4;', 'NiFixedString* DAT_011c77e4;')
        text = edit(text, 'extern float DAT_01022960, DAT_01016248, DAT_0102295c, DAT_01022958, g_fDebrisRangeX, g_fDebrisRangeY;',
                    'float g_fDebrisRangeX = 0.5f, g_fDebrisRangeY = 0.5f; // 01189500, 01189504')
        text = edit(text, 'extern double DAT_01011598, DAT_01011588;\n', '')
        text = edit(text, '(float)renderer->GetRenderTargetWidth() / (float)renderer->GetRenderTargetHeight()',
                    'FnvSplatter::Aspect(renderer)')
        return block(text, '        frustum.Init(false);', '        DAT_011c781c->UpdateViewFrustum',
                     '        FnvSplatter::InitFrustum(frustum, fAspect);\n')

    text = edit(text, 'extern unsigned int DAT_011c7828;\n', '', 2)
    text = edit(text, 'extern NiFixedString* DAT_011c7830;', 'NiFixedString* DAT_011c7830;')
    text = block(text, 'struct ScreenSplatterFrustum : NiFrustum', 'struct ScreenSplatterRawData', '')
    text = block(text, 'struct ScreenSplatterRawFrustum', 'struct ScreenSplatterInitLocals', '')
    text = edit(text, 'ScreenSplatterRawFrustum frustum;', 'NiFrustum frustum;')
    text = block(text, 'extern char DAT_01022ab8;', 'extern float xScaleY;', 'unsigned int DAT_011c7828;\n')
    text = edit(text, 'extern float xScaleY;', 'float xScaleX = 0.5f, xScaleY = 0.5f; // 01189550, 01189554')
    text = edit(text, '&DAT_01022ab8, 181', r'"D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\ScreenSplatter.cpp", 181')
    text = block(text, '        initLocals.aspect = ', '        DAT_011c7840 = new NiCamera',
                 '        initLocals.aspect = FnvSplatter::Aspect(initLocals.renderer);\n')
    return block(text, '        reinterpret_cast<ScreenSplatterFrustum*>', '        NiUpdateData secondData',
                 '        FnvSplatter::InitFrustum(initLocals.frustum, initLocals.aspect);\n'
                 '        DAT_011c7840->UpdateViewFrustum(initLocals.frustum);\n')


def splatter(text, path):
    if path in (GLOBALS, GLOBAL_HEADER):
        for key in ('011c77f4', '011c784c'):
            if path == GLOBALS:
                text = edit(text, f'GlobalObject_0045cf30 g_{key}(g_{key}_arg0, 1);\n', '')
            else:
                text = edit(text, f'extern const char g_{key}_arg0[];\n', '')
                text = edit(text, f'extern GlobalObject_0045cf30 g_{key};\n', '')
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
        text = edit(text, 'extern SettingT<INISettingCollection> DAT_011c77f4;', '#include "fnv_setting_globals.h"')
        text = edit(text, 'DAT_011c77f4.Bool()[0]', '*reinterpret_cast<const unsigned char*>(::g_011c77f4.Bool())')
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
        return splatter_view(text, path)
    if path == NORMAL:
        text = edit(text, 'extern Setting DAT_011c784c;', '#include "fnv_setting_globals.h"')
        text = edit(text, '*reinterpret_cast<unsigned char*>(DAT_011c784c.FUN_00408d60())',
                    '*reinterpret_cast<const unsigned char*>(::g_011c784c.Bool())')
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
        return splatter_view(text, path)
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
