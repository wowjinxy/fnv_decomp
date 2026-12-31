// Exercise the native callbacks on a word stream. No scene, hard-coded
// function tables or fabricated child implementations.
namespace {
unsigned input[80], output[80], count;
unsigned bulkReads, bulkWrites;
unsigned read(NiBinaryStream* s, void* dst, unsigned n, unsigned* widths, unsigned components)
{
    assert((n == 4 || n == 12) && components == 1 && widths[0] == 4);
    const unsigned index = s->m_uiAbsoluteCurrentPos / 4;
    assert(index + n / 4 <= count);
    if (n == 12) { assert(index == 22); ++bulkReads; }
    memcpy(dst, input + index, n);
    return n;
}
unsigned write(NiBinaryStream* s, const void* data, unsigned n, unsigned* widths, unsigned components)
{
    assert((n == 4 || n == 12) && components == 1 && widths[0] == 4);
    const unsigned index = s->m_uiAbsoluteCurrentPos / 4;
    assert(index + n / 4 <= 80);
    if (n == 12) { assert(index == 22); ++bulkWrites; }
    memcpy(output + index, data, n);
    return n;
}
void word(unsigned value) { input[count++] = value; }
void scalar(float x) { memcpy(&input[count++], &x, 4); }
void sphere(float x, float radius)
{
    word(0);
    scalar(x); scalar(2); scalar(-3); scalar(radius);
}
NiSphere& payload(NiBoundingVolume* p)
{
    assert(p && p->F3() == 0 && p->WhichObjectIntersect() == 0);
    return static_cast<NiSphereBV*>(p)->m_kSphere;
}

void checkSphereContact()
{
    FnvCollision::Callback entries[36]{};
    installContact(entries);
    NiSphereBV a, b;
    a.m_kSphere = {0,0,0,1};
    b.m_kSphere = {5,0,0,2};
    NiPoint3 v(1,2,0), w(-1,2,0), pt(7,8,9), n0(9,8,7), n1(8,7,6);
    float t = -1;
    auto hit = [&](float duration, bool normals) {
        return DispatchPairHandler(duration, &a, &v, &b, &w, &t, &pt, normals, &n0, &n1);
    };
    assert(!hit(0.99f, true));
    assert(t == -1 && pt.x == 7 && n0.x == 9 && n1.x == 8);
    assert(hit(1, false));
    assert(t == 1 && pt.x == 2 && pt.y == 2 && pt.z == 0 && n0.x == 9 && n1.x == 8);
    assert(hit(2, true));
    assert(t == 1 && n0.x == 1 && n1.x == -1 && n0.y == 0 && n1.y == 0);
    // Tangency (zero discriminant), then no real roots.
    b.m_kSphere.y = 3;
    assert(hit(3, true) && t == 2.5f && pt.x == 2.5f && pt.y == 6 && n0.y == 1 && n1.y == -1);
    b.m_kSphere.y = 4;
    assert(!hit(3, true) && t == 2.5f && pt.y == 6);
    b.m_kSphere = {0,0,0,2};
    assert(hit(1, false) && t == 0 && pt.x == 0 && n0.y == 1 && n1.y == -1);
    assert(hit(1, true) && n0.x == 1 && n1.x == -1 && n0.y == 0);
    b.m_kSphere.y = 2;
    assert(hit(1, true) && t == 0 && pt.y == 1 && n0.y == 1 && n1.y == -1);
    // EABF62 chooses the second surface on equal speeds, the first if
    // the second moves faster. Both paths ignore the normals flag.
    w = v;
    n0.y = n1.y = 77;
    assert(hit(1, false) && t == 0 && pt.y == 0 && n0.y == 1 && n1.y == -1);
    w.y = 3;
    n0.y = n1.y = 88;
    assert(hit(1, false) && t == 0 && pt.y == 1 && n0.y == 1 && n1.y == -1);
    FnvCollision::tables.find = nullptr;
}

void checkHalfContacts()
{
    using namespace FnvCollision;
    Callback pairs[36]{}, triangles[6]{};
    installHalf(pairs, triangles);
    NiPoint3 zero(0,0,0), axis(1,0,0), w(3,2,0), point(9,9,9), n0(7,7,7), n1(8,8,8);
    NiHalfSpaceBV h(zero, axis);
    NiCapsuleBV cap;
    float t = -1;
    auto contact = [&](float duration, bool normals) {
        return DispatchPairHandler(duration, &h, &axis, &cap, &w, &t, &point, normals, &n0, &n1);
    };
    cap.m_kCenter = NiPoint3(-.5f,13,1);
    cap.m_kCapsule = {{NiPoint3(-2,1,0), NiPoint3(4,6,0)}, 1};
    assert(contact(0,false) && t == 0 && point.x == 0 && point.y == 4 && n0.x == 7 && n1.x == 8);
    auto& s = cap.m_kCapsule.segment;
    s = {NiPoint3(-1,2,0), NiPoint3(0,6,0)};
    assert(contact(0,true) && t == 0 && point.x == 0 && point.y == 13 && point.z == 1);
    assert(n0.x == -1 && n1.x == 1);
    s.direction.x = -2;
    assert(contact(0,true) && point.x == 0 && point.y == 2);
    s.origin.x = -3; s.direction.x = 2;
    assert(contact(0,true) && point.x == 0 && point.y == 8);
    s.direction.x = -1;
    assert(!contact(.99f,true) && t == 0 && point.y == 8);
    assert(contact(1,true) && t == 1 && point.x == 1 && point.y == 4);
    s.origin.x = -4; s.direction.x = 1;
    assert(contact(1,false) && t == 1 && point.x == 1 && point.y == 10);
    s.origin.x = -3; s.direction.x = 0;
    assert(DispatchPairHandler(2, &cap, &w, &h, &axis, &t, &point, true, &n0, &n1));
    assert(t == 1 && point.x == 1 && point.y == 7 && n0.x == 1 && n1.x == -1);

    NiPoint3 a(-4,4,0), b(-2,7,0), c(-2,11,1);
    auto tri = [&](float duration, bool normals) {
        return NiBoundingVolume_FindTriIntersect(duration,&h,&axis,&a,&b,&c,&w,
                                                  &t,&point,normals,&n0,&n1);
    };
    assert(!tri(.99f,true) && t == 1 && point.y == 7 && n0.x == 1);
    assert(tri(2,false) && t == 1 && point.x == 4 && point.y == 11 && n0.x == 1 && n1.x == -1);
    assert(tri(1,true) && t == 1 && point.x == 1 && point.y == 9 && n0.x == -1 && n1.x == 1);
    c.x = -1;
    assert(tri(1,true) && t == .5f && point.y == 13 && point.z == 1);
    a.x = -1;
    assert(tri(1,true) && t == .5f && point.y == 6);
    w = zero;
    assert(!tri(2,false) && !contact(2,false) && point.y == 6);
    c.x = 2;
    assert(tri(0,true) && t == 0 && point.x == 2 && point.y == 11);
    b.x = 0;
    assert(tri(0,true) && point.y == 7);
    a.x = 1;
    assert(tri(0,true) && point.x == 1 && point.y == 4);
    tables.find = tables.triangleFind = nullptr;
}

void checkBoxSweeps()
{
    using namespace FnvCollision;
    Callback entries[36]{};
    installBox(entries);
    NiPoint3 zero(0,0,0), dx(1,0,0), dy(0,1,0), dz(0,0,1), left(-1,0,0);
    NiBoxBV box;
    NiBox rotated{NiPoint3(10,20,30), {dy,left,dz}, {1,2,3}};
    NiPoint3 exterior(14,22,26);
    float t=-1,x=-1,y=-1,z=-1;
    assert(PointBox(&exterior,&rotated,&x,&y,&z) == 6 && x == 1 && y == -2 && z == -3);
    auto dist = [&](NiPoint3 origin, NiPoint3 delta) {
        NiSegment seg{origin,delta};
        return SegmentBox(&seg,&box.m_kBox,&t,&x,&y,&z);
    };
    assert(dist({3,2,0},{-8,0,0}) == 1 && t == .5f && x == -1 && y == 1 && z == 0);
    assert(dist({3,0,0},dx) == 4 && t == 0 && x == 1);
    assert(dist({3,0,0},left) == 1 && t == 1 && x == 1);
    assert(dist({-3,-3,0},{8,8,0}) == 0 && t == .5f && x == 1 && y == 1);
    assert(dist({-3,-3,-3},{8,8,8}) == 0 && t == .5f && x == 1 && y == 1 && z == 1);
    assert(dist({3,2,0},zero) == 5 && t == 0 && x == 1 && y == 1);
    NiSphereBV sphere;
    sphere.m_kSphere = {4,0,0,1};
    assert(!NiBoundingVolume_TestIntersect(.99f,&box,&dx,&sphere,&left));
    assert(NiBoundingVolume_TestIntersect(1,&sphere,&left,&box,&dx));
    assert(!NiBoundingVolume_TestIntersect(10,&box,&dx,&sphere,&dx));

    BoxSphereQuery ball(box,sphere,1,.001f,.0001f,32);
    assert(ball.Evaluate(dx,left,1) == 0);
    assert(ball.axis[0] == 1 && ball.axis[1] == 0 && ball.axis[2] == 0 && sphere.m_kSphere.m_kCenter == 4);
    NiCapsuleBV capsule;
    capsule.m_kCapsule = {{NiPoint3(4,0,0), dy}, .5f};
    BoxCapsuleQuery cap(box,capsule,1,.001f,.0001f,32);
    assert(cap.Evaluate(dx,left,1) == 3);
    assert(cap.axis[0] == 1 && cap.axis[1] == 1 && cap.axis[2] == 0);
    assert(box.m_kBox.center.x == 0 && capsule.m_kCapsule.segment.origin.x == 4);

    Callback finds[36]{};
    installBoxFind(finds);
    NiPoint3 point(7,7,7), n0(4,4,4), n1(3,3,3);
    auto find = [&](NiBoundingVolume& other, NiPoint3& a, NiPoint3& b, float dt, bool normals=true) {
        return DispatchPairHandler(dt,&box,&a,&other,&b,&t,&point,normals,&n0,&n1);
    };
    // EA2030 first uses the center, even if the cached segment is elsewhere.
    capsule.m_kCenter = dx;
    assert(NiBoundingVolume_TestIntersect(0,&box,&zero,&capsule,&zero));
    assert(!find(capsule,zero,zero,0) && t == FLT_MAX && point.x == 7);
    capsule.m_kCenter = NiPoint3(4,.5f,0);
    assert(!NiBoundingVolume_TestIntersect(1,&box,&dx,&capsule,&left));
    assert(NiBoundingVolume_TestIntersect(1.25f,&capsule,&left,&box,&dx));
    assert(find(capsule,dx,left,1.25f,false) && n0.x == 4 && n1.x == 3);
    assert(find(capsule,dx,left,1.25f) && std::fabs(t-1.25f) < .0001f);
    assert(point.x == 1+t && point.y == 1 && n0.x == 1 && n0.y == 0 && n1.x == -1);
    assert(!find(sphere,dx,left,.99f) && t == FLT_MAX);
    assert(find(sphere,dx,left,1) && std::fabs(t-1) < .0001f && point.x == 1+t && n0.x == 1);
    sphere.m_kSphere = {1.5f,0,0,1};
    assert(find(sphere,dx,zero,1) && t == 0 && point.x == .5f && n0.x == 1);
    assert(find(sphere,zero,dx,1) && t == 0 && point.x == 1 && n0.x == 1);
    assert(find(sphere,dx,left,1) && t == 0 && point.x == .75f && n1.x == -1);
    NiPoint3 diagonal = BoxFaceNormal(box.m_kBox,1,-1,0,zero);
    assert(std::fabs(diagonal.x - .70710678f) < .00001f && diagonal.x == -diagonal.y);
    assert(BoxFaceNormal(box.m_kBox,1,1,0,NiPoint3(1,FLT_EPSILON,0)).y == 0);
    assert(BoxFaceNormal(box.m_kBox,1,0,0,dy).x == 0);
    assert(BoxFaceNormal(rotated,0,1,0,zero).x == -1);
    tables.find = nullptr;
    NiBox second = box.m_kBox;
    second.center.x = 4;
    NiPoint3 pt(4,.995f,0);
    // Original query is inside second. Retesting the first clamp result
    // would incorrectly move x back to 3.
    float duration = 1;
    ClampPositionToBoxes(1,&box.m_kBox,&zero,&second,&zero,&duration,&pt);
    assert(pt.x == 1 && pt.y == 1);
    box.m_kBox.extents[0] = 0;
    sphere.m_kSphere = {.1f,0,0,.1f};
    assert(!NiBoundingVolume_TestIntersect(1,&box,&zero,&sphere,&zero));
    sphere.m_kSphere.m_kCenter = 0;
    assert(NiBoundingVolume_TestIntersect(1,&box,&zero,&sphere,&zero));
    tables.test = nullptr;
}

void checkBoxContact()
{
    using namespace FnvCollision;
    Callback entries[36]{};
    installBoxFind(entries);
    NiBoxBV a, b;
    NiPoint3 dx(1,0,0), left(-1,0,0), point(7,8,9), n0(4,5,6), n1(3,2,1);
    float time = -1;
    auto hit = [&](float duration, bool normals) {
        return DispatchPairHandler(duration,&a,&dx,&b,&left,&time,&point,normals,&n0,&n1);
    };
    b.m_kBox.center.x = 4;
    assert(!hit(.99f,true) && time == 0 && point.x == 7 && n0.x == 4 && n1.x == 3);
    assert(hit(1,false) && time == 1 && point.x == 2 && point.y == 0 && point.z == 0);
    assert(n0.x == 4 && n1.x == 3);
    assert(hit(2,true) && time == 1 && point.x == 2 && n0.x == 1 && n1.x == -1);
    b.m_kBox.center.x = -4;
    assert(!hit(1,true) && time == 0 && point.x == 2);
    b.m_kBox.center.x = 0;
    assert(hit(0,true) && time == 0 && point.x == 0 && n0.x == 1 && n1.x == -1);
    b.m_kBox.center = NiPoint3(0,.75f,1);
    assert(hit(0,true) && point.y == .375f && point.z == .5f);
    assert(std::fabs(n0.y - .6f) < .00001f && std::fabs(n1.z + .8f) < .00001f);
    // Local Y axes exchanged with X. Same world-space separation.
    b.m_kBox.axes[0] = NiPoint3(0,1,0);
    b.m_kBox.axes[1] = left;
    b.m_kBox.center = NiPoint3(5,0,0);
    b.m_kBox.extents[1] = 2;
    assert(hit(1,true) && time == 1 && point.x == 2 && n0.x == 1);
    tables.find = nullptr;
}

void checkCapsulePairs()
{
    using namespace FnvCollision;
    Callback entries[36]{};
    Callback finds[36]{};
    installCapsulePairs(entries, finds);
    NiPoint3 zero = NiPoint3::ZERO, dx(2,0,0), dy(0,2,0);
    const NiSegment line{zero,dx};
    float r = -3, s = -4, t = -5;
    assert(PointSegment(NiPoint3(1,3,0), line, r) == 9 && r == 0.5f);
    assert(PointSegment(NiPoint3(-1,0,0), line, r) == 1 && r == 0);
    assert(PointSegment(NiPoint3(3,0,0), line, r) == 1 && r == 1);
    assert(PointSegment(dx, {zero,zero}, r) == 4 && r == 0);
    assert(SegmentSegment(line, {NiPoint3(1,-1,2),dy}, r,s) == 4 && r == .5f && s == .5f);
    assert(SegmentSegment(line, {NiPoint3(4,1,0),dx}, r,s) == 5 && r == 1 && s == 0);
    assert(PointParallelogram(NiPoint3(1,0,1), {zero,dx,zero}, s,t) == 1 && s == .5f && t == 0);
    // Both coordinates are 3/4. A triangle would not contain the hit.
    assert(SegmentParallelogram({NiPoint3(1.5f,1.5f,-1),NiPoint3(0,0,2)}, {zero,dx,dy}, r,s,t) == 0);
    assert(r == .5f && s == .75f && t == .75f);

    NiCapsuleBV a,b;
    a.m_kCapsule = {line, .5f};
    b.m_kCapsule = {{NiPoint3(0,3,0),dx}, .5f};
    NiSphereBV ball;
    ball.m_kSphere = {1,1,0,.5f};
    assert(NiBoundingVolume_TestIntersect(1, &ball, &dy, &a, &dy));
    ball.m_kSphere.y = 3;
    assert(!NiBoundingVolume_TestIntersect(0, &a, &dy, &ball, &zero));
    assert(!NiBoundingVolume_TestIntersect(.99f, &a, &dy, &ball, &zero));
    assert(NiBoundingVolume_TestIntersect(1, &a, &dy, &ball, &zero));
    assert(!NiBoundingVolume_TestIntersect(1, &a, &dy, &b, &dy));
    assert(!NiBoundingVolume_TestIntersect(.99f, &a, &dy, &b, &zero));
    assert(NiBoundingVolume_TestIntersect(1, &a, &dy, &b, &zero));
    NiPoint3 point(8,8,8), n0(7,7,7), n1(6,6,6);
    float time = -1;
    auto find = [&](NiBoundingVolume& second, float duration, NiPoint3& velocity, bool normals=true) {
        return DispatchPairHandler(duration,&a,&dy,&second,&velocity,&time,&point,normals,&n0,&n1);
    };
    NiBoundingVolume* targets[] = {&ball, &b};
    for (auto* target : targets)
    {
        assert(!find(*target,1,dy) && time == FLT_MAX);
        assert(!find(*target,.99f,zero) && time == FLT_MAX);
        assert(find(*target,1,zero,false) && fabsf(time - 1) < .0001f);
        assert(n0.x == 7 && n1.y == 6);
        assert(fabsf(point.y - 2.5f) < .0002f);
        NiPoint3 other(0,-2,0);
        assert(find(*target,1,other) && fabsf(time - .5f) < .0001f);
        assert(fabsf(point.y - 1.5f) < .0002f && n0.y == 1 && n1.y == -1);
        n0.x = 7; n1.y = 6;
    }
    assert(DispatchPairHandler(1,&ball,&zero,&a,&dy,&time,&point,true,&n0,&n1));
    assert(n0.y == -1 && n1.y == 1 && point.x == 1);
    ball.m_kSphere.m_fRadius = b.m_kCapsule.radius = 1.5f;
    ball.m_kSphere.y = b.m_kCapsule.segment.origin.y = 1.5f;
    for (auto* target : targets)
        assert(find(*target,0,zero) && time == 0 && point.y == .75f && n0.y == 1);
    ball.m_kSphere.y = b.m_kCapsule.segment.origin.y = 0;
    for (auto* target : targets)
        assert(find(*target,0,zero) && point.y == 0 && n0.z == 1 && n1.z == -1);
    assert(line.GetPoint(1.5f).x == 3 && line.GetPoint(-.5f).x == -1);
    assert(a.m_kCapsule.segment.origin.y == 0);
    b.m_kCapsule.radius = .5f;
    b.m_kCapsule.segment.origin.y = 1;
    assert(NiBoundingVolume_TestIntersect(1, &a, &dy, &b, &dy));
    tables.test = nullptr;
    tables.find = nullptr;
}

void checkTriangleSweeps()
{
    using namespace FnvCollision;
    Callback entries[6]{};
    Callback finds[6]{};
    installSweeps(entries, finds);
    NiPoint3 p(0,0,0), x(4,0,0), y(0,4,0), down(0,0,-2), up(0,0,2);
    FnvCollision::Triangle tri{p,x,y};
    float r, s, t;
    assert(PointTriangle(NiPoint3(1,1,2), tri, s,t) == 4 && s == .25f && t == .25f);
    assert(PointTriangle(NiPoint3(3,3,0), tri, s,t) == 2 && s == .5f && t == .5f);
    assert(SegmentTriangle({NiPoint3(1,1,1),down}, tri, r,s,t) == 0);
    assert(r == .5f && s == .25f && t == .25f);
    NiSphereBV ball;
    NiCapsuleBV cap;
    auto hit = [&](NiBoundingVolume& shape, NiPoint3& velocity, float duration) {
        return NiBoundingVolume_TestTriIntersect(duration, &shape, &velocity, &p, &x, &y, &p);
    };
    ball.m_kSphere = {1,1,3,1};
    assert(!hit(ball,p,1) && !hit(ball,down,.99f) && hit(ball,down,1));
    ball.m_kSphere = {3,3,0,1};
    assert(!hit(ball,p,1));
    ball.m_kSphere = {0,0,.1f,.1f};
    // EAC3D0 keeps the radius product wider than the returned float.
    assert(!hit(ball,p,1));
    cap.m_kCenter = NiPoint3(1,1,3);
    cap.m_fExtent = 1.5f;
    cap.UpdateSegment();
    assert(!hit(cap,p,1) && !hit(cap,up,1) && !hit(cap,down,.99f) && hit(cap,down,1));
    cap.m_kCenter.z = -3;
    cap.UpdateSegment();
    assert(!hit(cap,down,1) && hit(cap,up,1));
    cap.m_kCenter.z = 1;
    cap.UpdateSegment();
    assert(hit(cap,p,1));

    ball.m_kSphere = {1,1,3,1};
    SphereTriangle sphereQuery(ball,p,x,y,1,.001f,.0001f,32);
    assert(sphereQuery.state == Intersector::Initial && sphereQuery.time == FLT_MAX);
    assert(sphereQuery.normal.x == FLT_MAX && sphereQuery.point.z == FLT_MAX);
    assert(sphereQuery.u == FLT_MAX && sphereQuery.v == FLT_MAX);
    assert(sphereQuery.Evaluate(p,up,1) == 0);
    assert(sphereQuery.u == .25f && sphereQuery.v == .25f);
    cap.m_kCenter = NiPoint3(1,1,4);
    cap.m_kAxis = NiPoint3(0,0,1);
    cap.m_fExtent = 2;
    cap.UpdateSegment();
    FnvCollision::CapsuleTriangle capQuery(cap,p,x,y,1,.001f,.0001f,32);
    assert(capQuery.Evaluate(down,p,1) == 0);
    assert(capQuery.u == .25f && capQuery.v == .25f && cap.m_kCapsule.segment.origin.z == 3);

    NiPoint3 point(9,9,9), n0(8,8,8), n1(7,7,7);
    float time;
    auto contact = [&](NiBoundingVolume& shape, NiPoint3& v, NiPoint3& w, float d, bool normals=true) {
        time = -1;
        return NiBoundingVolume_FindTriIntersect(d, &shape, &v, &p, &x, &y, &w, &time,
            &point, normals, normals ? &n0 : nullptr, normals ? &n1 : nullptr);
    };
    NiPoint3 slow(0,0,-.01f);
    NiBoundingVolume* shapes[] = {&ball, &cap};
    for (auto* shape : shapes)
    {
        assert(!contact(*shape,p,p,1) && time == -1);
        assert(!contact(*shape,up,p,1) && time == -1);
        assert(!contact(*shape,slow,p,.09f) && time == -1);
        assert(!contact(*shape,slow,p,.1f) && time == FLT_MAX);
        assert(!contact(*shape,down,p,.99f) && time == FLT_MAX);
        assert(contact(*shape,down,p,1,false) && fabsf(time - 1) < .0001f);
        assert(point.x == 1 && point.y == 1 && point.z == 0);
        assert(contact(*shape,p,up,2) && fabsf(time - 1) < .0001f);
        assert(fabsf(point.z - 2*time) < .0001f && n0.z == -1 && n1.z == 1);
    }
    assert(cap.m_kCenter.z == 4 && ball.m_kSphere.z == 3 && p.z == 0);
    ball.m_kSphere.z = -3;
    assert(!contact(ball,up,p,.9f) && time == -1);
    assert(contact(ball,up,p,1) && n0.z == -1 && n1.z == 1);
    ball.m_kSphere.z = .75f;
    cap.m_kCenter.z = 1.75f;
    cap.UpdateSegment();
    for (auto* shape : shapes)
    {
        assert(contact(*shape,p,p,0) && time == 0 && n1.z == 1 && n0.z == -1);
        assert(point.x == 1 && point.y == 1 && point.z == 0);
    }
    Intersector& base = sphereQuery;
    base.Test(p,p);
    assert(base.state == Intersector::Overlap && base.time == 0);
    ball.m_kSphere.z = 1;
    base.Test(p,p);
    assert(base.state == Intersector::Contact && base.time == 0);
    ball.m_kSphere.z = 3;
    base.Test(up,up);
    assert(base.state == Intersector::Miss && base.time == FLT_MAX);
    tables.triangleFind = nullptr;
    tables.triangleTest = nullptr;
}
}

