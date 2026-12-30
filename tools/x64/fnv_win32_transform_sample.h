#pragma once
#include "NiTransformInterpolator.h"
#include "NiTransformData.h"
#include "fnv_win32_float_key.h"
#include "niposkey_decls.h"
#include "nirotkey_decls.h"
#include <cfloat>
#include <cstring>

namespace FnvTransform {
inline bool Valid(const NiQuatTransform& t)
{
    // The stored quaternion is WXYZ. The validity marker is X, not W.
    return t.m_fScale != -FLT_MAX || t.qy != -FLT_MAX || t.m_kTranslate != -FLT_MAX;
}

inline void Store(NiQuatTransform& t, const NiQuaternion& q)
{
    t.m_kRotate = q.m_fW;
    t.qy = q.m_fX;
    t.qz = q.m_fY;
    t.qw = q.m_fZ;
}

// 00A3FDB0 and 00A43B00 differ only in the treatment of a fresh rotation.
// Pose hits always succeed. An invalid sample still writes the transform,
// but leaves the last successful time alone.
template<class Rotate>
bool Sample(NiTransformInterpolator& self, float time, NiQuatTransform& output, Rotate rotate)
{
    auto& value = self.m_kTransformValue;
    if (self.bPose || time == self.m_fLastTime)
    {
        if (self.bPose)
            self.m_fLastTime = time;
        std::memcpy(&output, &value, sizeof(value));
        return self.bPose || Valid(value);
    }

    auto* data = self.m_spData.m_pObject;
    if (data && data->m_usNumPosKeys)
    {
        unsigned index = self.m_usLastTransIdx;
        auto position = PositionKeyInterpolator::InterpolatePosition(
            time, data->m_pkPositionKeys, data->m_ePosType, data->m_usNumPosKeys, index, data->m_ucPosSize);
        value.m_kTranslate = position.x;
        value.y = position.y;
        value.z = position.z;
        self.m_usLastTransIdx = static_cast<unsigned short>(index);
    }
    if (data && data->m_usNumRotKeys)
    {
        unsigned index = self.m_usLastRotIdx;
        auto rotation = TimedRotationKey::InterpolatePosition(
            time, data->m_pkRotationKeys, data->m_eRotationKeyType, data->m_usNumRotKeys, index, data->m_ucRotSize);
        rotate(value, rotation);
        self.m_usLastRotIdx = static_cast<unsigned short>(index);
    }
    if (data && data->m_usNumScaleKeys)
    {
        unsigned index = self.m_usLastScaleIdx;
        value.m_fScale = NiFloatKey::InterpolatePosition(
            time, reinterpret_cast<NiFloatKey*>(data->m_pkScaleKeyArray),
            static_cast<NiFloatKey::KeyType>(data->m_eScaleType), data->m_usNumScaleKeys, index, data->m_ucScaleSize);
        self.m_usLastScaleIdx = static_cast<unsigned short>(index);
    }
    std::memcpy(&output, &value, sizeof(value));
    if (!Valid(value))
        return false;
    self.m_fLastTime = time;
    return true;
}
}
