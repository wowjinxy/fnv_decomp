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
