"""Connect Win32 renderer, shader and reset paths to the same light manager."""
from x86_doors import block, edit
from x86_geometry_groups import DX, CONSOLE, SHUTDOWN

HEADER = '#include "fnv_win32_light_manager.h"\n'


def light_manager(text, path):
    if path == DX + 'niconsolerenderstate.cpp':
        # Keep the recovered E8BB70 state machine. Both mode inputs
        # are packed words at +18, not independent integers.
        modes = text[text.index('// @fnv 0x00e8bb70'):]
        modes = edit(modes, 'void RenderState::ApplyRenderModes(void* resource, Descriptor* desc, RenderModes* modes)',
                     'void NiDX9LightManager::ApplyRenderModes(void* resource, void* descriptor, const Modes* modes)')
        modes = edit(modes, 'kind = desc->kind;',
                     'auto* desc = static_cast<Descriptor*>(descriptor);\n    kind = (desc->flags >> 1) & 7;')
        modes = edit(modes, 'ExtraObject* extra', 'Extra* extra')
        modes = edit(modes, 'newMode = modes->mode;', 'newMode = (modes->flags >> 4) & 3;')
        modes = edit(modes, 'lighting = modes->enabled;', 'lighting = (modes->flags >> 3) & 1;')
        modes = edit(modes, 'NiDX9LightManager_UpdateLights(resource);',
                     'UpdateLights(static_cast<Effects*>(resource));')
        modes = modes.replace('device->SetState(', 'SetState(').replace(', 0, 0);', ');')
        return text[:text.index('struct RenderDevice\n')] + '#include "fnv_win32_light_manager.inl"\n' + modes

    if path == 'src/staging/blk_00e80000_o2.cpp':
        # E8B170..E8BE20 was split among unrelated local class views.
        # Retain the recovered bit scan and the unrelated map operations.
        text = edit(text, 'class NiDX9LightManager\n{\npublic:\n    class LightEntry;\n};', HEADER)
        text = edit(text, 'template class NiTPointerMap<NiLight*, NiDX9LightManager::LightEntry*>;', '')
        start = text.index('// @fnv 0x00e8b1f0')
        scan = text[start:text.index('struct S_00e8b4b0_Class', start)]
        scan = edit(scan, 'FUN_00e8b1f0_cls::AllocateBitIndex', 'NiDX9LightManager::AllocateBitIndex')
        text = block(text, 'class MobileTargetObj {',
                     'extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* cs);', scan)
        text = block(text, 'extern float DAT_0126f9c4;', 'extern "C" void __cdecl _NiFree_00aa10f0(void* p);', '')
        text = block(text, 'struct ColorWithAlpha {', 'struct S00e8f190_Iface {', '')
        return block(text, 'class ControllerE8B {', 'struct VBDesc {', '')

    if path == DX + 'niconsolefragmentshader.cpp':
        return block(text, '// @fnv 0x00e8b560', '// @fnv 0x00e8d230', '')

    if path in (CONSOLE + '.cpp', CONSOLE + '_rtm_variant.cpp'):
        text = edit(text, 'struct Sub74 { void FUN_00e8b560(); };', '')
        text = edit(text, 'Sub74* m_8c8;', 'NiDX9LightManager* m_8c8;')
        text = edit(text, 'struct InitShaderManager { InitShaderManager* NiDX9LightManager_NiDX9LightManager(InitVertexManager*, InitDevice*); };', '')
        text = edit(text, ' InitShaderManager* shaders;', ' NiDX9LightManager* shaders;')
        if path == CONSOLE + '.cpp':
            text = block(text, 'namespace fnv_00e71cc0 {', 'extern int DAT_010edaf4;', '')
            text = edit(text, 'm_8c8->FUN_00e8b560();', 'm_8c8->ClearActive();')
            text = block(text, ' InitShaderManager* shaderMem=', ' if(caps->field30)',
                         ' shaders=NiDX9LightManager::CreateLegacy(vertices, reinterpret_cast<IDirect3DDevice9*>(device));\n')
        else:
            text = edit(text, 'struct ResetPhaseA { void NiDX9LightManager_ReleaseLights(); void NiDX9LightManager_InitRenderModes(); };', '')
            text = edit(text, ' ResetPhaseA* manager3;', ' NiDX9LightManager* manager3;')
            text = edit(text, 'manager3->NiDX9LightManager_', 'manager3->', 2)
        return HEADER + text

    if path == SHUTDOWN:
        text = block(text, 'struct E8B630_Obj\n', 'struct PrePackObject\n', '')
        text = edit(text, 'E8B630_Obj* m_p8c8;', 'NiDX9LightManager* m_p8c8;')
        return HEADER + block(text, '    E8B630_Obj* object8c8 = m_p8c8;', '    m_p8c8 = 0;', '    delete m_p8c8;\n')

    if path == DX + 'nid3ddefaultshader.cpp':
        text = block(text, 'struct S_00e7c720_Mgr\n', 'struct S_00e7c720_Owner\n', '')
        return HEADER + edit(text, 'S_00e7c720_Mgr* unk8c8;', 'NiDX9LightManager* unk8c8;')
    if path == DX + 'nid3dshader.cpp':
        text = block(text, 'struct StateStandIn\n', '// @fnv 0x00e81170', '')
        return HEADER + edit(text, 'StateStandIn*', 'NiDX9LightManager*', 2)
    return text
