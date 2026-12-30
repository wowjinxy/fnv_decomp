static_assert(offsetof(InterfaceManager, byte168) == 0x168);
static_assert(offsetof(InterfaceManager, pRenderedMenu) == 0x16c);
static_assert(offsetof(InterfaceManager, pPipboyManager) == 0x174);
static_assert(offsetof(FORenderedMenu, pMenuTile) == 0x18);
static_assert(offsetof(FORenderedMenu, bInitialized) == 0x28);

// @fnv 0x007181d0
// Keep the old selection published across all callbacks. In particular, a
// callback can change the current menu, so read the field again afterward.
void InterfaceManager::SetCurrentRenderedMenu(FORenderedMenu* menu)
{
    if (menu) {
        if (!menu->GetInitialized())
            menu->OnMenuOpen();
        menu->v12();
        byte168 = true;
        if (menu->pMenuTile)
            menu->pMenuTile->Set(0xfa3, 0);
    } else {
        if (pRenderedMenu) {
            pRenderedMenu->SetScreenTexture(0);
            pRenderedMenu->v13();
            if (pRenderedMenu != pPipboyManager)
                QueueRenderedMenuDelete(pRenderedMenu);
        }
        byte168 = false;
    }
    pRenderedMenu = menu;
}
