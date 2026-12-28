"""Check the Win32 activation path in isolation, without game startup."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_sequence_calls import SEQUENCE, MANAGER


def run():
    cl, env = find_msvc('x86')
    seq = source(SEQUENCE)
    text = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include "fnv_sequence_array.h"

unsigned allocations, frees;
void* _NiMalloc_00aa1070(unsigned n) {
    ++allocations;
    return malloc(n);
}
void _NiFree_00aa10f0(void* p) { if (p) ++frees; free(p); }
'''
    text += source('src/unmapped/nitset.cpp')
    text += definition(seq, 'unsigned int ActiveArray::FindOrAdd(') + '\n'
    text += definition(seq, 'struct SeqOwner') + ';\n'
    text += r'''
'''
    text += definition(seq, 'struct NiControllerSequence__InterpArrayItem') + ';\n'
    text += next(line for line in seq.splitlines() if line.startswith('static const float g_fSeqNegInfinity')) + '\n'
    text += r'''
static_assert(sizeof(NiControllerSequence__InterpArrayItem)==16);
bool allowKeys;
float stopEase;
struct NiControllerSequence {
    enum AnimState { INACTIVE, ACTIVE, EASE_IN, TRANSITION=5 };
    unsigned pad[2], m_uiNumControlledBlocks, unknown;
    NiControllerSequence__InterpArrayItem* m_pInterpArray;
    unsigned tag;
    float m_fWeight;
    unsigned at20[5];
    float m_fLastTime;
    unsigned at38[2];
    SeqOwner* m_pkOwnerManager;
    AnimState m_eAnimationState;
    float m_fSequenceOffset, m_fStartTime, m_fEndTime, m_fDestinationFrame;
    NiControllerSequence* m_pkTimeSyncSequence;
    bool SetState(int);
    bool StartSequence(char,bool,float,float,NiControllerSequence*,bool);
    bool IsNotInChain(void*);
    void AttachInterpolators(char);

    // Only the text comparison and outgoing stop slot are probes.
    bool MatchesTextKeys(NiControllerSequence*) { return allowKeys; }
    virtual bool Deactivate(float ease, bool transition) {
        assert(!transition);
        stopEase = ease;
        return true;
    }
};
static_assert(offsetof(NiControllerSequence,m_eAnimationState)==0x44);
static_assert(offsetof(NiControllerSequence,m_pkTimeSyncSequence)==0x58);
struct NiControllerManager {
    bool ActivateControllerSequence(NiControllerSequence*,int,bool,float,float,NiControllerSequence*);
    bool StopSequence(NiControllerSequence*,float);
};
'''
    for signature in ('__forceinline bool NiControllerSequence::SetState(',
                      'bool __thiscall NiControllerSequence::IsNotInChain(',
                      'void NiControllerSequence::AttachInterpolators(',
                      'bool NiControllerSequence::StartSequence('):
        text += definition(seq, signature) + '\n'
    for method in ('ActivateControllerSequence', 'StopSequence'):
        text += definition(source(MANAGER), 'bool NiControllerManager::' + method + '(') + '\n'
    text += r'''
int main() {
    SeqOwner owner{};
    auto& playing = owner.m_kPlayingSequences;
    NiControllerManager mgr{};
    NiControllerSequence a{}, b{}, c{};
    a.m_pkOwnerManager=b.m_pkOwnerManager=c.m_pkOwnerManager=&owner;
    a.m_fSequenceOffset=3;
    assert(mgr.ActivateControllerSequence(&a,100,false,0.25f,0,nullptr));
    assert(a.m_eAnimationState==1 && a.m_fWeight==0.25f && a.m_fSequenceOffset==3);
    assert(a.m_fLastTime==g_fSeqNegInfinity && !a.m_fStartTime);
    assert(playing.size==1 && playing.capacity==1 && playing.items[0]==&a);
    assert(!mgr.ActivateControllerSequence(&a,0,true,1,2,nullptr));
    assert(playing.FindOrAdd(&a)==0 && allocations==1 && a.m_fWeight==0.25f);

    assert(!b.StartSequence(0,true,1,2,&a,false)); // keys rejected
    allowKeys=true;
    a.m_pkTimeSyncSequence=&b;
    assert(!b.StartSequence(0,true,1,2,&a,false));
    a.m_pkTimeSyncSequence=&c;
    c.m_pkTimeSyncSequence=&b;
    assert(!b.StartSequence(0,true,1,2,&a,false));
    assert(!b.m_eAnimationState && !b.m_pkTimeSyncSequence && playing.size==1);
    a.m_pkTimeSyncSequence=c.m_pkTimeSyncSequence=nullptr;
    assert(mgr.ActivateControllerSequence(&b,0,true,1,2,&a));
    assert(b.m_eAnimationState==2 && b.m_pkTimeSyncSequence==&a);
    assert(b.m_fSequenceOffset==g_fSeqNegInfinity && b.m_fStartTime==g_fSeqNegInfinity);
    assert(b.m_fEndTime==2 && playing.capacity==2 && playing.size==2);
    assert(c.StartSequence(0,true,1,3,nullptr,true));
    assert(c.m_eAnimationState==5 && playing.size==3 && playing.capacity==4);
    assert(playing.items[0]==&a && playing.items[1]==&b && playing.items[2]==&c);
    assert(!c.SetState(1) && playing.size==3 && c.m_eAnimationState==1);
    assert(mgr.StopSequence(&a,1.25f) && stopEase==1.25f);
    _NiFree_00aa10f0(playing.items);
    assert(allocations==3 && frees==allocations);
}
'''
    with TemporaryDirectory(prefix='fnv-sequence-') as tmp:
        out = Path(tmp)
        cpp = out / 'sequence.cpp'
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=20)
            finally:
                release_image(image)
            print(f'Win32 /{opt}: manager forwarding, activation, sync chain and playing list passed')


if __name__ == '__main__':
    run()
