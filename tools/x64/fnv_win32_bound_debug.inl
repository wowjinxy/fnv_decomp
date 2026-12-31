// Slot 42 writes caller-provided NiLines / NiTriShape storage. The PC
// routines use identical edge order and triangle winding for both boxes.
static_assert(sizeof(NiColorA) == 16);
namespace {
void WriteBoundGeometry(const FnvCellScene::Box& box, const NiPoint3& center,
                        NiLines* lines, NiTriShape* shape, NiColorA color)
{
    static constexpr unsigned char edges[24] = {
        0,1, 0,2, 1,3, 3,2, 4,5, 4,6, 5,7, 7,6, 0,4, 1,5, 2,6, 3,7
    };
    static constexpr unsigned char faces[36] = {
        2,3,1, 2,1,0, 5,7,6, 5,6,4, 7,2,6, 7,3,2,
        4,0,5, 5,0,1, 6,0,4, 6,2,0, 3,7,1, 7,5,1
    };
    NiPoint3 points[8];
    for (unsigned i = 0; i < 8; ++i) {
        // Round world corners before subtracting, just like 00439EF0.
        auto& p = points[i];
        box.Vertex(i, p);
        p.x -= center.x;
        p.y -= center.y;
        p.z -= center.z;
    }
    const NiColorA white(1, 1, 1, 1); // PC 011A9BE0
    auto* wire = static_cast<NiLinesData*>(lines->m_spModelData.m_pObject);
    lines->m_kLocal.m_Translate = center;
    for (unsigned i = 0; i < 24; ++i) {
        wire->m_pkVertex[i] = points[edges[i]];
        wire->m_pkColor[i] = white;
        wire->m_pkFlags[i] = (i % 2 == 0);
    }
    auto* mesh = static_cast<NiTriShapeData*>(shape->m_spModelData.m_pObject);
    auto* indices = mesh->GetTriangleList();
    shape->m_kLocal.m_Translate = center;
    for (unsigned short i = 0; i < 36; ++i) {
        mesh->m_pkVertex[i] = points[faces[i]];
        mesh->m_pkColor[i] = color;
        indices[i] = i;
    }
}
}

// @fnv 0x00c38b00
void BSMultiBoundAABB::MakeDebugGeom(NiLines* lines, NiTriShape* shape, NiColorA color)
{
    WriteBoundGeometry({Center, HalfExtents}, Center, lines, shape, color);
}

// @fnv 0x00c37150
void BSMultiBoundOBB::MakeDebugGeom(NiLines* lines, NiTriShape* shape, NiColorA color)
{
    WriteBoundGeometry({Center, HalfExtents, axis}, Center, lines, shape, color);
}

// Both slots return with ret 18h without touching either target on PC.
// @fnv 0x00c50370
void BSMultiBoundSphere::MakeDebugGeom(NiLines*, NiTriShape*, NiColorA) {}

// @fnv 0x00c61260
void BSMultiBoundCapsule::MakeDebugGeom(NiLines*, NiTriShape*, NiColorA) {}
