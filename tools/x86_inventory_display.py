"""Win32 InventoryMenu selection: keep one display body and the separate gamepad handler."""
import hashlib

from x86_curve_owners import definition
from x86_doors import edit

MENU = 'src/fallout/interface/menus/inventorymenu.cpp'
VARIANT = MENU[:-4] + '_decl_variant.cpp'
DISPLAY = 'void InventoryMenu::UpdateItemDisplay('


def inventory_display(text, path):
    if path == VARIANT:
        body = definition(text, DISPLAY)
        if hashlib.sha256(' '.join(body.split()).encode()).hexdigest() != (
                '3eedf3022ff1fcbd0faa87abbcdb5f5d60e94545fcca7a8603fe99829583791e'):
            raise ValueError('Recompare InventoryMenu display variants at 00780FF0')
        start = text.index('// @fnv 0x00780ff0')
        return text[:start] + text[text.index(body, start) + len(body):]
    if path != MENU:
        return text
    body = definition(text, DISPLAY)
    # 78154B/7815B7 call HotkeyWheelDisplay::GetVisible at +E8.
    # All seven writes call 700320, including the widened AL at 7811C5.
    display = edit(body, '->FUN_00700320(', '->Set(', 7)
    return edit(text, body, '''static_assert(offsetof(InventoryMenu, m_kItemList) == 0xB8);
static_assert(offsetof(InventoryMenu, m_kMenuData) == 0xE8);
''' + display)
