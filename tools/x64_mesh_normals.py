"""Win32 hkgpMesh plane updates, vertex normals and offset preparation."""

GEO = 'src/havok/common/internal/geometryprocessing/'
MESH = GEO + 'mesh/hkgpmesh.cpp'
OFFSET = GEO + 'mesh/hkgpmesh_ehsc_noehsc_variant_rtm_variant.cpp'
DISTRIBUTION = GEO + 'hkgeometryprocessing_ehsc_noehsc_variant_rtm_variant.cpp'
VALUES = 'src/staging/blk_00e00000_o2.cpp'
EDGES = 'src/staging/blk_00e00000_od_o2_nood_variant.cpp'


def port_mesh_normals(source, path):
    vector = 'src/havok/common/base/math/vector/hkvector4.cpp'
    if path not in (MESH, OFFSET, DISTRIBUTION, VALUES, EDGES, vector):
        return source

    def sub(old, new, count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'Review {path}: {old[:80]}')
        source = source.replace(old, new)

    def block(start, end, new=''):
        a = source.index(start)
        sub(source[a:source.index(end, a)], new)

    if path == vector:
        block('struct __declspec(align(16)) SpawnedMatrix\n', '// Combines the vector\'s first three components',
              '#include "fnv_win32_mesh_transform.h"\n')
        return source
    source = '#include "fnv_win32_mesh_normals.h"\n' + source
    if path == DISTRIBUTION:
        block('struct __declspec(align(16)) Sdedf10_Mesh\n', '    Sdedf10_Mesh();',
              'struct Sdedf10_Mesh : FnvHavok::NormalMesh {\n')
        sub('    void assignVertexNormals();', '')
        sub('    Sdedf10_Mesh mesh;', '    static_assert(sizeof(Sdedf10_Mesh) == 0x110);\n    Sdedf10_Mesh mesh;')
    elif path == VALUES:
        block('struct FUN_00e11d80_class\n', 'struct FUN_00e11da0_class', '''// @fnv 0x00e11d80
void FnvHavok::NormalMesh::setVertexValue(int index, float value) {
    for (NormalVertex* p = vertices; p; p = p->next)
        p->values[index] = value;
}

''')
    elif path == EDGES:
        block('struct VecQ\n', 'struct S00e00d70_Arg', '''#include "fnv_win32_mesh_transform.h"
// @fnv 0x00e11b40
void FnvHavok::NormalMesh::rotatePositions(const void* rotation) {
    SpawnedMatrix matrix = identityTransform;
    std::memcpy(&matrix, rotation, 3 * sizeof(__m128));
    applyTransform(matrix);
}

// @fnv 0x00e11ca0
void FnvHavok::NormalMesh::translatePositions(const void* translation) {
    SpawnedMatrix matrix = identityTransform;
    std::memcpy(&matrix.m_row3, translation, sizeof(__m128));
    applyTransform(matrix);
}

''')
        sub('    void UpdateTriangleNormal(EdgeNode*);', '')
        sub('            UpdateTriangleNormal(edge);', '''            static_assert(offsetof(EdgeNode, vertices) == 8 && offsetof(EdgeNode, normal) == 0x20);
            static_assert(offsetof(Vertex, position) == 0x10);
            FnvHavok::updateFace(this, edge);''')
    elif path == OFFSET:
        # E1C940 operates on the full 0x110-byte mesh returned by clone.
        block('struct Sub\n{\n    int m_00;', 'void __cdecl hkAabbUtil_calcAabb_00cbeb70')
        block('struct Obj\n{\n    int m_00;', '__forceinline LocalVecArray::LocalVecArray()',
              'struct Obj : FnvHavok::NormalMesh {};\nstatic_assert(sizeof(Obj) == 0x110);\n')
        sub('    ResetNodeVectors(obj);', '    obj->updatePlanes();', 2)
        sub('    AccumulateAndNormalizeVertexNormals(obj);', '    obj->assignVertexNormals();')
        sub('    BuildHull(obj);', '    obj->rebuildHull();')
        sub('obj->SetValueForAllNodes(', 'obj->setVertexValue(', 4)
        sub('Node1* node = obj->m_2c;', 'auto* node = obj->faces;')
        sub('node = node->m_00)\n        {\n            {\n                Sub* sa = node->m_08;',
            'node = node->next)\n        {\n            {\n                auto* sa = node->vertices[0];')
        sub('sa = node->m_0c;', 'sa = node->vertices[1];')
        sub('sa = node->m_10;', 'sa = node->vertices[2];')
        sub('((Node1**)v1.m_pData)', '((FnvHavok::NormalFace**)v1.m_pData)')
        sub('SolFloat4 rec[6];', 'alignas(16) SolFloat4 rec[6];')
        for i in range(6):
            sub(f'rec[{i}] = sa->m_10v;', f'memcpy(&rec[{i}], sa->position, sizeof(rec[{i}]));')
        for field, name in (('30', 'values'), ('20', 'normal')):
            sub(f'(float*)&sa->m_{field}v', f'sa->{name}', 3)
        start = source.index('    double one = 1.0;', source.index('// @fnv 0x00e1c940'))
        tail = source[start:]
        for v in ('nd', 'n2', 'n3'):
            tail = tail.replace(f'Node2* {v} = obj->m_14;', f'auto* {v} = obj->vertices;')
            tail = tail.replace(f'{v}->m_00', f'{v}->next')
            for i, field in enumerate(('30', '34', '38', '3c')):
                tail = tail.replace(f'{v}->m_{field}', f'{v}->values[{i}]')
        source = source[:start] + tail
        sub('(float*)&n3->m_20v', 'n3->normal')
        sub('(float*)&n3->m_10v', 'n3->position', 2)
    else:
        sub('#include "fnv_win32_havok_zero.h"', '''#include "fnv_win32_havok_zero.h"
#include "fnv_win32_mesh_planes.inl"''')
        # Use the PC columns/flags from the caller's live pool, never an
        # intermediate mesh. Hull::BuildHull can invoke attachment callbacks.
        block('struct VertE10 {', '__declspec(selectany) extern const float DAT_010141cc')
        sub('void HostE10::AccumulateAndNormalizeVertexNormals()', 'void FnvHavok::NormalMesh::assignVertexNormals()')
        a = source.index('void FnvHavok::NormalMesh::assignVertexNormals()')
        b = source.index('\n}', a)
        body = source[a:b].replace('VertE10', 'NormalVertex').replace('FaceE10', 'NormalFace')
        body = body.replace('list14', 'vertices').replace('faces2c', 'faces').replace('flag101', 'hasNormals')
        body = body.replace('->verts', '->vertices').replace('&v->acc20.x', 'v->normal')
        body = body.replace('&f->nrm20.x', 'f->plane').replace('->acc20.w', '->normal[3]')
        body = body.replace('&A->pos10.x', 'A->position').replace('&B->pos10.x', 'B->position')
        body = body.replace('&pVertC->pos10.x', 'pVertC->position')
        body = body.replace('A->acc20.q() = acc;', '_mm_store_ps(A->normal, acc);')
        body = body.replace('A->acc20.q()', '_mm_load_ps(A->normal)')
        body = body.replace('        GateE10 normalized;\n', '')
        body = body.replace('!f ? false:*meshVectorIsNormalized3(f->nrm20, normalized, DAT_010141cc)',
                            'normalized3(f->plane, DAT_010141cc)')
        body = body.replace('if (!*meshVectorIsNormalized3(meshVectorFastUnit(v->acc20,constants[1],constants[0],constants[2]), normalized, DAT_010141cc))',
                            '''hkVector4 packet;
        packet.m_vComponents = _mm_load_ps(v->normal);
        meshVectorFastUnit(packet, constants[1], constants[0], constants[2]);
        _mm_store_ps(v->normal, packet.m_vComponents);
        if (!normalized3(packet, DAT_010141cc))''')
        for name, value in [('01011d78', '0.0f'), ('01017718', '3.0f'), ('01016248', '0.5f')]:
            body = body.replace('DAT_' + name, value)
        sub(source[a:b], body)
        block('static __forceinline GateE10* meshVectorIsNormalized3(', 'static __forceinline float meshVectorSquaredLength')
        # Replace the local stand-ins with the original entry points on
        # the shared Win32 view; no pointer-to-integer conversion for flags.
        block('struct DataBlock_00e118e0\n', 'struct E12160Vertex {')
        block('struct __declspec(align(16)) S_Vec {', 'struct E11B00Vertex {')
        block('struct E11B00Vertex {', '__declspec(align(16)) struct S_00e12260_Vector4',
              '#include "fnv_win32_mesh_transform.h"\n#include "fnv_win32_mesh_transform.inl"\n')
        block('struct FUN_00c7f640_Obj {', '#ifndef _INCLUDED_MM2')
        block('struct BoundsMesh {\n', '    __declspec(noinline) bool ValidateTriangleAndComputePlane',
              'struct BoundsMesh : FnvHavok::NormalMesh {\n')
        sub('    void UpdateFields_00e11ca0(__m128*);', '')
        sub('    void ScaleMeshVerticesAndUpdateStatistics(__m128* p);', '')
        sub('        UpdateFields_00e11ca0(trs);', '        translatePositions(trs);')
        sub('        ScaleMeshVerticesAndUpdateStatistics(scl);', '        scalePositions(scl);')
        sub('    void UpdateTriangleNormal(S_00e13910_Triangle*);', '')
        sub('if (updatePlanes) UpdateTriangleNormal(cursor.m_pkTriangle);',
            'if (updatePlanes) FnvHavok::updateFace(this, cursor.m_pkTriangle);', 2)
        block('static __forceinline float scalarLength(__m128 v)', '// Computes min/max of the node vectors;',
              '''bool BoundsMesh::ValidateTriangleAndComputePlane(const __m128* a, const __m128* b,
        const __m128* c, __m128* out, bool check) {
    static_assert(sizeof(BoundsMesh) == sizeof(FnvHavok::NormalMesh));
    return FnvHavok::computePlane(this, a, b, c, out, check);
}
bool BoundsMesh::UpdateTriangleNormal(MeshPlaneTriangle* face) {
    return FnvHavok::updateFace(this, face);
}
void BoundsMesh::ResetNodeVectors() {
    FnvHavok::refreshPlanes(this);
}
''')
        block('struct CheckVector {', 'struct S00e124d0_Obj {')
        sub('fMinimumInputValue(', 'meshMaxExtent(', 3)
        a = source.index('// Computes min/max of the node vectors;')
        b = source.index('\n}', a)
        body = source[a:b]
        corrected = body.replace('smallest extent', 'largest extent')
        for before, after in (
            ('m_18', 'count'), ('m_e4', 'attachment'), ('m_14', 'vertices'),
            ('BoundNode* node', 'auto* node'), ('node->m_next', 'node->next'),
            ('vertices->m_vec', 'FnvHavok::meshField<__m128>(vertices->position, 0)'),
            ('node->m_vec', 'FnvHavok::meshField<__m128>(node->position, 0)'),
            ('BoundsCopy saved = *(BoundsCopy*)scl;', '__m128 saved = *scl;'),
            ('*(__m128*)&saved', 'saved'), ('DAT_01011d78', '0.0f'), ('DAT_01012068', '1.0f'),
            ('_mm_load_ss(&DAT_0102295c)', '_mm_set_ps1(-0.5f)'),
            ('_mm_load_ss(&DAT_01012054)', '_mm_set_ps1(-1.0f)'),
            ('DAT_010c7170', '_mm_set_ps1(1.0f)'),
        ):
            if before not in corrected:
                raise ValueError(f'Review E13FA0: {before}')
            corrected = corrected.replace(before, after)
        sub(body, corrected)
        sub('    void ValidateTriangleAndComputePlane(float* a, float* b, float* c, HullPlane* out, char normalize);', '')
        sub('    ValidateTriangleAndComputePlane(pVertexA->pos, b->pos, pVertexC->pos, &t->m_20, true);',
            '    FnvHavok::computePlane(this, pVertexA->pos, b->pos, pVertexC->pos, &t->m_20, true);')
        block('    __declspec(noalias) void ValidateTriangleAndComputePlane(const S_e1ce10_Vec4*', '\n};')
        sub('        ValidateTriangleAndComputePlane(&p[0],', '        FnvHavok::computePlane(this, &p[0],')
        sub('!hkgpMesh_setPlane(t, &plane, 1)', '!FnvHavok::planeForFace(this, t, &plane, true)')
        sub('    __declspec(nothrow) void ValidateTriangleAndComputePlane(void *a, void *b, void *c, void *d, int e) throw();', '')
        sub('ValidateTriangleAndComputePlane(&((VertexRecord*)pNewNode->corner(0))->position,',
            'FnvHavok::computePlane(this, &((VertexRecord*)pNewNode->corner(0))->position,')
        # E13750 reads head/count and owns the attachment in the original
        # mesh. Read and write that slot around delete and construction.
        block('struct Hull {\nunsigned int unk00;', '// Calls ReleaseSubobject, then if count>3')
        block('bool Hull::BuildHull() {', '  if(builder->GetInnerField1A8()!=3) {',
              '''bool FnvHavok::rebuildMeshHull(void* mesh) {
 static_assert(sizeof(FUN_00d76ca0) == 20);
 constexpr auto slot = offsetof(NormalMesh, attachment);
 delete meshField<FUN_00d76ca0*>(mesh, slot);
 setMeshField<FUN_00d76ca0*>(mesh, slot, nullptr);
 if(meshField<int>(mesh, offsetof(NormalMesh, count)) > 3) {
  Options options; options.hkgpConvexHull_BuildConfig_BuildConfig(); options.flag09=0; options.flag0a=1;
  auto* builder = new FUN_00d76ca0;
  setMeshField(mesh, slot, builder);
  VectorArray vertices;
  auto* head = meshField<MeshPositionNode*>(mesh, offsetof(NormalMesh, vertices));
  int count = meshField<int>(mesh, offsetof(NormalMesh, count));
  appendMeshPositions(head, count, vertices);
  builder->hkgpConvexHull_build(vertices.data,vertices.size,options);
''')
        sub('   builder=0;\n   vertices.release', '   setMeshField<FUN_00d76ca0*>(mesh, slot, nullptr);\n   vertices.release')
        sub('    void BuildHull();', '', 2)
        sub('            BuildHull();', '            FnvHavok::rebuildMeshHull(this);')
        sub('if(doConvexHulls)destinations[i]->BuildHull();', 'if(doConvexHulls) FnvHavok::rebuildMeshHull(destinations[i]);')
        source += '\nbool FnvHavok::NormalMesh::rebuildHull() { return rebuildMeshHull(this); }\n'
    return source
