"""Connect verified PC CB2D90 callers in the independent Win32 build."""
ROTATION = 'src/havok/common/base/math/matrix/hkrotation.cpp'
QUATERNION_MESH = 'src/staging/blk_00e00000_od_o2_gs_nood_nogs_variant.cpp'

# Exact source expressions, not symbol aliases. Each receiver starts with
# three SIMD columns; an enclosing transform's translation is not written.
CALLS = {
    'actor_o2_nood_variant.cpp': [
        ('converted.hkRotation_set(&source->basis)', '&converted', '&source->basis')],
    'hkrotation.cpp': [
        ('hkRotation_set(&snapshot)', 'this', '&snapshot'),
        ('((CB2FC0Object*)this)->hkRotation_set(&snap)', 'this', '&snap')],
    'hkqstransform.cpp': [
        ('target->hkRotation_set(&self->values[4])', 'target', '&self->values[4]'),
        ('rotMatrix.hkRotation_set(&rotationX)', '&rotMatrix', '&rotationX')],
    'hkswepttransform.cpp': [
        ('transformOut.m_rotation.hkRotation_set(q)', '&transformOut.m_rotation', '&q'),
        ('((Swept_00cf2410_Cb*)this)->hkRotation_set(const_cast<LocalM128*>(&rotation))', 'this', '&rotation')],
    'hkswepttransformutil.cpp': [
        ('motionState->hkRotation_set(&motionState->rot1)', 'motionState', '&motionState->rot1', 2),
        ('obj->hkRotation_set(second)', 'obj', '&second'),
        ('pTransform->hkRotation_set(&qResult)', 'pTransform', '&qResult')],
    'hkswepttransformutil_gs_nogs_variant_rtm_variant.cpp': [
        ('reinterpret_cast<FUN_008cd6a0_Class*>(this)->hkRotation_set((void*)p)', 'this', 'p')],
    'hkmathutil.cpp': [
        ('tTransform.hkRotation_set(desiredPose + 0x10 + iIndex * 0x30)', '&tTransform', 'desiredPose + 0x10 + iIndex * 0x30')],
    'hkaabbutil.cpp': [
        ('transformOut.m_rotation.hkRotation_set(q)', '&transformOut.m_rotation', '&q', 2)],
    'hkgpmesh.cpp': [('t.hkRotation_set(&q)', '&t', '&q')],
    'hkdisplaysphere.cpp': [('t.hkRotation_set(&FnvHavok::identity)', '&t', '&FnvHavok::identity')],
    'hkpextendedmeshshape.cpp': [
        ('transform.hkRotation_set((void*)&pSubpartShape->m_rotation)', '&transform', '&pSubpartShape->m_rotation')],
    'hkpextendedmeshshape_gs_nogs_variant.cpp': [
        ('transform.hkRotation_set(&part->unk20)', '&transform', '&part->unk20')],
    'hkppoweredchaindata_gs_ehsc_nogs_noehsc_variant.cpp': [
        ('axes.hkRotation_set(&rotationB)', '&axes', '&rotationB')],
    'hkprigidmotionutil_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': [
        ('state.hkRotation_set(&late.p->rotation1)', '&state', '&late.p->rotation1')],
    'hkpsimulation.cpp': [
        ('transform.hkRotation_set(&rotated)', '&transform', '&rotated'),
        ('transform.hkRotation_set(&oriented)', '&transform', '&oriented', 2)],
    'hkpinertiatensorcomputer_ehsc_noehsc_variant_rtm_variant.cpp': [
        ('transform.rotation.hkRotation_set(&q)', '&transform.rotation', '&q')],
    'hkpswepttransformdisplayviewer_gs_ehsc_nogs_noehsc_variant.cpp': [
        ('((FUN_008cd6a0_Class*)&m1)->hkRotation_set(&a->rotation0)', '&m1', '&a->rotation0'),
        ('((FUN_008cd6a0_Class*)&m2)->hkRotation_set(&a->rotation1)', '&m2', '&a->rotation1'),
        ('m.hkRotation_set(&e->rot0)', '&m', '&e->rot0'),
        ('m.hkRotation_set(&e->rot1)', '&m', '&e->rot1')],
    'blk_00620000_od.cpp': [('((FUN_008cd6a0_Class*)this)->hkRotation_set(q)', 'this', 'q')],
    'blk_008c0000_od.cpp': [('    hkRotation_set(q)', 'this', 'q')],
    'blk_00c60000_od_o2_nood_variant.cpp': [
        ('((S00c7fcc0_M*)&ctx.d)->hkRotation_set(&node->m20)', '&ctx.d', '&node->m20')],
    'blk_00c60000_od_o2_nood_variant_rtm_variant.cpp': [
        ('transform.hkRotation_set(&vector)', '&transform', '&vector')],
    'blk_00c80000_o2_rtm_variant.cpp': [
        ('output.rotation.hkRotation_set(blendedRotation)', '&output.rotation', '&blendedRotation')],
    'blk_00ce0000_o2_gs_nogs_variant.cpp': [
        ('m->hkRotation_set((const float*)newRotation)', 'm', 'newRotation')],
    'blk_00e20000_o2.cpp': [
        ('((CB2FC0Object*)(this + 0x20))->hkRotation_set(a)', 'reinterpret_cast<char*>(this) + 0x20', 'a'),
        ('((CB2FC0Object*)(this + 0x50))->hkRotation_set(b)', 'reinterpret_cast<char*>(this) + 0x50', 'b')],
}


def port_quaternion_matrix(source, path):
    calls = CALLS.get(path.rsplit('/', 1)[-1])
    if not calls and path != QUATERNION_MESH:
        return source

    def replace(old, new, count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'Review CB2D90 in {path}: {old}')
        source = source.replace(old, new)

    source = '#include "fnv_win32_quaternion_matrix.h"\n' + source
    if path == ROTATION:
        # These are sign masks, not floating-point arithmetic constants.
        replace('extern const __m128 DAT_010c7180;', 'static const __m128 DAT_010c7180 = {{1,0,0,0}};')
        replace('extern const __m128 DAT_010c8770;', 'static const __m128 DAT_010c8770 = {{-0.0f,0,-0.0f,-0.0f}};')
        replace('extern const __m128 DAT_010c8780;', 'static const __m128 DAT_010c8780 = {{0,-0.0f,-0.0f,-0.0f}};')
        source += '\n#include "fnv_win32_quaternion_matrix.inl"\n'
    if path == QUATERNION_MESH:
        a = source.index('struct ColumnScalarsE1\n')
        b = source.index('\n}', source.index('void MatrixOwnerE1::UpdateFields_00e11ba0')) + 2
        replace(source[a:b], '''#include "fnv_win32_mesh_transform.h"
#include "fnv_win32_mesh_normals.h"
// @fnv 0x00e11ba0
void FnvHavok::NormalMesh::rotateQuaternion(const void* input) {
    SpawnedMatrix matrix = identityTransform;
    writeRotation(&matrix, input);
    applyTransform(matrix);
}''')
    if path.endswith('/hkpextendedmeshshape_gs_nogs_variant.cpp'):
        replace('    transform.hkRotation_set(&part->unk20);', '''    static_assert(offsetof(S_00d56880_Elem, unk20) == 0x20);
    static_assert(offsetof(S_00d56880_Elem, unk30) == 0x30);
    static_assert(offsetof(S00d55950_MeshTransform, translation) == 0x30);
    transform.hkRotation_set(&part->unk20);''')
    for old, output, quaternion, *count in calls or ():
        replace(old.strip() + ';', f'FnvHavok::writeRotation({output}, {quaternion});', *count)
    return source
