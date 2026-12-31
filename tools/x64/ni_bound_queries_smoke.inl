#include <initializer_list>

static void coordinates(NiPoint3& p, float x, float y, float z)
{
    p.x = x;
    p.y = y;
    p.z = z;
}

static void checkBoundQueries()
{
    BSMultiBoundAABB box;
    BSMultiBoundOBB rotated;
    BSMultiBoundSphere sphere;
    BSMultiBoundCapsule capsule;
    coordinates(box.Center, 10, 20, 30);
    coordinates(box.HalfExtents, 3, 4, 12);
    rotated.Center = sphere.Center = box.Center;
    rotated.HalfExtents = box.HalfExtents;
    sphere.Radius = 3;
    float turn[3][3] = {{0,-1,0},{1,0,0},{0,0,1}};
    std::memcpy(rotated.axis, turn, sizeof(turn));
    struct {
        unsigned before = 0x12345678;
        NiBound output;
        unsigned after = 0x87654321;
    } guard;
    for (BSMultiBoundShape* shape : std::initializer_list<BSMultiBoundShape*>{
             &box, &rotated, &sphere, &capsule}) {
        auto& out = guard.output;
        coordinates(out.m_kCenter, 11, 22, 33);
        out.m_fRadius = 99;
        shape->GetNiBound(out);
        assert(guard.before == 0x12345678 && guard.after == 0x87654321);
        const bool skipped = shape == &capsule;
        assert(out.m_kCenter.x == (skipped ? 11 : 10) && out.m_kCenter.y == (skipped ? 22 : 20));
        assert(out.m_kCenter.z == (skipped ? 33 : 30));
        assert(out.m_fRadius == (skipped ? 99 : shape == &sphere ? 3 : 13));
        NiBound target;
        target.m_fRadius = 1;
        coordinates(target.m_kCenter, 12, 20, 30);
        assert(shape->CheckBound(target) == (skipped ? 0 : 2));
        target.m_kCenter.x = 14;
        assert(shape->CheckBound(target) == (skipped ? 0 : 1));
        target.m_kCenter.x = 14.5f;
        assert(shape->CheckBound(target) == (shape == &rotated ? 1 : 0));
        target.m_kCenter.x = 10;
        target.m_kCenter.z = std::numeric_limits<float>::quiet_NaN();
        assert(shape->CheckBound(target) == 0);
    }
    NiBound target;
    coordinates(target.m_kCenter, 14, 20, 30);
    target.m_fRadius = -1;
    assert(box.CheckBound(target) == 2 && sphere.CheckBound(target) == 2);
    coordinates(rotated.Center, 1e6f, 1e6f, 0);
    coordinates(rotated.HalfExtents, 0.72f, 1, 1);
    const float k = 0.70710677f;
    rotated.axis[0][0] = rotated.axis[1][0] = rotated.axis[1][1] = k;
    rotated.axis[0][1] = -k;
    coordinates(target.m_kCenter, 1000001, 1e6f, 0);
    target.m_fRadius = 0;
    assert(rotated.CheckBound(target) == 0); // rounded projections differ by 0.75, not k
    rotated.HalfExtents.x = 0.75f;
    assert(rotated.CheckBound(target) == 2);
}

