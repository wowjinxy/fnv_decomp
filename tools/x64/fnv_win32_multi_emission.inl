#include "fnv_win32_master_particle.h"
#include "NiPSysVolumeEmitter.h"
#include "NiParticleSystem.h"
#include "NiUpdateData.h"
#include "NiFloatInterpolator.h"
#include <cfloat>
#include <cmath>

extern unsigned short DAT_011afa9c;
NiFloatInterpolator* FnvBirthRate(NiInterpolator*);

static_assert(offsetof(NiPSysVolumeEmitter, m_pkEmitterObj) == 0x54);
static_assert(offsetof(NiPSysVolumeEmitter, m_fScale) == 0x50);
static_assert(offsetof(NiParticleSystem, m_fLastTime) == 0xd4);

// @fnv 0x00c5c470
void BSPSysMultiTargetEmitterCtlr::Update(NiUpdateData& update)
{
    const float now = update.fTime;
    if (!m_pkMaster->activeCount) {
        m_fLastTime = now;
        return;
    }
    if (now < m_fLastTime)
        m_fLastScaledTime = -FLT_MAX;
    if (!m_pkTarget || !m_pkModifier || !(m_uiObjectFlags & ACTIVE_MASK) ||
        (now == m_fLastTime && !(m_uiObjectFlags & FORCEUDPATE_MASK)))
        return;

    if (m_fStartTime == -FLT_MAX)
        m_fStartTime = now;
    const float dt = m_fLastTime == -FLT_MAX ? 0.f : now - m_fLastTime;
    m_fWeightedLastTime += dt * m_fFrequency;
    m_fScaledTime = m_fWeightedLastTime + m_fPhase;
    m_fLastTime = now;
    const float hi = m_fHiKeyTime;
    if (hi != 0.f) {
        m_fScaledTime = static_cast<float>(std::fmod(double(m_fScaledTime), double(hi)));
        if (m_fScaledTime < 0.f)
            m_fScaledTime += hi;
    } else {
        m_fScaledTime = 0.f;
    }

    if (m_fLastScaledTime == -FLT_MAX) {
        if (!(m_fScaledTime > 0.f)) {
            m_fLastScaledTime = m_fScaledTime;
            return;
        }
        m_fLastScaledTime = 0.f;
    }
    auto* rate = FnvBirthRate(m_spInterpolator.m_pObject);
    const float targetTime = static_cast<NiParticleSystem*>(m_pkTarget)->m_fLastTime;
    const float previous = m_fLastScaledTime;
    const bool wrapped = !(m_fScaledTime > previous);
    const float delta = wrapped ? (m_fHiKeyTime - previous) + m_fScaledTime : m_fScaledTime - previous;
    float value;
    if (rate && rate->UpdateFloat(0.f, m_pkTarget, value))
        EmitParticles(targetTime + delta, wrapped ? m_fHiKeyTime : m_fScaledTime,
                      m_fLastScaledTime, 0.f, m_fHiKeyTime, value);
    m_fLastScaledTime = m_fScaledTime;
}

// PC truncates the x87 product via FISTP dword, then takes the low word.
// An invalid conversion yields 0x80000000, whose low word is zero.
static unsigned short MultiEmitterCount(float rate, float duration)
{
    const double value = double(rate) * duration;
    return value >= 0. && value < 2147483648. ? static_cast<unsigned short>(int(value)) : 0;
}

// @fnv 0x00c5c790
void BSPSysMultiTargetEmitterCtlr::EmitParticles(float time, float cur, float last,
                                                float start, float stop, float rate)
{
    if (!m_pkMaster || !(rate > 0.f && start < stop && cur > start && last < stop))
        return;
    const float duration = (cur < stop ? cur : stop) - start;
    const float elapsed = last >= start ? last - start : 0.f;
    const unsigned short active = m_pkMaster->activeCount;
    if (!active)
        return;
    unsigned short previous = MultiEmitterCount(rate, elapsed);
    const unsigned short added = static_cast<unsigned short>(MultiEmitterCount(rate, duration) - previous);
    if (!added)
        return;

    // C5C8F1 uses a signed comparison; only the first product is narrowed first.
    const unsigned short cap = static_cast<unsigned short>(unsigned(m_usMaxFullEmitters) * added);
    const int possible = static_cast<int>(unsigned(active) * added);
    const unsigned short budget = static_cast<unsigned short>(cap < possible ? cap : possible);
    unsigned short steps = budget / active;
    if (steps > DAT_011afa9c)
        steps = DAT_011afa9c;
    unsigned short remaining = steps ? active : budget;
    if (!steps)
        steps = 1;

    m_kParticleAges.m_uiAllocatedCapacity = 0; // live count at +58
    const float interval = 1.f / rate;
    for (unsigned i = 0; i < steps; ++i)
        AppendParticleAge(static_cast<float>(double(duration) - ++previous * double(interval)));

    auto* emitter = static_cast<NiPSysVolumeEmitter*>(m_pkModifier);
    auto* saved = emitter->m_pkEmitterObj;
    const float scale = emitter->m_fScale;
    while (remaining) {
        auto* object = m_pkMaster->NextEmitter();
        if (!object || (object->m_uFlags & NiAVObject::APP_CULLED))
            continue;
        emitter->vf43(object);
        emitter->m_fScale = object->m_kLocal.m_fScale;
        emitter->vf41(time, steps, m_kParticleAges.m_pBase);
        --remaining;
    }
    emitter->vf43(saved);
    emitter->m_fScale = scale;
}
