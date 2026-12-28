"""Use the existing native NiRTTI objects instead of a second CRT initializer."""
from x86_doors import edit

# 00A7B610 writes (name, parent), not two strings. These records already
# have a typed owner in the Win32 link. Keep cases with mismatched parents
# or remaining GlobalObject consumers out of this table.
# PC destination, type, base type, optional recovered global name.
OWNERS = {
    'global_object_initializers': (
        ('01202810', 'BSMultiBound', 'NiObject', None),
        ('01202818', 'BSMultiBoundOBB', 'BSMultiBoundAABB', 'BSMultiBoundOBB_ms_RTTI'),
        ('01202820', 'BSMultiBoundAABB', 'BSMultiBoundShape', None),
        ('01202de0', 'BSXFlags', 'NiIntegerExtraData', None),
        ('01202e00', 'BSTempNode', 'NiNode', None),
        ('01202e74', 'BSMultiBoundNode', 'BSNiNode', None),
        ('012030c0', 'BSMultiBoundShape', 'NiObject', None),
        ('01203108', 'BSMultiBoundSphere', 'BSMultiBoundShape', None),
        ('01203180', 'BSSceneGraph', 'NiNode', None),
        ('012031c4', 'BSFurnitureMarker', 'NiExtraData', None),
        ('012031e8', 'BSBound', 'NiExtraData', None),
        ('01204380', 'BSNiNode', 'NiNode', None),
        ('01204398', 'BSMultiBoundCapsule', 'BSMultiBoundShape', None),
        ('012043d4', 'BSDecalPlacementVectorExtraData', 'NiIntegerExtraData', None),
        ('012043dc', 'BSReference', 'NiObject', None),
        ('012043e4', 'BSNodeReferences', 'NiObject', None),
    ),
    'global_object_initializers_o2': (
        ('011f4418', 'NiObject', None, None),
        ('011f4428', 'NiNode', 'NiAVObject', None),
        ('011f450c', 'NiTexture', 'NiObjectNET', None),
        ('011f4758', 'NiRenderer', 'NiObject', None),
        ('011f4a18', 'NiCamera', 'NiAVObject', None),
        ('011f4a38', 'NiStringExtraData', 'NiExtraData', None),
        ('011f4a80', 'NiExtraData', 'NiObject', None),
        ('011f4a90', 'NiPixelData', 'NiObject', 'NiPixelData_ms_RTTI'),
        ('011f5b60', 'NiFloatsExtraData', 'NiExtraData', 'NiFloatsExtraData_ms_RTTI'),
        ('011f5b68', 'NiColorExtraData', 'NiExtraData', 'NiColorExtraData_ms_RTTI'),
        ('011f5b78', 'NiVertWeightsExtraData', 'NiExtraData', None),
        ('011f5d00', 'Ni2DBuffer', 'NiObject', None),
        ('011f5e84', 'NiVectorExtraData', 'NiExtraData', 'NiVectorExtraData_ms_RTTI'),
        ('011f5ebc', 'NiStringsExtraData', 'NiExtraData', 'NiStringsExtraData_ms_RTTI'),
        ('011f5f24', 'NiIntegersExtraData', 'NiExtraData', None),
        ('011f5f2c', 'NiIntegerExtraData', 'NiExtraData', None),
        ('011f5f5c', 'NiBooleanExtraData', 'NiExtraData', None),
        ('011f603c', 'NiDepthStencilBuffer', 'Ni2DBuffer', 'NiDepthStencilBuffer_ms_RTTI'),
        ('011f9140', 'BSFadeNode', 'NiNode', None),
        ('01201f74', 'BSClearZNode', 'NiNode', 'BSClearZNode_ms_RTTI'),
        ('0126f0f0', 'NiDX9Renderer', 'NiRenderer', None),
        ('0126f5ac', 'NiDX9DepthStencilBufferData', 'NiDX92DBufferData', None),
        ('0126f5b4', 'NiDX9ImplicitDepthStencilBufferData', 'NiDX9DepthStencilBufferData', None),
        ('0126f9a4', 'NiD3DShaderProgram', 'NiGPUProgram', None),
        ('0126f9ac', 'NiD3DPixelShader', 'NiD3DShaderProgram', None),
        ('0126f9b4', 'NiD3DVertexShader', 'NiD3DShaderProgram', None),
        ('012708ec', 'NiRenderTargetGroup', 'NiObject', 'NiRenderTargetGroup_ms_RTTI'),
        ('01270908', 'NiSCMExtraData', 'NiExtraData', 'NiSCMExtraData_ms_RTTI'),
        ('01270910', 'NiGPUProgram', None, None),
    ),
}


def rtti_owners(text, path):
    for unit, rows in OWNERS.items():
        header = path == f'include/original_{unit}.h'
        if not header and path != f'src/generated/{unit}.cpp':
            continue
        wrapper = 'GlobalObjectO2' if unit.endswith('_o2') else 'GlobalObject'
        for key, _, parent, symbol in rows:
            decl = f'{wrapper}_00a7b610 {symbol or "g_" + key}'
            if header:
                text = edit(text, f'extern {decl};', '')
            else:
                base = f'g_{key}_arg1' if parent else '(const char*)0'
                text = edit(text, f'{decl}(g_{key}_arg0, {base});', '')
    return text