static void checkBoundFrustum()
{
    BSMultiBoundAABB box;
    BSMultiBoundOBB obb;
    BSMultiBoundSphere sphere;
    BSMultiBoundCapsule capsule;
    coordinates(box.Center, 10, 20, 30);
    coordinates(box.HalfExtents, 3, 4, 0);
    obb.Center = sphere.Center = box.Center;
    obb.HalfExtents = box.HalfExtents;
    const float turn[3][3] = {{0,-1,0},{1,0,0},{0,0,1}};
    std::memcpy(obb.axis, turn, sizeof turn);
    sphere.Radius = 3;
    NiFrustumPlanes planes;
    planes.m_uiActivePlanes = ~63u;
    auto& left = planes.m_akCullingPlanes[5];
    left.m_kNormal = 1;
    left.m_fConstant = 100;
    auto check = [&](BSMultiBoundShape& shape, bool some, bool all) {
        const auto saved = planes;
        assert(shape.WithinFrustum(planes) == some);
        assert(shape.CompletelyWithinFrustum(planes) == all);
        assert(!std::memcmp(&planes, &saved, sizeof planes));
    };
    check(sphere, true, true);
    check(box, true, true);
    check(obb, true, true);
    check(capsule, false, false);
    planes.m_uiActivePlanes |= 32;
    check(sphere, false, false);
    check(box, false, false);
    left.m_fConstant = 13;
    check(sphere, false, false); // external tangent
    check(box, true, false);    // on-plane corners are not negative
    left.m_fConstant = 14;
    check(box, false, false);
    check(obb, true, false);
    left.m_fConstant = 7;
    check(sphere, true, true);   // internal tangent
    check(box, true, true);
    check(obb, true, false);
    left.m_fConstant = 10;
    check(sphere, true, false);
    sphere.Radius = 0;
    check(sphere, false, false);
    check(capsule, false, false);
    auto& nearPlane = planes.m_akCullingPlanes[0];
    nearPlane.z = 1;
    nearPlane.m_fConstant = 31;
    planes.m_uiActivePlanes = 33;
    check(box, false, false);
    box.HalfExtents.z = 1;
    check(box, true, false);
    nearPlane.m_fConstant = 29;
    check(box, true, false); // outside the other plane
    planes.m_uiActivePlanes = 1;
    check(box, true, true);
    // PC box classification subtracts before rounding. The rounded dot for
    // the sphere is exactly 1, whereas the corner distance is -2^-26.
    coordinates(box.Center, 1, -0x1p-26f, 0);
    coordinates(box.HalfExtents, 0, 0, 0);
    sphere.Center = box.Center;
    sphere.Radius = 0x1p-27f;
    nearPlane.m_kNormal = nearPlane.y = nearPlane.m_fConstant = 1;
    nearPlane.z = 0;
    check(box, false, false);
    check(sphere, true, false);
}

static void checkBoundGeometry()
{
    NiPoint3 vertices[62];
    NiColorA colors[62];
    unsigned char flags[25];
    unsigned short indices[37];
    NiLinesData wire{{vertices, colors}, flags};
    NiTriShapeData mesh{{vertices + 25, colors + 25}, indices};
    NiLines lines;
    NiTriShape shape;
    lines.m_spModelData.m_pObject = &wire;
    shape.m_spModelData.m_pObject = &mesh;
    BSMultiBoundAABB box;
    BSMultiBoundOBB obb;
    BSMultiBoundSphere sphere;
    BSMultiBoundCapsule capsule;
    coordinates(box.Center, 9, -4, 17);
    coordinates(box.HalfExtents, 2, 3, 5);
    obb.Center = box.Center;
    obb.HalfExtents = box.HalfExtents;
    const float turn[3][3] = {{0,-1,0},{1,0,0},{0,0,1}};
    std::memcpy(obb.axis, turn, sizeof turn);
    NiColorA tint(0.25f, 0.5f, 0.75f, 0.125f);
    const char edges[] = "010213324546577604152637";
    const char faces[] = "231210576564726732405501604620371751";
    for (BSMultiBoundShape* target : std::initializer_list<BSMultiBoundShape*>{&box, &obb}) {
        for (auto& v : vertices) coordinates(v, 91, 92, 93);
        for (auto& c : colors) c = NiColorA(4,3,2,1);
        for (auto& f : flags) f = 0xfe;
        for (auto& n : indices) n = 0xfefe;
        coordinates(lines.m_kLocal.m_Translate, 0, 0, 0);
        coordinates(shape.m_kLocal.m_Translate, 0, 0, 0);
        target->MakeDebugGeom(&lines, &shape, tint);
        for (auto p : {lines.m_kLocal.m_Translate, shape.m_kLocal.m_Translate})
            assert(p.x == 9 && p.y == -4 && p.z == 17);
        for (unsigned i = 0; i < 62; ++i) {
            auto v = vertices[i];
            auto c = colors[i];
            if (i == 24 || i == 61) {
                assert(v.x == 91 && v.y == 92 && v.z == 93);
                assert(c.r == 4 && c.g == 3 && c.b == 2 && c.a == 1);
                continue;
            }
            const unsigned k = (i < 24 ? edges[i] : faces[i-25]) - '0';
            const float x = k&4 ? -2 : 2, y = k&2 ? -3 : 3;
            assert(v.x == (target == &obb ? -y : x) && v.y == (target == &obb ? x : y));
            assert(v.z == (k&1 ? -5 : 5));
            if (i < 24) {
                assert(c.r == 1 && c.g == 1 && c.b == 1 && c.a == 1);
                assert(flags[i] == (i%2 == 0));
            } else {
                assert(c.r == tint.r && c.g == tint.g && c.b == tint.b && c.a == tint.a);
                assert(indices[i-25] == i-25);
            }
        }
        assert(flags[24] == 0xfe && indices[36] == 0xfefe);
    }
    sphere.MakeDebugGeom(nullptr, nullptr, tint);
    capsule.MakeDebugGeom(nullptr, nullptr, tint);
}
