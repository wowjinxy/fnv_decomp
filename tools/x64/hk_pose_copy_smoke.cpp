#include <cassert>
#include <cstring>
#include <cstddef>
#include <fnv_win32_hk_copy.h>
#include <hkaSkeleton.h>
#include <hkaPose.h>
#include <pose.inl>

static_assert(sizeof(hkQsTransform) == 48);
static_assert(offsetof(hkaPose, m_pLocalPose) == 4);
static_assert(offsetof(hkaPose, m_pModelPose) == 0x10);
static_assert(offsetof(hkaPose, m_pBoneFlags) == 0x1c);
static_assert(offsetof(hkaPose, m_bPoseFlag) == 0x28);

int main()
{
    alignas(hkaSkeleton) unsigned char raw[sizeof(hkaSkeleton)]{};
    hkaPose pose{};
    pose.m_pSkeleton = reinterpret_cast<hkaSkeleton*>(raw);
    unsigned flags[4]{0, 0, 0, 0xdead};
    pose.m_pBoneFlags.m_data = flags;
    alignas(16) unsigned char src[160], local[160]{}, model[160]{};
    for (int i = 0; i < 160; ++i) src[i] = static_cast<unsigned char>(i + 1);
    pose.m_pLocalPose.m_data = reinterpret_cast<hkQsTransform*>(local);
    pose.m_pModelPose.m_data = reinterpret_cast<hkQsTransform*>(model);
    void* p = src;
    int addr = reinterpret_cast<int>(src);
    pose.m_pSkeleton->m_bones.m_iElementCount = 3;
    SetLocalPose(&pose, 0, &p);
    assert(!pose.m_bPoseFlag && pose.m_bPoseInitialized);
    for (int i = 0; i < 3; ++i) assert(flags[i] == 2);
    for (int i = 0; i < 160; ++i) {
        assert(!model[i] && local[i] == (i < 144 ? src[i] : 0));
        src[i] ^= 0xff;
    }
    SetModelPose(&pose, 0, &addr);
    assert(pose.m_bPoseFlag && !pose.m_bPoseInitialized);
    for (int i = 0; i < 3; ++i) assert(flags[i] == 1);
    assert(flags[3] == 0xdead);
    for (int i = 0; i < 160; ++i) {
        assert(model[i] == (i < 144 ? src[i] : 0));
        assert(local[i] == (i < 144 ? i + 1 : 0));
    }
    assert(hkString_memCpy(src + 1, src, 144) == src + 1);
    assert(!std::memcmp(src + 1, model, 144));
    assert(hkString_memCpy(src, src + 1, 144) == src);
    assert(!std::memcmp(src, model, 144));
}
