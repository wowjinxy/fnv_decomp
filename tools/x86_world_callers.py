"""Win32 shader calls to NiDX9Renderer::SetModelTransform (00E6FBB0)."""
from x86_doors import edit
from x86_shader_factory import DX

SHADER = 'src/bsshader/'
HEADER = '#include "fnv_win32_world.h"\n'

# These sites load the renderer from shader +18 and pass push=false.
# Keep each local shader view intact. In particular, the staged grass
# and geometry calls use two different names for the same operation.
CALLS = {
    DX + 'nid3dpass_od_variant_o2_nood_variant.cpp': (
        ('m_pkAccumulationCamera', 'aWorld'),),  # B7C765
    SHADER + 'watershader.cpp': (('transform', 'world'),),  # B8651B
    SHADER + 'skyshader.cpp': (('device', '&tTransform'), ('device', 'world')),  # B89E96/B89EAF
    'src/fallout_shared/globalfunc_o2_variant.cpp': (
        ('unk18', '&geom->GetWorldTransform()'),),  # BA5EF9
    'src/staging/blk_00ba0000_o2.cpp': (
        ('setter', 'aWorld'), ('m_pkSetter', 'pkXform', 'SetWorldTransform')),  # BAAC28/BB25E7
    SHADER + 'bsdistanttreeshader.cpp': (('unk18', 'transform'),),  # BB6AD0
    SHADER + 'lighting30shader.cpp': (('r18', 'sub'),),  # BBF037
    SHADER + 'tileshader.cpp': (('((ShaderProp*)m_pkD3DRenderer)', 'sub68'),),  # BCA9D0
    SHADER + 'geometrydecalshader.cpp': (('unk18', 'v', 'Fx_Run'),),  # BCBD28
    DX + 'niconsolefragmentshader.cpp': (('m18', 'p7'),),  # E8D2A0
}


def world_callers(text, path):
    if path == SHADER + 'bsshaderbloodsplatter.cpp':  # B80C5D
        text = edit(text, '''// 0x00e6fbb0 is ApplyObjectTransform; the shared renderer header lacks this method.
extern void ApplyRendererObjectTransform();
''', '')
        return HEADER + edit(text, '''    typedef void(__thiscall* ApplyObjectTransform)(NiDX9Renderer*, const NiTransform&, bool);
    reinterpret_cast<ApplyObjectTransform>(&ApplyRendererObjectTransform)(
        reinterpret_cast<NiDX9Renderer*>(m_pkD3DRenderer), *transform, false);''',
                             '    FnvWorld::SetModelTransform(m_pkD3DRenderer, nullptr, transform, false);')
    if path == SHADER + 'bsshadernolighting.cpp':  # BC9ADD
        # The skin branch applies an identity translated by the camera
        # origin. Later calls still use the geometry's real world transform.
        return HEADER + edit(text, '''        m_pkD3DRenderer->ApplyObjectTransform(identity, false);
    }
    else
    {
        m_pkD3DRenderer->ApplyObjectTransform(*world, false);
    }''', '''    }
    FnvWorld::SetModelTransform(m_pkD3DRenderer, nullptr, skin ? &identity : world, false);''')
    if path not in CALLS:
        return text
    for receiver, transform, *alias in CALLS[path]:
        method = alias[0] if alias else 'NiDX9Renderer_SetModelTransform'
        before = f'{receiver}->{method}({transform}, 0);'
        if receiver in ('m_pkAccumulationCamera', 'm18'):
            transform = f'reinterpret_cast<const void*>({transform})'
        if path == SHADER + 'tileshader.cpp':
            receiver = 'm_pkD3DRenderer'
        text = edit(text, before,
                    f'FnvWorld::SetModelTransform({receiver}, nullptr, {transform}, false);')
    return HEADER + text
