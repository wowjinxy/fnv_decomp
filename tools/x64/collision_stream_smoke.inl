// Exercise the native callbacks on a word stream. No scene, hard-coded
// function tables or fabricated child implementations.
namespace {
unsigned input[80], output[80], count;
unsigned read(NiBinaryStream* s, void* dst, unsigned n, unsigned* widths, unsigned components)
{
    assert(n == 4 && components == 1 && widths[0] == 4);
    const unsigned index = s->m_uiAbsoluteCurrentPos / 4;
    assert(index < count);
    memcpy(dst, input + index, 4);
    return 4;
}
unsigned write(NiBinaryStream* s, const void* data, unsigned n, unsigned* widths, unsigned components)
{
    assert(n == 4 && components == 1 && widths[0] == 4);
    const unsigned index = s->m_uiAbsoluteCurrentPos / 4;
    assert(index < 80);
    memcpy(output + index, data, 4);
    return 4;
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
}

int main()
{
    install();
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
}
