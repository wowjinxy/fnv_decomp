"""Win32 HUD message delivery and list ownership at 007052F0 and 00775380."""
from x86_doors import block, edit

MENU = 'src/fallout/interface/menus/'
HUD = MENU + 'hudmainmenu.cpp'
SAVE = 'src/fallout/misc/saveload/bgssaveloadmanager.cpp'
LIST = 'src/bscore/bssimplelist.cpp'

# 00905330: the embedded head cannot be deleted. Detach any successor
# from a removed node before its destructor releases the rest of the chain.
NODES = '''class HUDMainMenu__MessageData;
template bool BSSimpleList<HUDMainMenu__MessageData*>::IsEmpty();
template HUDMainMenu__MessageData*& BSSimpleList<HUDMainMenu__MessageData*>::GetItem();
template BSSimpleList<HUDMainMenu__MessageData*>* BSSimpleList<HUDMainMenu__MessageData*>::GetNext();
template void BSSimpleList<HUDMainMenu__MessageData*>::AddHead(HUDMainMenu__MessageData*&);
template void BSSimpleList<HUDMainMenu__MessageData*>::AddTail(HUDMainMenu__MessageData*&);

template <> void BSSimpleList<HUDMainMenu__MessageData*>::Remove(HUDMainMenu__MessageData* const& item)
{
    if (!item || IsEmpty())
        return;
    BSSimpleList* prev = this;
    BSSimpleList* node = this;
    while (node && node->m_item != item)
    {
        prev = node;
        node = node->m_pkNext;
    }
    if (!node)
        return;
    if (node == this)
    {
        RemoveHead();
        return;
    }
    prev->m_pkNext = node->m_pkNext;
    node->m_pkNext = nullptr;
    delete node;
}
'''

DISPATCH = r'''// 007052F0: delivery is conditional, but the dispatcher always returns false.
bool __cdecl QueueUIMessage(const char* text, int emotion, const char* icon, const char* sound,
                            float seconds, bool first)
{
    AutoMemContext scope(13, true, R"(D:\_Fallout3\Platforms\Common\Code\Fallout\Interface\Interface.cpp)", 0x901);
    if (InterfaceManager_GetSingleton() && InterfaceManager_GetSingleton()->bStateFlag0 && HUDMainMenu_pme)
        HUDMainMenu_pme->ShowMessage(text, emotion, icon, sound, seconds, first);
    return false;
}

'''


def hud_messages(s, path):
    if path == 'include/HUDMainMenu.h':
        s = edit(s, '    enum HUD_MENU_MODE', '''    bool ShowMessage(const char*, unsigned int, const char*, const char*, float, bool);
    enum HUD_MENU_MODE''')
        return s + '\nextern HUDMainMenu* HUDMainMenu_pme;\n'
    if path == LIST:
        return s + '\n' + NODES
    if path == SAVE:
        return block(s, 'bool __fastcall TESTextureList_GetTextureCount(InterfaceManager* manager);',
                     'struct SaveGameDetails\n', DISPATCH)
    if path == HUD:
        return message_methods(s)
    if path == 'src/fallout/ai/actor.cpp':
        # 008B9390 tests the address of the slot. 008B94AA tests the pointer
        # itself. Keep 0077EAF0's distinct, not-yet-bound view separate.
        s = edit(s, '    void HUDMainMenu_ShowMessage(char*, int, const char*, const char*, float, int);\n', '')
        s = edit(s, 'extern HudCallback* HUDMainMenu_pme;\n', '')
        s = edit(s, 'HUDMainMenu_pme->HUDMainMenu_ShowCrippledGuy();',
                 'reinterpret_cast<HudCallback*>(HUDMainMenu_pme)->HUDMainMenu_ShowCrippledGuy();')
        return edit(s, 'HUDMainMenu_pme->HUDMainMenu_ShowMessage(', 'HUDMainMenu_pme->ShowMessage(')
    if path == 'src/fallout/audio/falloutradio.cpp':
        s = block(s, 'struct UI\n{\n    void HUDMainMenu_ShowMessage(', 'struct Player\n', '')
        s = edit(s, 'DAT_011d96c0->HUDMainMenu_ShowMessage(', '::HUDMainMenu_pme->ShowMessage(')
        return '#include "HUDMainMenu.h"\n' + s
    if path == MENU + 'vatsmenu.cpp':
        s = block(s, 'struct UIMessageX\n', 'extern ActorX* xDAT_011f21cc;', '')
        s = edit(s, 'extern UIMessageX* xDAT_011d96c0;\n', '')
        s = edit(s, 'xDAT_011d96c0->HUDMainMenu_ShowMessage(', '::HUDMainMenu_pme->ShowMessage(', 3)
        return '#include "HUDMainMenu.h"\n' + s
    return s


