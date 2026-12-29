"""Use the live PC viewport for Win32 renderer setup and camera copies."""
from x86_doors import edit


PORT = 'FnvStartup::WorldDisplayPort'
FIELDS = ('m_fMinimumU', 'm_fMaximumU', 'm_fMinimumV', 'm_fMaximumV')
DATA = '''NiRect<float> FnvStartup::WorldDisplayPort{0.0f, 1.0f, 1.0f, 0.0f};
unsigned char DAT_011f948a;
'''
SETTER = '''
// PC 00712E60 copies the four values without modifying the frustum or LOD.
void NiCamera::FUN_00712e60(const NiRect<float>& port)
{
    m_kPort = port;
}
'''


def components(text, indices, *, raw=False):
    for i in indices:
        slot = f'DAT_{0x011ad840 + 4*i:08x}'
        decl = 'extern "C" char ' if raw else 'extern float '
        text = edit(text, decl + slot + ';\n', '')
        target = ('*(float*)&' if raw else '') + slot
        text = edit(text, target, PORT + '.' + FIELDS[i], 1 if i in (1, 2) else 2)
    return text


def viewport(text, path):
    if path == 'src/bsshader/bsshadermanager.cpp':
        text = DATA + text
    elif path == 'src/gamebryo2.2/corelibs/nimain/nicamera.cpp':
        return text + SETTER
    elif path == 'src/bsshader/tallgrassshader.cpp':
        text = edit(text, 'extern bool DAT_011f948b, DAT_011f948a, DAT_011f9421;',
                    'extern bool DAT_011f948b, DAT_011f9421;')
    elif path == 'src/bsshader/tileshader.cpp':
        text = edit(text, 'extern NiRectF_tileshader DAT_011ad840;\n', '')
        text = edit(text, 'NiRectF_tileshader vp = fnv_00bca980::DAT_011ad840;',
                    'const auto vp = ' + PORT + ';')
    elif path == 'src/fallout_shared/renderer.cpp':
        text = edit(text, 'extern NiColorA DAT_011ad840;\n', '')
        text = edit(text, 'DAT_011ad840 = NiColorA(0.0f, 1.0f, 1.0f - rf, rf);',
                    PORT + ' = {0.0f, 1.0f, 1.0f - rf, rf};')
        text = edit(text, 'extern unsigned char DAT_011f948a;\n', '')
        # PC 00FB97E0 copies the black RGBA default before the settings overwrite it.
        text = edit(text, 'extern NiColorA DAT_011f961c;',
                    'struct ShaderColor { float r, g, b, a; };\n'
                    'ShaderColor DAT_011f961c{0.0f, 0.0f, 0.0f, 1.0f};')
        text = edit(text, 'DAT_011f961c =\n        NiColorA(*::g_011c75f8.Float(), '
                    '*::g_011c77cc.Float(), *::g_011c73d0.Float(), 1.0f);',
                    'DAT_011f961c = {*::g_011c75f8.Float(), *::g_011c77cc.Float(), '
                    '*::g_011c73d0.Float(), 1.0f};')
    elif path == 'src/fallout/misc/main.cpp':
        # Both distinct local Rect types use PC 00414430, in argument order.
        text = edit(text, '    Rect(float, float, float, float);',
                    '    Rect(float l, float r, float t, float b) : left(l), right(r), top(t), bottom(b) {}', 2)
        text = edit(text, '    camera->m_kPort = FnvStartup::WorldViewport;',
                    '    camera->FUN_00712e60(' + PORT + ');')
        for decl, count in [('char', 1), ('int', 1), ('Rect', 2), ('R876', 1), ('NiColorA', 2)]:
            text = edit(text, f'extern {decl} DAT_011ad840;\n', '', count)
        # The first argument really is the world viewport, not a field of Service.
        text = edit(text, 'Main_WorldRootCamera()->FUN_00712e60(&DAT_011ad840);',
                    'FnvStartup::WorldScene()->GetCamera()->FUN_00712e60(' + PORT + ');', 2)
        text = edit(text, 'Main_WorldRootCamera()->FUN_00712e60(DAT_011ad840);',
                    'FnvStartup::WorldScene()->GetCamera()->FUN_00712e60(' + PORT + ');', 2)
        text = edit(text, 'Modelloader_GetReferencedThis()->FUN_00712e60(DAT_011ad840);',
                    'Modelloader_GetReferencedThis()->FUN_00712e60(FnvStartup::DisplayPortAs<Rect>());')
        text = edit(text, '        i->FUN_00712e60(&DAT_011ad840);',
                    '    {\n        auto port = FnvStartup::DisplayPortAs<R876>();\n'
                    '        i->FUN_00712e60(&port);\n    }')
        text = edit(text, 'FUN_00712e60(DAT_011ad840);',
                    'FUN_00712e60(FnvStartup::DisplayPortAs<NiColorA>());', 2)
    elif path == 'src/fallout/interface/interfacemanager.cpp':
        text = edit(text, 'extern NiRect<float> DAT_011ad840;\n', '')
        text = edit(text, '->SetPort(DAT_011ad840);', '->SetPort(' + PORT + ');', 2)
        text = edit(text, '->SetPort(&DAT_011ad840);', '->SetPort(&' + PORT + '.m_fMinimumU);')
        text = components(text, range(4))
    elif path == 'src/fallout/interface/menus/hudmainmenu.cpp':
        text = edit(text, '    CamRect(float al, float ar, float at, float ab);',
                    '    CamRect(float al, float ar, float at, float ab) : l(al), r(ar), t(at), b(ab) {}')
        text = edit(text, 'extern CamRect g_011ad840;\n', '')
        text = edit(text, 'port2 = g_011ad840;', 'port2 = FnvStartup::DisplayPortAs<CamRect>();')
    elif path in ('src/fallout/interface/menus/lovetestermenu.cpp', 'src/staging/blk_007c0000_od.cpp'):
        text = edit(text, 'extern NiColorA DAT_011ad840;\n', '')
        text = edit(text, ' = DAT_011ad840;', ' = FnvStartup::DisplayPortAs<NiColorA>();')
        if path.endswith('/lovetestermenu.cpp'):
            text = components(text, (2, 3))
    elif path == 'src/fallout/interface/menus/specialbookmenu.cpp':
        text = components(text, (2, 3))
    elif path == 'src/staging/blk_00ec0000_od.cpp':
        text = components(text, range(4), raw=True)
    elif path == 'src/staging/blk_00c00000_o2.cpp':
        # 00C03E8E and 00C03F20 select the argument to slot 190. The
        # distinct clear-color slots at AC and B0 still take RenderColor.
        text = edit(text, 'extern RenderColor DAT_011ad840;\n', '')
        text = edit(text, '    virtual void ApplyColor(const RenderColor*);',
                    '    virtual void ApplyViewport(const NiRect<float>*);')
        text = edit(text, '    RenderColor color;\n};\nextern RenderManager*',
                    '    NiRect<float> viewport;\n};\n'
                    'static_assert(offsetof(RenderManager, viewport) == 0x308);\nextern RenderManager*')
        text = edit(text, 'RenderColor* color = texture.m_pObject == DAT_011f91ac->texture ? &DAT_011f91ac->color : 0;',
                    'auto* port = texture.m_pObject == DAT_011f91ac->texture ? &DAT_011f91ac->viewport : nullptr;')
        text = edit(text, 'color = &DAT_011ad840;', 'port = &' + PORT + ';')
        text = edit(text, 'DAT_011f4748->ApplyColor(color);', 'DAT_011f4748->ApplyViewport(port);')
    elif path == 'src/staging/blk_00940000_od.cpp':
        text = edit(text, 'extern int DAT_011ad840;\n', '')
        text = edit(text, 'Main_GetWorldSceneGraph(&DAT_011ad840)->FUN_006629f0()->FUN_00712e60();',
                    'FnvStartup::WorldScene()->GetCamera()->FUN_00712e60(' + PORT + ');')
        text = '#include "fnv_startup_scene.h"\n#include "SceneGraph.h"\n#include "NiCamera.h"\n' + text
    else:
        return text
    return '#include "fnv_win32_viewport.h"\n' + text
