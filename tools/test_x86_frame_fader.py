"""Win32 fader progression, shared delay, query states and tile lifetime."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_frame_fader import FADE, TABLE, TILE


def run():
    s = source(FADE + '.cpp')
    header = source(TABLE)
    code = [FIXTURE, header, method(source(TILE), 'void TileShaderProperty::SetAlpha('),
            next(l for l in s.splitlines() if l.startswith('extern const float s_faderClearedAlpha =')),
            'static signed char s_iFadeDelay;']
    for signature in ('float GameTimerRecord::GetRealTimeSeconds()', 'void ResetFaderEntries()',
                      'FaderManager::FaderManager()', 'FaderManager::~FaderManager()',
                      'bool FaderManager::HasFader(', 'bool FaderManager::IsEnabled(',
                      'bool FaderManager::IsFadingIn(', 'float FaderManager::GetFadeValue(',
                      'void FaderManager::RemoveFader(', 'void FaderManager::UpdateFaders('):
        code.append(method(s, signature))
    check('frame_fader', '\n'.join(code + [CASES]), ['include/NiPointer.h'])


FIXTURE = r'''
#include <cassert>
#include <cstring>
#include <cmath>
#include <limits>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
struct TileShaderProperty {
    int refs;
    char prefix[0x74];
    float fAlpha;
    int after;
    void SetAlpha(float);
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs > 0); --refs; }
};
struct BSFadeNode;
struct NiNode {
    int removed;
    void RemoveObject(BSFadeNode*) { ++removed; }
};
struct BSFadeNode { NiNode* parent; NiNode* GetParent() { return parent; } };
struct TES {
    int count;
    void RefreshWorldState(int a, int b, int c) { assert(!a && !b && !c); ++count; }
} world, *g_TES = &world;
struct GameTimerRecord { float fDelta; float GetRealTimeSeconds(); } g_timeGlobal;
float DAT_011ac3a0 = 2.0f;
namespace FnvInterface { bool allowDetach; }
enum { MEM_CONTEXT_MEM_CONTEXT_INTERFACE };
struct AutoMemContext { AutoMemContext(int, bool, const char*, int) {} };
'''

CASES = r'''
int main() {
    constexpr auto black = FADER_ENUM_FADER_TO_BLACK;
    constexpr auto white = FADER_ENUM_FADER_TO_WHITE;
    unsigned word;
    std::memcpy(&word, &s_faderClearedAlpha, 4);
    assert(word == 0x3f7ff972);
    TileShaderProperty shader{};
    shader.after = 123;
    NiNode parent{};
    BSFadeNode fade{&parent};
    {
        FaderManager manager;
        auto& entry = s_faders[black];
        entry.bUnk08 = true;
        assert(!manager.HasFader(black) && !manager.IsFadingIn(black) && !manager.IsEnabled(black));
        entry.pFadeNode = &fade;
        entry.shader = &shader;
        assert(shader.refs == 1 && manager.IsEnabled(black) && manager.IsFadingIn(black));
        entry.fAlpha = std::numeric_limits<float>::quiet_NaN();
        assert(!manager.HasFader(black) && !manager.IsFadingIn(black) && manager.IsEnabled(black));
        entry.fAlpha = .25f;
        entry.fUnk0C = .5f;
        g_timeGlobal.fDelta = .5f;
        manager.UpdateFaders(false);
        assert(shader.fAlpha == .75f && manager.GetFadeValue(black) == .75f);
        manager.UpdateFaders(true);
        assert(shader.fAlpha == 1 && manager.HasFader(black) && !manager.IsFadingIn(black));
        manager.RemoveFader(black, false);
        assert(entry.fAlpha == s_faderClearedAlpha && !manager.IsEnabled(black));
        assert(!manager.HasFader(black) && !world.count && shader.refs == 1);
        s_iFadeDelay = 3;
        auto& second = s_faders[white];
        second.pFadeNode = &fade;
        second.fUnk0C = .5f;
        second.fAlpha = .75f;
        manager.UpdateFaders(true);
        assert(s_iFadeDelay == 1 && second.fAlpha == .75f && shader.fAlpha == s_faderClearedAlpha);
        manager.UpdateFaders(true);
        assert(s_iFadeDelay == 0 && second.fAlpha == .25f && shader.fAlpha == s_faderClearedAlpha);
        manager.UpdateFaders(true);
        assert(entry.fAlpha > .49f && entry.fAlpha < .5f && !second.fAlpha && !parent.removed);
        manager.UpdateFaders(true);
        assert(!second.pFadeNode && parent.removed == 1 && !entry.fAlpha && !shader.fAlpha);
        manager.UpdateFaders(true);
        assert(!entry.pFadeNode && parent.removed == 2 && shader.refs == 1);
        entry.pFadeNode = &fade;
        manager.RemoveFader(black, true);
        assert(parent.removed == 3 && !entry.pFadeNode && !shader.refs && world.count == 1);
        entry.shader = &shader;
        assert(shader.refs == 1);
    }
    assert(!shader.refs && shader.after == 123);
}
'''

if __name__ == '__main__':
    run()