def message_methods(s):
    # Move the existing HideMessage data definition to the global class
    # declared in HUDMainMenu.h so both methods operate on xMessages itself.
    start = s.index('class HUDMainMenu__MessageData\n')
    data = s[start:s.index('struct HUDTimerStub\n', start)]
    s = edit(s, data, '')
    s = block(s, 'struct MessageEntry\n', '// @fnv 0x00775380', data + '''
static_assert(sizeof(HUDMainMenu__MessageData) == 0x310, "HUD message");
static_assert(offsetof(HUDMainMenu__MessageData, fDisplayTime) == 0x30C, "message duration");
static_assert(offsetof(HUDMainMenu, xMessages) == 0x18C, "HUD queue");
static_assert(offsetof(HUDMainMenu, pTiles) == 0x28, "HUD tiles");
HUDMainMenu* HUDMainMenu_pme = nullptr; // 011D96C0: written by Create and ~HUDMainMenu
BSAudio* __cdecl BSAudio_QInstance();
int __cdecl BSstrcmp(const char*, const char*);

''')
    s = edit(s, 'bool MessageHUD::HUDMainMenu_ShowMessage(', 'bool HUDMainMenu::ShowMessage(')
    s = edit(s, 'MessageEntry* entry = new MessageEntry;', '''auto& messages = xMessages;
        auto* entry = new HUDMainMenu__MessageData;''')
    s = edit(s, 'MessageList* tail = &messages;', 'auto* tail = &messages;')
    s = edit(s, 'AudioMsg::Instance()->Get(', '::BSAudio_QInstance()->GetSoundHandleByEditorID(')
    s = edit(s, 'messageHUD->text->', '::HUDMainMenu_pme->pTiles[26]->')
    s = edit(s, 'messageHUD->icon->', '::HUDMainMenu_pme->pTiles[25]->')
    start = s.index('bool HUDMainMenu::ShowMessage(')
    end = s.index('namespace fnv_007756e0 {', start)
    body = s[start:end]
    for before, after, count in (
        ('copyMessage(', 'TaskQueueInterface::CopyStringToBuffer(', 7),
        ('compareMessage(', '::BSstrcmp(', 1),
        ('->text', '->cMessage', 4), ('->icon', '->cIconPath', 6),
        ('->sound', '->cSoundPath', 2), ('->duration', '->fDisplayTime', 2),
        ('messages.Empty()', 'messages.IsEmpty()', 1), ('messages.Item()', 'messages.GetItem()', 3),
        ('messages.Tail(', 'messages.AddTail(', 2), ('messages.Head(', 'messages.AddHead(', 1),
        ('tail->Next()', 'tail->GetNext()', 2), ('tail->Item()', 'tail->GetItem()', 1),
    ):
        body = edit(body, before, after, count)
    s = s[:start] + body + s[end:]
    # Same singleton and comparison in 007756E0. Keep the local timer
    # and player operations separate until independently verified.
    s = edit(s, 'int BSstrcmp(const char* a, const char* b);\nextern HUDMainMenu* HUDMainMenu_pme;\n', '')
    start = s.index('void HUDMainMenuMessages::HUDMainMenu_HideMessage()')
    end = s.index('\n}', start)
    body = s[start:end].replace('((MessageList*)&xMessages)->', 'xMessages.')
    body = edit(body, 'MessageList* pIter = (MessageList*)&xMessages;', 'MessageList* pIter = &xMessages;')
    return s[:start] + body + s[end:]