int main()
{
    install();
    checkSphereContact();
    checkHalfContacts();
    checkBoxSweeps();
    checkBoxContact();
    checkCapsulePairs();
    checkTriangleSweeps();
    // Only the real stream's I/O fields are used. Use the header offsets;
    // this test supplies the storage and callbacks, not a NIF container.
    alignas(NiStream) unsigned char buffer[sizeof(NiStream)]{};
    alignas(NiBinaryStream) unsigned char buffers[2][sizeof(NiBinaryStream)]{};
    auto& stream = *reinterpret_cast<NiStream*>(buffer);
    auto* in = stream.m_pkIstr = reinterpret_cast<NiBinaryStream*>(buffers[0]);
    auto* out = stream.m_pkOstr = reinterpret_cast<NiBinaryStream*>(buffers[1]);
    in->m_pfnRead = read;
    out->m_pfnWrite = write;

    word(4); word(5);
    sphere(-1, 4);
    word(6); // no callback
    word(3);
    for (unsigned i = 1; i <= 12; ++i)
        scalar(float(i));
    word(~0u);
    word(4); word(1);
    sphere(11, 7);
    const unsigned stop = count;
    sphere(17, 2.599f);

    auto* p = NiBoundingVolume::CreateFromStream(stream);
    assert(p && p->F3() == 4 && p->WhichObjectIntersect() == 0);
    assert(in->m_uiAbsoluteCurrentPos == stop * 4);
    auto& children = static_cast<NiUnionBV*>(p)->m_kBoundingVolume;
    assert(children.m_usSize == 3 && children.m_usESize == 3 && children.m_usMaxSize == 3);
    auto& legacy = payload(children.m_pBase[1]);
    assert(legacy.m_kCenter == 1 && legacy.y == 2 && legacy.z == 3 && legacy.m_fRadius == 12);
    assert(children.m_pBase[2]->F3() == 4);
    auto* last = NiBoundingVolume::CreateFromStream(stream);
    assert(payload(last).m_kCenter == 17 && in->m_uiAbsoluteCurrentPos == count * 4);

    p->SaveBinary(stream);
    assert(out->m_uiAbsoluteCurrentPos == 19 * 4);
    assert(output[0] == 4 && output[1] == 3);
    assert(!memcmp(input + 2, output + 2, 20));
    assert(output[7] == 0 && !memcmp(input + 9, output + 8, 12));
    assert(output[11] == input[20] && !memcmp(input + stop - 7, output + 12, 28));

    auto* copy = p->Clone();
    assert(copy && copy->IsEqual(*p) && !copy->IsDifferent(p));
    assert(!copy->IsEqual(*last) && !last->IsEqual(*copy));
    auto* world = p->v6();
    auto& other = static_cast<NiUnionBV*>(world)->m_kBoundingVolume;
    assert(payload(other.m_pBase[1]).m_fRadius == 1 && world->IsDifferent(p));
    SphereBVTransform t = {{{{0,-1,0},{1,0,0},{0,0,1}}}, {30,40,50}, -2};
    world->v5(p, &t);
    auto& moved = payload(other.m_pBase[1]);
    assert(moved.m_kCenter == 34 && moved.y == 38 && moved.z == 44 && moved.m_fRadius == -24);
    assert(legacy.m_fRadius == 12);
    auto* oldChild = other.m_pBase[1];
    world->Copy(*last); // wrong type: no change
    assert(other.m_pBase[1] == oldChild);
    world->Copy(*p);
    assert(world->IsEqual(*p));
    legacy.m_fRadius = 5;
    assert(copy->IsDifferent(p) && world->IsDifferent(p) && world->IsEqual(*copy));

    auto* group = static_cast<NiUnionBV*>(copy);
    auto& a = group->m_kBoundingVolume;
    group->m_uiWhichObjectIntersect = 2;
    assert(copy->WhichObjectIntersect() == 2);
    auto* saved = a.m_pBase[1];
    a.SetAt(1, nullptr);
    assert(a.m_usESize == 2 && a.m_usSize == 3);
    assert(a.AddFirstEmpty(nullptr) == ~0u && a.AddFirstEmpty(saved) == 1);
    assert(a.m_usESize == 3 && a.m_usSize == 3);
    auto** storage = a.m_pBase;
    assert(FnvMemory::Size(saved) && FnvMemory::Size(storage));
    group->NiUnionBV_RemoveAllBoundingVolumes();
    assert(!FnvMemory::Size(saved) && a.m_pBase == storage && a.m_usSize == 0 && a.m_usESize == 0);
    group->NiUnionBV_RemoveAllBoundingVolumes();
    delete copy;
    assert(!FnvMemory::Size(storage) && !FnvMemory::Size(copy));
    delete last;
    delete world;
    delete p;
    assert(!FnvMemory::Size(last) && !FnvMemory::Size(world) && !FnvMemory::Size(p));

    // Slot 5: raw plane and center survive streaming. Cloning normalizes
    // and copies the center; copying only normalizes the plane.
    count = in->m_uiAbsoluteCurrentPos = out->m_uiAbsoluteCurrentPos = 0;
    word(5);
    scalar(0); scalar(0); scalar(-2); scalar(12);
    scalar(19); scalar(21); scalar(23);
    auto* h = static_cast<NiHalfSpaceBV*>(NiBoundingVolume::CreateFromStream(stream));
    assert(h->F3() == 5 && h->m_kHalfSpacePlane.z == -2 && h->m_kCenter.z == 23);
    h->SaveBinary(stream);
    assert(in->m_uiAbsoluteCurrentPos == 32 && out->m_uiAbsoluteCurrentPos == 32);
    assert(!memcmp(input, output, 32));
    auto* c = static_cast<NiHalfSpaceBV*>(h->Clone());
    assert(c->m_kHalfSpacePlane.z == -1 && c->m_kHalfSpacePlane.m_fConstant == 6);
    assert(c->m_kCenter.x == 19 && c->m_kCenter.y == 21 && c->m_kCenter.z == 23);
    auto* w = static_cast<NiHalfSpaceBV*>(h->v6());
    assert(w->m_kHalfSpacePlane.y == 1 && w->m_kHalfSpacePlane.m_fConstant == 0);
    w->Copy(*h);
    assert(w->m_kCenter.z == 0 && w->IsEqual(*c) && w->IsDifferent(h));
    AffineMatrix transform = {1,0,0,0,0,-1,0,1,0,4,5,6,-2};
    w->v5(c, &transform);
    assert(w->m_kHalfSpacePlane.y == 1 && w->m_kHalfSpacePlane.m_fConstant == -7);
    assert(!w->m_kCenter.x && !w->m_kCenter.y && !w->m_kCenter.z);
    delete w;
    delete c;
    delete h;
    assert(!FnvMemory::Size(w) && !FnvMemory::Size(c) && !FnvMemory::Size(h));

    // Two adjacent shapes: the cached segment is never streamed, and
    // the box transfers all three extents in one 12-byte operation.
    count = in->m_uiAbsoluteCurrentPos = out->m_uiAbsoluteCurrentPos = 0;
    word(2);
    scalar(3); scalar(4); scalar(5);
    scalar(2); scalar(-1); scalar(0);
    scalar(2); scalar(5);
    word(1);
    for (int i = 1; i <= 15; ++i)
        scalar(float(i));
    auto* cap = static_cast<NiCapsuleBV*>(NiBoundingVolume::CreateFromStream(stream));
    assert(cap->F3() == 2 && in->m_uiAbsoluteCurrentPos == 36);
    auto& seg = cap->m_kCapsule.segment;
    assert(seg.origin.x == 9 && seg.origin.y == 1 && seg.origin.z == 5);
    assert(seg.direction.x == -12 && seg.direction.y == 6 && seg.direction.z == 0);
    auto* box = static_cast<NiBoxBV*>(NiBoundingVolume::CreateFromStream(stream));
    assert(box->F3() == 1 && in->m_uiAbsoluteCurrentPos == 100 && bulkReads == 1);
    assert(!box->IsEqual(*cap) && !cap->IsEqual(*box));
    cap->SaveBinary(stream);
    box->SaveBinary(stream);
    assert(out->m_uiAbsoluteCurrentPos == 100 && bulkWrites == 1 && !memcmp(input, output, 100));

    auto* fresh = static_cast<NiCapsuleBV*>(cap->v6());
    assert(fresh->m_kAxis.x == 1 && fresh->m_fExtent == 1 && fresh->m_kCapsule.radius == 1);
    assert(!fresh->m_kCapsule.segment.direction.x && !fresh->m_kCapsule.segment.origin.x);
    seg.origin.x = 27;
    auto* clone = cap->Clone();
    fresh->Copy(*cap);
    assert(clone->IsEqual(*fresh) && cap->IsDifferent(clone));
    cap->UpdateSegment();
    assert(cap->IsEqual(*clone));
    seg.direction.z = -0.0f;
    cap->m_fExtent = 30;
    assert(cap->IsEqual(*clone)); // same cache, different untested fields
    cap->m_kCapsule.radius = -5;
    assert(cap->IsDifferent(clone));
    NiTransform tr;
    static_assert(sizeof(tr) == sizeof(t));
    memcpy(&tr, &t, sizeof(tr));
    fresh->v5(clone, &tr);
    assert(fresh->m_kCenter.x == 38 && fresh->m_kCenter.y == 34 && fresh->m_kCenter.z == 40);
    assert(fresh->m_kAxis.x == 1 && fresh->m_kAxis.y == 2);
    assert(fresh->m_kCapsule.radius == -10 && fresh->m_fExtent == -4);
    assert(fresh->m_kCapsule.segment.origin.x == 32 && fresh->m_kCapsule.segment.direction.y == 24);

    auto* blank = static_cast<NiBoxBV*>(box->v6());
    auto& b = blank->m_kBox;
    assert(!b.center.y && b.axes[0].x == 1 && b.axes[1].y == 1 && b.axes[2].z == 1);
    assert(b.extents[0] == 1 && b.extents[1] == 1 && b.extents[2] == 1);
    auto* savedBox = box->Clone();
    blank->Copy(*box);
    assert(blank->IsEqual(*box) && savedBox->IsEqual(*box));
    b.axes[1].z = 0;
    assert(blank->IsDifferent(box));
    blank->v5(box, &tr);
    assert(b.center.x == 34 && b.center.y == 38 && b.center.z == 44);
    assert(b.axes[0].x == -5 && b.axes[1].y == 7 && b.axes[2].z == 12);
    assert(b.extents[0] == -26 && b.extents[1] == -28 && b.extents[2] == -30);
    assert(savedBox->IsEqual(*box));
    delete blank;
    delete savedBox;
    delete box;
    delete fresh;
    delete clone;
    delete cap;
    assert(!FnvMemory::Size(blank) && !FnvMemory::Size(savedBox) && !FnvMemory::Size(box));
    assert(!FnvMemory::Size(fresh) && !FnvMemory::Size(clone) && !FnvMemory::Size(cap));

    // E9C850: point counts are unsigned shorts. Flat data uses the
    // mean, not the AABB midpoint; only zero dimensions get the 0.1 pad.
    const auto convert = FnvCollision::tables.toBox;
    const NiPoint3 line[] = {{1,4,3}, {2,4,3}, {9,4,3}};
    assert(!convert(0, line) && !convert(3, nullptr));
    box = static_cast<NiBoxBV*>(convert(3, line));
    assert(box->F3() == 1 && FnvMemory::Size(box) >= sizeof(NiBoxBV));
    const auto& flat = box->m_kBox;
    assert(flat.center.x == 4 && flat.center.y == 4 && flat.center.z == 3);
    assert(flat.axes[0].x == 1 && flat.axes[1].y == 1 && flat.axes[2].z == 1);
    assert(flat.extents[0] == 4 && flat.extents[1] == 0.1f && flat.extents[2] == 0.1f);
    delete box;
    assert(!FnvMemory::Size(box));

    // All three ranges are nonzero. Mean (1,0,0) produces a diagonal
    // matrix through the game's center-product loop, not a covariance.
    const NiPoint3 corners[] = {{-1,-3,-4}, {3,3,4}};
    box = static_cast<NiBoxBV*>(convert(2, corners));
    const auto& full = box->m_kBox;
    assert(full.center.x == 1 && full.center.y == 0 && full.center.z == 0);
    assert(full.axes[0].x == 1 && full.axes[1].y == 1 && full.axes[2].z == 1);
    assert(full.extents[0] == 2 && full.extents[1] == 3 && full.extents[2] == 4);
    delete box;
    assert(!FnvMemory::Size(box));
}
