"""Win32 sentinel and colour comparisons from the retained implementations."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition


def run():
    cl, env = find_msvc('x86')
    transform = source('src/gamebryo2.2/corelibs/nianimation/niquattransform.inl')
    primitive = source('src/fallout_shared/bgsprimitive.cpp')
    text = r'''
#include <cassert>
#include <float.h>
#include <limits>
#include <cstdio>
#include <cstring>
#include "NiQuatTransform.h"
#include "NiColor.h"
#include "NiColorA.h"
#include "BSSoundHandle.h"

// Test fixture; only the comparison operators are under test here.
NiColorA::NiColorA(float r, float g, float b, float a): r(r),g(g),b(b),a(a) {}
NiColor::NiColor(float r, float g, float b): r(r),g(g),b(b) {}
static char storage[64];
static unsigned requested;
void* _NiMalloc_00aa1070(unsigned size) {
    assert(size<sizeof(storage));
    requested=size;
    memset(storage,'!',sizeof(storage));
    return storage;
}
'''
    system = source('src/gamebryo2.2/corelibs/nisystem/console/nisystem.inl')
    text += definition(system, 'int __cdecl NiSprintf(') + '\n'
    colors = source('src/gamebryo2.2/corelibs/nimain/nicolor.cpp')
    for cls in ('NiColor', 'NiColorA'):
        text += definition(colors, 'char* ' + cls + '::GetViewerString(') + '\n'
    debug = source('src/bsmenu/debugtext_ob1_variant.cpp')
    text += definition(debug, 'static bool SamePrintColor(') + '\n'
    tile = source('src/bsmenu/tile_ob1_variant.cpp')
    text += definition(tile, 'inline BSSoundHandle::~BSSoundHandle()') + '\n'
    text += definition(source('src/fallout_shared/extradatalist.cpp'),
                       '__declspec(noinline) BSSoundHandle::BSSoundHandle()') + '\n'
    text += definition(source('src/fallout/interface/listbox.h'),
                       'BSSoundHandle& BSSoundHandle::operator=(') + '\n'
    text += r'''
int plays, lookups;
unsigned soundID;
const char* soundName;
struct BSAudioManager {
    static BSAudioManager& GetRandomGenerator() { static BSAudioManager mgr; return mgr; }
    bool BSAudioManager_Play(unsigned id, bool loop) {
        assert(!loop && id==soundID);
        ++plays;
        return true;
    }
};
struct Menu { int xFadeState; } menu;
Menu* active;
struct FUN_00a011f0_shell { const char* Tile_GetString(int type) { assert(type==3); return soundName; } };
struct FUN_00a0b110_shell : FUN_00a011f0_shell {
    Menu* GetMenu() { return active; }
    void Tile_PlayTileSound(int);
};
struct TileAudio {
    BSSoundHandle GetSoundHandleByEditorID(const char* name, unsigned flags) {
        assert(flags==0x121 && name==soundName);
        ++lookups;
        return BSSoundHandle(soundID);
    }
} audio;
TileAudio* GetAudio() { return &audio; }
BSSoundHandle::BSSoundHandle(unsigned id) : BSSoundHandle() { iSoundID=id; }
'''
    text += definition(source('src/bsaudio/bssoundhandle.cpp'), 'bool BSSoundHandle::Play(') + '\n'
    text += definition(tile, 'void FUN_00a0b110_shell::Tile_PlayTileSound(') + '\n'
    for name in ('NiQuatTransform::NiQuatTransform()', 'bool NiQuatTransform::IsInvalid('):
        text += definition(transform, name) + '\n'
    for op in ('==', '!='):
        text += definition(primitive, 'bool NiColorA::operator' + op + '(') + '\n'
    text += r'''
int main() {
    FUN_00a0b110_shell tile;
    soundName="click";
    tile.Tile_PlayTileSound(3);
    active=&menu;
    tile.Tile_PlayTileSound(3);
    menu.xFadeState=1;
    soundName=nullptr;
    tile.Tile_PlayTileSound(3);
    soundName="";
    tile.Tile_PlayTileSound(3);
    assert(!lookups && !plays);
    soundName="click";
    soundID=0xffffffff;
    tile.Tile_PlayTileSound(3);
    assert(lookups==1 && !plays);
    soundID=0x80000003;
    tile.Tile_PlayTileSound(3);
    assert(lookups==2 && plays==1);
    BSSoundHandle aSound, bSound;
    assert(aSound.iSoundID==0xffffffff && !aSound.bAssumeSuccess && !aSound.eState);
    for (unsigned state=0;state<4;++state) {
        aSound.iSoundID=0x80000001+state;
        aSound.bAssumeSuccess=(state&1)!=0;
        aSound.eState=static_cast<BSSoundHandle::ASSUMED_STATE>(state);
        auto padding=reinterpret_cast<unsigned char*>(&bSound)+5;
        memset(padding,0xab,3);
        assert(&(bSound=aSound)==&bSound);
        bSound=bSound;
        assert(bSound.iSoundID==aSound.iSoundID && bSound.eState==aSound.eState);
        assert(bSound.bAssumeSuccess==aSound.bAssumeSuccess);
        assert(padding[0]==0xab && padding[1]==0xab && padding[2]==0xab);
    }
    static_assert(sizeof(NiQuatTransform)==32 && sizeof(NiColorA)==16);
    for (int i=0;i<8;++i) {
        NiQuatTransform t;
        assert(t.IsInvalid());
        float* fields[]={&t.m_kTranslate,&t.y,&t.z,&t.m_kRotate,&t.qy,&t.qz,&t.qw,&t.m_fScale};
        *fields[i]=0;
        assert(t.IsInvalid()==(i!=0 && i!=4 && i!=7));
    }
    NiColorA a(1,2,3,4);
    NiColor rgb(1,2,3);
    assert(rgb.GetViewerString("rgb")==storage && requested==37 && storage[37]=='!');
    assert(!strcmp(storage,"rgb = (1.000,2.000,3.000)"));
    assert(a.GetViewerString("rgba")==storage && requested==40 && storage[40]=='!');
    assert(!strcmp(storage,"rgba = (1.000,2.000,3.000,4.000)"));
    for(int i=0;i<4;++i) {
        NiColorA b=a;
        assert(a==b && !(a!=b) && SamePrintColor(a,b));
        float* fields[]={&b.r,&b.g,&b.b,&b.a};
        *fields[i]=0;
        assert(a!=b && !(a==b) && !SamePrintColor(a,b));
        *fields[i]=std::numeric_limits<float>::quiet_NaN();
        assert(b!=b);
    }
}
'''
    with TemporaryDirectory(prefix='fnv-mapped-') as tmp:
        cpp = Path(tmp) / 'mapped.cpp'
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'tools/x64'),
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: sound handle, transform sentinel, RGBA and viewer strings passed')


if __name__ == '__main__':
    run()
