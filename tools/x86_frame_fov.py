"""Win32 world FOV: camera and shader reads at the end of Main::OnIdle."""
from x86_doors import edit
from x86_process_phases import FRAME

INTERFACE = 'src/fallout/interface/interfacemanager.cpp'
SHADER = 'src/bsshader/bsshadermanager.cpp'
GETTER = 'float __fastcall PlayerCharacter_GetWorldFOV(PlayerCharacter*'


def frame_fov(s, path):
    if path == 'include/PlayerCharacter.h':
        return edit(s, '    unsigned int layoutPadding650[12];', '''    unsigned int layoutPadding650[8];
    float worldFOV;                                       // 00710AB0: +670
    unsigned int layoutPadding674[3];''')
    if path == INTERFACE:
        s = edit(s, '// @fnv 0x00710ab0',
                 'static_assert(offsetof(PlayerCharacter, worldFOV) == 0x670);\n'
                 'static_assert(offsetof(PlayerCharacter, m_ucValueAt680) == 0x680);\n'
                 '// @fnv 0x00710ab0')
        return edit(s, 'return *(float*)((char*)_this + 0x670);', 'return _this->worldFOV;')
    if path == SHADER:
        # PC double constants are widened floats, not exact pi/180 and pi*75/360.
        return edit(s, 'extern const double DAT_01023128, DAT_010ad6d8;\nextern float DAT_011adcc8;',
                    '''extern const double DAT_01023128 = 0.01745329238474369;
extern const double DAT_010ad6d8 = 0.6544984579086304;
float DAT_011adcc8 = 1.0f; // shader and particle FOV scale''')
    if path != FRAME:
        return s
    # 00872B5B and 00872B76 also load 011DEA3C and call 00710AB0.
    s = edit(s, 'float __fastcall PlayerCharacter_GetWorldFOV(PlayerCharacter* p);\n', '')
    s = edit(s, 'PlayerCharacter_GetWorldFOV(g_thePlayer)', '::PlayerCharacter_GetWorldFOV(::_g_thePlayer)', 2)
    start = s.index('namespace FrameUpdate {')
    end = s.index('namespace fnv_008707c0 {', start)
    frame = s[start:end]
    # SceneGraph's PC table at 01083B5C has C52590 at +104h.
    # Keep the unrelated Service slots in their original positions.
    frame = edit(frame, '    virtual void Advance(float);', '    virtual void v104();')
    frame = edit(frame, '    Service* Modelloader_GetReferencedThis();\n', '')
    frame = edit(frame, 'extern Service DAT_011deb7c;\n', '')
    frame = edit(frame, 'DAT_011deb7c.Modelloader_GetReferencedThis()->Advance(::g_timeGlobal.fDelta);',
                 'FnvStartup::WorldScene()->SetViewDistanceBasedOnFrameRate(::g_timeGlobal.fDelta);')
    for decl in ('    int FUN_0044ddc0();', '    float PlayerCharacter_GetWorldFOV();',
                 '    void SceneGraph_SetCameraFOV(float, int, int, bool);', '    void* FUN_006629f0();',
                 'Service* __cdecl Main_GetWorldSceneGraph();', 'void __cdecl FUN_00b54000(float);',
                 'extern Service DAT_011f2250;'):
        frame = edit(frame, decl + '\n', '')
    frame = edit(frame, '''    if (DAT_011f2250.FUN_0044ddc0() != 4)
        Main_GetWorldSceneGraph()->SceneGraph_SetCameraFOV(DAT_011dea3c->PlayerCharacter_GetWorldFOV(), 0, 0, true);
    FUN_00b54000(DAT_011dea3c->PlayerCharacter_GetWorldFOV());
    void* sceneB = DAT_011deb7c.Modelloader_GetReferencedThis()->FUN_006629f0();''',
                 '''    if (::DAT_011f2250.eMode != 4)
        FnvStartup::WorldScene()->SetCameraFOV(::PlayerCharacter_GetWorldFOV(::_g_thePlayer), false, nullptr, true);
    BSShaderManager::SetFOV(::PlayerCharacter_GetWorldFOV(::_g_thePlayer));
    void* sceneB = FnvStartup::WorldScene()->GetCamera();''')
    return s[:start] + '#include "fnv_win32_vats_state.h"\n' + GETTER + ');\n' + frame + s[end:]
