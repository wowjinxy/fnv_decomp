"""Isolate the Win32 game variants retained for world and menu dispatch."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_game_variants import ACTIVATOR, TES, ROULETTE, INVENTORY, DUPLICATE, VARIANTS


def run():
    for path, signatures in VARIANTS.items():
        secondary = source(path)
        for signature in signatures:
            assert '\n' + signature not in secondary
    inventory = definition(source(INVENTORY + '.cpp'), DUPLICATE)
    assert inventory.count('::new Item(') == inventory.count('::new Extra;') == 4
    tes = source(TES + '.cpp')
    assert 'FNStub' not in tes and tes.count('->GetText()') == 3
    code = r'''
#include <cassert>
#include <cstddef>
#include <cmath>
'''
    code += tes[tes.index('struct TESStringComponentView\n'):tes.index('// @fnv 0x00454b50')]
    code += definition(tes, 'char const* FUN_00454b50_shell::TESWorldSpace_GetWaterNoiseTextureName() const')
    activator = source(ACTIVATOR)
    assert activator.count('->GetText()') == 2 and 'FNStub' not in activator
    code += '\n' + definition(activator, 'const char* __fastcall TESSound_GetFilename(')
    code += r'''
struct World {
    FUN_00454b50_shell shell;
    char pad[0xdf];
    TESStringComponentView water;
};
static_assert(offsetof(World,water)==0xe0);
struct Setting { int value=5; int* Setting_Int(){return &value;} } DAT_011c63cc;
int FloatToInt(float value){return int(value);}
'''
    code += tes[tes.index('namespace n451 {'):tes.index('struct FUN_005400e0_obj')]
    code += r'''
void* n451::Grid::FUN_005f36f0(){return pad[0] ? this : nullptr;}
struct NiPoint3 {
    float x,y,z;
    NiPoint3 operator-(const NiPoint3& p) const {return {x-p.x,y-p.y,z-p.z};}
    float Length() const {return sqrtf(x*x+y*y+z*z);}
};
namespace bf {struct Slot { NiPoint3 unk10; };}
struct RouletteMenu {
    NiPoint3* m_iNode;
    bf::Slot m_aSlots[159];
    float m_afRadius[16];
    int GetBetIndex();
};
const NiPoint3* NiAVObject_GetWorldTranslate(NiPoint3* p){return p;}
'''
    code += definition(source(ROULETTE + '.cpp'), 'int RouletteMenu::GetBetIndex()')
    code += r'''
int main() {
    World w{};
    assert(w.shell.TESWorldSpace_GetWaterNoiseTextureName()[0]==0);
    char path[]="water.dds";
    w.water.text=path;
    assert(w.shell.TESWorldSpace_GetWaterNoiseTextureName()==path);
    struct { char pad[0x30]; TESStringComponentView name; } form{};
    assert(!*TESSound_GetFilename(form.pad));
    form.name.text=path;
    assert(TESSound_GetFilename(form.pad)==path);
    n451::Grid grid{};
    grid.m_24=1; grid.m_28=-1;
    assert(grid.ContainsPoint({-4096,-12288,0}));
    assert(!grid.ContainsPoint({-4097,-12288,0}));
    assert(grid.ContainsPoint({16383,8191,0}));
    assert(!grid.ContainsPoint({16384,0,0}));
    assert(!grid.ContainsPoint({0,8192,0}));
    grid.pad[0]=1;
    assert(grid.ContainsPoint({16384,8192,0}));
    NiPoint3 p{0,0,0};
    RouletteMenu m{};
    m.m_iNode=&p;
    for(auto& slot:m.m_aSlots) slot.unk10.x=10;
    assert(m.GetBetIndex()==159);
    m.m_afRadius[15]=10;
    assert(m.GetBetIndex()==158);
    m.m_afRadius[1]=10;
    assert(m.GetBetIndex()==144);
    m.m_aSlots[143].unk10.x=1;
    m.m_afRadius[0]=1;
    assert(m.GetBetIndex()==143);
    m.m_aSlots[0].unk10.x=1;
    assert(m.GetBetIndex()==0);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-game-variants-') as tmp:
        cpp = Path(tmp) / 'variants.cpp'
        cpp.write_text(code, encoding='latin1')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=20)
            finally:
                release_image(image)
            print(f'Win32 /{opt}: world names, grid boundaries and roulette slots passed')


if __name__ == '__main__':
    run()
