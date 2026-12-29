"""Win32 actor face lookup and fade transitions used by life-state changes."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_actor_fade import AI


def run():
    actor = source(AI + 'actor.cpp')
    high = source(AI + 'highprocess.cpp')
    routines = '\n'.join((
        method(actor, 'BSFaceGenAnimationData* Actor::GetActorFaceGenData('),
        method(high, 'void HighProcess::ProcessActorWithFlag('),
        method(actor, 'void ::Actor::FadeIn_008bcd20('),
    ))
    check('actor_fade', r'''
#include <cassert>
#include <cmath>
#include <limits>
struct Actor;
struct BSFaceGenAnimationData {};
struct BaseProcess {
    enum FADE_STATE { FADE_NORMAL, FADE_IN, FADE_OUT, FADE_TELEPORT_IN,
        FADE_TELEPORT_OUT, FADE_OUT_DISABLE, FADE_OUT_DELETE, FADE_OUT_MOVE };
    int m_eProcessType = 0;
    Actor* seen = nullptr;
    BSFaceGenAnimationData face;
    virtual BSFaceGenAnimationData* GetActorFaceGenData(Actor* a) {
        seen = a;
        return &face;
    }
};
struct MobileObject {
    BaseProcess* pCurrentProcess = nullptr;
    int GetCurrentProcessLevel() { return pCurrentProcess ? pCurrentProcess->m_eProcessType : -1; }
};
struct Actor : MobileObject {
    BSFaceGenAnimationData* GetActorFaceGenData();
    void FadeIn_008bcd20();
};
struct HighProcess : BaseProcess {
    FADE_STATE eFadeState;
    float fFadeAlpha;
    void* pTeleportFadeRef;
    void ProcessActorWithFlag(Actor*, bool);
};
''' + routines + r'''
int main() {
    Actor a;
    assert(!a.GetActorFaceGenData());
    a.FadeIn_008bcd20();
    HighProcess p;
    a.pCurrentProcess = &p;
    assert(a.GetActorFaceGenData() == &p.face && p.seen == &a);
    const float alphas[] = { -0.5f, std::nextafter(1.0f, 0.0f), 1.0f, 1.5f,
                             std::numeric_limits<float>::quiet_NaN() };
    for (int state = 0; state < 8; ++state)
        for (int teleport = 0; teleport < 2; ++teleport)
            for (float alpha : alphas) {
                p.eFadeState = static_cast<BaseProcess::FADE_STATE>(state);
                p.fFadeAlpha = alpha;
                p.pTeleportFadeRef = &a;
                p.ProcessActorWithFlag(&a, teleport != 0);
                const bool preserve = state == 5 || state == 6;
                assert(p.eFadeState == (preserve ? state : teleport ? 3 : 1));
                assert(p.pTeleportFadeRef == (preserve ? &a : nullptr));
                const float expected = !preserve && alpha >= 1.0f ? 0.0f : alpha;
                assert(std::isnan(expected) ? std::isnan(p.fFadeAlpha) : p.fFadeAlpha == expected);
            }
    p.m_eProcessType = 1;
    p.eFadeState = BaseProcess::FADE_OUT;
    p.fFadeAlpha = 1.0f;
    p.pTeleportFadeRef = &a;
    a.FadeIn_008bcd20();
    assert(p.eFadeState == 2 && p.fFadeAlpha == 1.0f && p.pTeleportFadeRef == &a);
    p.m_eProcessType = 0;
    a.FadeIn_008bcd20();
    assert(p.eFadeState == 1 && p.fFadeAlpha == 0.0f && !p.pTeleportFadeRef);
}
''')


if __name__ == '__main__':
    run()
