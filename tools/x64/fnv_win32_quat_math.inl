// Win32 NiQuatTransform. The stored quaternion is W,X,Y,Z despite the
// reconstructed field names; only X (offset 0x10) marks a missing rotation.
#include <cfloat>
#include <cstddef>
#include "NiQuatTransform.h"
#include "NiMatrix3.h"

static_assert(sizeof(NiQuatTransform) == 0x20 && offsetof(NiQuatTransform, qy) == 0x10 &&
              offsetof(NiQuatTransform, m_fScale) == 0x1c);

namespace
{
NiQuaternion RotationOf(const NiQuatTransform& t)
{
    return NiQuaternion(t.m_kRotate, t.qy, t.qz, t.qw);
}

// 00A6DC00: conjugate, not a division by the squared norm.
NiQuaternion ConjugateOf(const NiQuatTransform& t)
{
    return NiQuaternion(t.m_kRotate, -t.qy, -t.qz, -t.qw);
}

// 00A2BCF0: no normalization here. The reference-frame path needs the
// raw product; both composition paths subsequently call 00A38560.
NiQuaternion HamiltonProduct(const NiQuaternion& a, const NiQuaternion& b)
{
    const float w = a.m_fW, x = a.m_fX, y = a.m_fY, z = a.m_fZ;
    return NiQuaternion(
        w*b.m_fW - x*b.m_fX - y*b.m_fY - z*b.m_fZ,
        w*b.m_fX + x*b.m_fW + y*b.m_fZ - z*b.m_fY,
        w*b.m_fY + y*b.m_fW + z*b.m_fX - x*b.m_fZ,
        w*b.m_fZ + z*b.m_fW + x*b.m_fY - y*b.m_fX);
}

void StoreRotation(NiQuatTransform& dest, const NiQuaternion& q)
{
    dest.m_kRotate = q.m_fW;
    dest.qy = q.m_fX;
    dest.qz = q.m_fY;
    dest.qw = q.m_fZ;
}

void IdentityFrame(NiMatrix3& frame)
{
    for (unsigned i = 0; i < 3; ++i)
        for (unsigned j = 0; j < 3; ++j)
            frame.m_pEntry[i][j] = i == j ? 1.f : 0.f;
}

// On inversion, an invalid component writes only its marker, leaving the
// other destination fields alone. Read all inputs before in-place writes.
void InverseTransform(const NiQuatTransform& t, NiQuatTransform& dest, NiMatrix3* frame)
{
    const bool scaled = t.m_fScale != -FLT_MAX;
    dest.m_fScale = scaled ? 1.f / t.m_fScale : -FLT_MAX;
    if (t.qy != -FLT_MAX)
    {
        NiQuaternion rotation = ConjugateOf(t);
        StoreRotation(dest, rotation);
        if (frame)
            rotation.ToRotationMatrix(*frame);
    }
    else
    {
        dest.qy = -FLT_MAX;
        if (frame)
            IdentityFrame(*frame);
    }
    if (t.m_kTranslate == -FLT_MAX)
    {
        dest.m_kTranslate = -FLT_MAX;
        return;
    }
    const NiPoint3 negative(-t.m_kTranslate, -t.y, -t.z);
    if (!frame)
    {
        dest.m_kTranslate = negative.x;
        dest.y = negative.y;
        dest.z = negative.z;
        return;
    }
    const NiPoint3 position = *frame * negative;
    const float scale = scaled ? dest.m_fScale : 1.f;
    dest.m_kTranslate = position.x * scale;
    dest.y = position.y * scale;
    dest.z = position.z * scale;
}

NiQuatTransform ComposeTransforms(const NiQuatTransform& a, const NiQuatTransform& b, NiMatrix3* frame)
{
    NiQuatTransform result;
    float scale = 1.f;
    if (a.m_fScale != -FLT_MAX && b.m_fScale != -FLT_MAX)
    {
        result.m_fScale = a.m_fScale * b.m_fScale;
        if (frame)
            scale = result.m_fScale;
    }
    if (a.qy != -FLT_MAX && b.qy != -FLT_MAX)
    {
        NiQuaternion rotation = RotationOf(a);
        NiQuaternion product = HamiltonProduct(rotation, RotationOf(b));
        product.MakeUnitLength();
        StoreRotation(result, product);
        if (frame)
            rotation.ToRotationMatrix(*frame);
    }
    else if (frame)
        IdentityFrame(*frame);
    if (a.m_kTranslate != -FLT_MAX && b.m_kTranslate != -FLT_MAX)
    {
        const NiPoint3 offset(b.m_kTranslate, b.y, b.z);
        NiPoint3 delta = frame ? *frame * offset : offset;
        if (frame)
        {
            delta.x *= scale;
            delta.y *= scale;
            delta.z *= scale;
        }
        result.m_kTranslate = a.m_kTranslate + delta.x;
        result.y = a.y + delta.y;
        result.z = a.z + delta.z;
    }
    return result;
}
}

// @fnv 0x00a385d0
void NiQuatTransform::Invert(NiQuatTransform& dest) const
{
    InverseTransform(*this, dest, nullptr);
}

// @fnv 0x00a386a0
void NiQuatTransform::HierInvert(NiQuatTransform& dest) const
{
    NiMatrix3 frame;
    InverseTransform(*this, dest, &frame);
}

// @fnv 0x00a38830
NiQuatTransform NiQuatTransform::HierApply(const NiQuatTransform& rhs) const
{
    NiMatrix3 frame;
    return ComposeTransforms(*this, rhs, &frame);
}

// @fnv 0x00a38a00
NiQuatTransform NiQuatTransform::operator*(const NiQuatTransform& rhs) const
{
    return ComposeTransforms(*this, rhs, nullptr);
}

// Both reference-frame calculations in 00A39F60 substitute identity
// independently for missing rotations and do not normalize the product.
void NiQuatTransform::ReferenceFrame(const NiQuatTransform& previous, NiMatrix3& frame) const
{
    const NiQuaternion identity(1.f, 0.f, 0.f, 0.f);
    HamiltonProduct(qy == -FLT_MAX ? identity : RotationOf(*this),
                     previous.qy == -FLT_MAX ? identity : ConjugateOf(previous)).ToRotationMatrix(frame);
}
