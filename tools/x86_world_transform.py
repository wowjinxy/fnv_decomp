"""Win32 world transform, per-pass dispatch and shared camera-relative origin."""
from x86_doors import block, edit
from x86_shader_factory import DX


def world_transform(text, path):
    if path == 'include/NiDX9Renderer.h':
        text = edit(text, '    unsigned char _undescribed_5F0[660];', '''    unsigned char _undescribed_5F0[0x634 - 0x5F0];
    float cameraRight[3], cameraUp[3], modelRight[3], modelUp[3];
    unsigned char _undescribed_664[0x6FC - 0x664];
    bool m_deviceLost = false;
    unsigned char _undescribed_6FD[0x884 - 0x6FD];''')
        return edit(text, '    unsigned char _undescribed_8CC[180];', '''    unsigned char _undescribed_8CC[0x940 - 0x8CC];
    float kD3DWorld[16];''')
    if path == DX + 'nid3dshader.cpp':
        text = block(text, '    void ApplyGeometryTransforms(void* geometry, void* info, void* context);',
                     'int __fastcall SetupTransformations(', '};\n#include "fnv_win32_world.h"\n\n')
        text = block(text, '        reinterpret_cast<IndexController*>(shader->m_pkD3DRenderState)\n',
                     '    return 0;', '''        const auto* part = static_cast<const NiSkinPartition::Partition*>(info);
        static_assert(offsetof(NiSkinPartition::Partition, m_usBonesPerVertex) == 0x24);
        FnvWorld::SetVertexBlendCount(shader->m_pkD3DRenderState, part->m_usBonesPerVertex);
        FnvWorld::ApplyGeometryTransforms(shader->m_pkD3DRenderer, nullptr, geometry, info, context);
    }
    else if (shader->m_uiCurrentPass == 0 ||
             reinterpret_cast<NiDX9Renderer*>(shader->m_pkD3DRenderer)->m_bBatchRendering)
    {
        static_assert(offsetof(NiDX9Renderer, m_bBatchRendering) == 0x209);
        FnvWorld::SetVertexBlendCount(shader->m_pkD3DRenderState, 0);
        FnvWorld::SetModelTransform(shader->m_pkD3DRenderer, nullptr, context, true);
    }
''')
        return text
    if path == DX + 'nid3dshaderconstantmap.cpp':
        # E85424, E85747 (the latter has multiple shared tails).
        text = edit(text, 'void __cdecl FUN_00b71a40(float* d, const NiMatrix3& r, const NiPoint3& t, float s);', '')
        return edit(text, 'FUN_00b71a40((float*)&work.', 'BuildTransformMatrix((float*)&work.', 5)
    if path == DX + 'niconsolerenderer.cpp':
        text = block(text, 'struct XPoint3 {', 'struct Rgb {unsigned int r,g,b;};', '')
        text = block(text, 'namespace fnv_00e6fda0 {', 'class Ifc {', '')
        text = edit(text, 'extern NiPoint3 DAT_011f474c;\nextern float DAT_011f4750;\nextern float DAT_011f4754;',
                    'NiPoint3 DAT_011f474c; // E6C780: camera-relative translation for B71A40')
        text = edit(text, 'DAT_011f4750', 'DAT_011f474c.y', 2)
        return edit(text, 'DAT_011f4754', 'DAT_011f474c.z', 2)
    return camera_readers(text, path)


def camera_readers(text, path):
    shader = 'src/bsshader/'
    origin = '::DAT_011f474c'
    header = '#include "NiPoint3.h"\nextern NiPoint3 DAT_011f474c;\n'
    if path == shader + 'lighting30shader.cpp':
        text = edit(text, 'extern NiPoint3 DAT_011f474c;', '', 3)
        text = edit(text, 'extern float DAT_011f474c, DAT_011f4750, DAT_011f4754;', '')
        for addr, axis in zip(('474c', '4750', '4754'), 'xyz'):
            text = edit(text, 'cam.' + axis + ' + DAT_011f' + addr, 'cam.' + axis + ' + ' + origin + '.' + axis)
    elif path in (shader + 'lighting30shader_od_variant_o2_nood_variant.cpp', shader + 'shadowlightshader.cpp'):
        shadow = path.endswith('/shadowlightshader.cpp')
        for addr, axis in zip(('474c', '4750', '4754'), 'xyz'):
            count = (2 if axis == 'z' else 3) if shadow else 1
            name = 'DAT_011f' + addr
            text = edit(text, 'extern float ' + name + ';', '', count)
            text = edit(text, name, origin + '.' + axis, count)
    elif path == shader + 'watershader.cpp':
        text = edit(text, 'extern WaterVec3 DAT_011f474c;', '')
        text = edit(text, 'DAT_011f474c', 'WaterVec3(DAT_011f474c.x, DAT_011f474c.y, DAT_011f474c.z)', 2)
    elif path == 'src/fallout_shared/settings/xgamesetting_ob1_variant.cpp':
        text = edit(text, 'extern NiPoint3 DAT_011f474c;', '')
    else:
        return text
    return header + text
