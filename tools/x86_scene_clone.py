"""Win32: use the native scene clone slots, not disconnected local classes."""
from x86_doors import block, edit

MAIN = 'src/gamebryo2.2/corelibs/nimain/'


def scene_clone(text, path):
    if path == 'include/NiAVObject.h':
        # Slot 18 still points to NiObject's A44840 in both geometry bases.
        return edit(text, '    virtual NiObject* MakeClone(CloningProcess& process);',
                    '    using NiObject::MakeClone;')
    if path == 'include/NiNode.h':
        return edit(text, '    using NiAVObject::MakeClone;',
                    '    NiObject* MakeClone(CloningProcess&) override;')
    if path == 'include/BSFadeNode.h':
        return edit(text, '    BSFadeNode();',
                    '    BSFadeNode();\n    NiObject* MakeClone(CloningProcess&) override;')
    if path == 'src/bsshader/bsfadenode.cpp':
        return block(text, '// @fnv 0x00b4e3f0', 'struct FUN_00b4ed40_t', '')
    if path == 'src/fallout_shared/tesscriptfunctions.cpp':
        # 5DD4A0 and 5DD4E0 are not script-specific. Their class owners
        # also supply all expression, rotation and keyframe readers.
        return block(text, 'struct RotationValues { float BSFaceGenKeyframeMultiple_GetQuantity(',
                     'namespace fnv_005de0f0 {', '')
    if path == 'src/fallout_shared/facegen/bsfacegenanimationdata.cpp':
        return text + '''
static_assert(offsetof(BSFaceGenAnimationData, kfa8) == 0xa8);
// @fnv 0x005dd4a0
float BSFaceGenAnimationData::BSFaceGenAnimationData_GetModifierValue(int index)
{
    return index < 17 ? kfa8.BSFaceGenKeyframeMultiple_GetQuantity(static_cast<unsigned>(index)) : 0.0f;
}
'''
    if path == 'src/fallout_shared/facegen/bsfacegenkeyframe.cpp':
        return text + '''
static_assert(offsetof(BSFaceGenKeyframeMultiple, pQuantities) == 0xc);
static_assert(offsetof(BSFaceGenKeyframeMultiple, iNumQuantities) == 0x10);
// @fnv 0x005dd4e0
float BSFaceGenKeyframeMultiple::BSFaceGenKeyframeMultiple_GetQuantity(unsigned index)
{
    return index < iNumQuantities ? pQuantities[index] : 0.0f;
}
'''
    if path == MAIN + 'niavobject.cpp':
        # A59EC0 and A59E70 live together in fnv_native_scene_stream.
        text = block(text, 'namespace fnv_00a59ec0 {', '}  // namespace fnv_00a59ec0', '')
        text = edit(text, '}  // namespace fnv_00a59ec0', '')
        return block(text, 'struct ItemBase\n', 'struct FUN_00a59f00_obj\n', '')
    if path == MAIN + 'ninode.cpp':
        text = block(text, 'namespace fnv_00a5dce0 {', '}  // namespace fnv_00a5dce0', '')
        text = edit(text, '}  // namespace fnv_00a5dce0', '')
        text = edit(text, '    void ProcessClone(CloningProcess& process);', '')
        return block(text, 'class BA5EFA0CloningProcess;', '// @fnv 0x00a5eb20', '')
    return text
