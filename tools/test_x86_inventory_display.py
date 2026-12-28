"""Exercise the Win32 tile conversions and wheel visibility used by inventory."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import unit
from test_vector_checks import release_image
from x86_curve_owners import definition
from x86_inventory_display import MENU, VARIANT, DISPLAY


def run():
    display = definition(unit(MENU), DISPLAY)
    variant = unit(VARIANT)
    assert DISPLAY not in variant and 'InventoryMenu::DoGamepad(' in variant
    assert 'FUN_00700320(' not in display and display.count('->Set(') == 7
    assert display.count('m_kMenuData.GetVisible()') == 2
    tile = unit('src/bsmenu/tile.cpp')
    wheel = unit('src/fallout/interface/hotkeyswheel.cpp')
    code = r'''
#include <cassert>
#include "HotkeyWheelDisplay.h"
struct Tile {
    int id;
    float current;
    bool clear;
    void Set(int, int);
    void Set(int trait, float f, bool reset) { id=trait; current=f; clear=reset; }
    bool ContainsTrait(int trait) { assert(trait==0xfa3); return id==trait && current!=0; }
};
HotkeyWheelDisplay::HotkeyWheelDisplay() {}
HotkeyWheelDisplay::~HotkeyWheelDisplay() {}
'''
    code += definition(tile, 'void Tile::Set(int trait,int value)') + '\n'
    code += definition(wheel, 'bool HotkeyWheelDisplay::GetVisible(')
    code += r'''
int main() {
    Tile control{};
    HotkeyWheelDisplay wheel;
    wheel.pWheel=&control;
    assert(!wheel.GetVisible());
    control.Set(0xfa3, true);
    assert(wheel.GetVisible() && control.current==1 && control.clear);
    control.Set(0xfa3, false);
    assert(!wheel.GetVisible() && control.current==0);
    control.Set(0xfaf, -3);
    assert(control.id==0xfaf && control.current==-3 && control.clear);
    assert(!wheel.GetVisible());
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='inventory-display-') as folder:
        work = Path(folder)
        (work / 'display.cpp').write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'include'), 'display.cpp', '/Fe:' + str(exe)],
                           cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=10, check=True)
            release_image(exe)
            print('Win32', mode, 'inventory tile conversions and visibility passed')


if __name__ == '__main__':
    run()
