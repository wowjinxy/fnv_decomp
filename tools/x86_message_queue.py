"""Win32 message queue storage, ownership and pause-mode routing."""
from x86_doors import block, edit
from x86_menu_requests import GLOBAL, UI

MENU = UI + 'menus/messagemenu.cpp'
RTM = MENU.replace('.cpp', '_rtm_variant.cpp')
START = UI + 'menus/startmenu.cpp'
HEADER = '#include "fnv_win32_message_queue.h"\n'


def yes_to_all(s):
    # This is the message array only. The adjacent action list at 011DA524
    # is a different container, and its Clear method has different callers.
    s = block(s, '// Exe 0x007aa5c0:', '// @fnv 0x007aa5c0', '')
    s = edit(s, 'FUN_007a92a0()', 'GetCurrentArrayElement()', 2)
    s = edit(s, '((MessageQueueEntryView*)GetCurrentArrayElement())->m_uiMessageFlags',
             'reinterpret_cast<FUN_007a8850*>(GetCurrentArrayElement())->context')
    s = edit(s, 'DAT_011da4f4; i < ((MessagemenuOffset08View*)&g_011da53c)->GetFlags()',
             'g_messageQueueHead; i < g_011da53c.size')
    s = edit(s, '(*((MessageQueueComparisonArray*)&g_011da53c)->FUN_00877a30(i))->m_uiMessageFlags',
             'g_011da53c.buffer[i]->context')
    return block(s, '                FUN_007aa500* pEntry', '            }\n        }\n    }',
                 '''                delete g_011da53c.buffer[i];
                g_011da53c.Remove(i--, true);
''')


def lifetime(s):
    s = block(s, 'namespace fnv_007aa500 {', '}  // namespace fnv_007aa500', '')
    s = edit(s, '}  // namespace fnv_007aa500', '')
    s = block(s, 'struct FUN_007a8850\n', '// @fnv 0x007a8850', '')
    s = block(s, '    iIcon = 0;', '\n}', '''    icon = nullptr;
    hasButtons = false;
    resultCallback = 0;
    context = 0;
    pause = true;
    tileID = callbackID = -1;
    displayTime = 0.0f;
    const int trait = Tile_TextToTrait("_background_fill_alpha");
    alpha = InterfaceManager_GetSingleton()->GetAVEffect()->GetFloat(trait);
    flags = 0;''')
    s = block(s, 'extern unsigned int DAT_011da4f4;\nextern BSSimpleArray', '// @fnv 0x007a92a0', '')
    s = block(s, '    unsigned int uiResult = 0;\n    if (DAT_011da4f4', '\n}', '''    if (g_messageQueueHead >= g_011da53c.size)
        return 0;
    return reinterpret_cast<unsigned>(g_011da53c.buffer[g_messageQueueHead]);''')
    s = block(s, 'struct Elem_007aa480\n', '// @fnv 0x007aa480', '')
    s = block(s, '    for (unsigned int i = 0; i < g_011da53c.GetFlags()', '\n}', '''    for (unsigned i = 0; i < g_011da53c.size; ++i)
        delete g_011da53c.buffer[i];
    g_011da53c.Clear(true);
    g_messageQueueHead = 0;''')
    s = block(s, 'struct Elem_007aa530\n', 'struct Obj_007aa530', '')
    s = block(s, 'struct GlobalObject_007ab590\n', 'extern Obj_007aa530*', '')
    s = block(s, '    unsigned int u;\n    if (GetCurrentArrayElement())', '    if (!GetCurrentArrayElement())',
              '''    if (GetCurrentArrayElement())
    {
        delete g_011da53c.buffer[g_messageQueueHead];
        g_011da53c.Remove(g_messageQueueHead, true);
    }
''')
    return s


def enqueue(s):
    s = block(s, 'struct Message\n{', 'void* FormHeap_Allocate(unsigned int);', '')
    s = block(s, 'struct Messages\n{', 'extern int DAT_011da4f0;', '')
    s = block(s, 'struct ActionMenuInfo\n{', 'struct ActionMenuBase', '')
    s = edit(s, 'extern ActionMenuQueue<ActionMenuInfo*> DAT_011da53c;', '')
    s = edit(s, 'Message* info = new Message;', 'auto* info = new FUN_007a8850;')
    s = edit(s, 'ActionMenuInfo* menu4 = new ActionMenuInfo;', 'auto* menu4 = new FUN_007a8850;')
    s = edit(s, 'menu4->callback = BSSimpleArray_UpdateState_007aae70;',
             'menu4->resultCallback = reinterpret_cast<int>(&BSSimpleArray_UpdateState_007aae70);')
    s = edit(s, 'info->buttonCount', 'info->resultCallback')
    s = edit(s, 'info->type', 'info->context')
    s = edit(s, 'menu4->type', 'menu4->context')
    s = edit(s, 'info->callback', 'info->callbackID')
    s = edit(s, 'DAT_011da53c.FUN_0044ddc0()', 'g_011da53c.size', 2)
    s = edit(s, '(*DAT_011da53c.FUN_00877a30(index))->GetByteAtOffset56()', 'g_011da53c.buffer[index]->pause')
    s = edit(s, 'info->GetByteAtOffset56()', 'info->pause', 2)
    s = edit(s, 'DAT_011da53c.FUN_006f23d0(index, info)', 'g_011da53c.Insert(index, info)')
    s = edit(s, '*DAT_011da53c.FUN_00877a30(index) == *DAT_011da53c.FUN_006f2270()',
             'g_011da53c.buffer[index] == g_011da53c.Last()')
    s = edit(s, 'DAT_011da53c.FUN_007cb2e0(', 'g_011da53c.Add(', 3)
    s = edit(s, '*reinterpret_cast<FUN_006f2270*>(&g_011da53c)->GetLast()',
             'reinterpret_cast<unsigned>(g_011da53c.Last())')
    # Preserve 006F2270 also as the existing word-array entry point.
    s = edit(s, '    return ((Arr*)this)->GetAt(m2 - 1);',
             '    return reinterpret_cast<unsigned*>(m1) + (m2 - 1);')
    return s


def menu(s):
    s = enqueue(lifetime(s))
    s = block(s, 'namespace fnv_007aaf20 {', '// @fnv 0x007aaf20', 'namespace fnv_007aaf20 {\n')
    s = edit(s, 'DAT_011da4f4 = g_011da53c.GetFlags();', 'g_messageQueueHead = g_011da53c.size;')
    s = edit(s, 'DAT_011da4f4 = 0;', 'g_messageQueueHead = 0;')
    s = edit(s, 'extern bool DAT_011da4ec, DAT_011da4ef;', '')
    for name, replacement, declarations, uses in (
            ('DAT_011da4ed', 's_inMessageCallback', 2, 4),
            ('DAT_011da4ee', 's_closedInCallback', 2, 4),
            ('DAT_011da4ec', 's_messagesDisabled', 2, 7),
            ('DAT_011da4ef', 's_messageQueued', 0, 1),
            ('DAT_011da594', 's_savedDisable', 0, 2)):
        if declarations:
            s = edit(s, 'extern bool ' + name + ';', '', declarations)
        s = edit(s, name, replacement, uses)
    for decl, count in (
            ('void* __cdecl GetCurrentArrayElement(void);', 1),
            ('unsigned int __cdecl GetCurrentArrayElement();', 1),
            ('int __cdecl GetCurrentArrayElement();', 2),
            ('MsgData* GetCurrentArrayElement();', 1),
            ('void __cdecl MessageMenu_Close();', 2),
            ('void __cdecl MessageMenu_DisableMessageMenu(bool);', 1),
            ('void __cdecl MessageMenu_ClearMessageQueueHead(void);', 1),
            ('void __cdecl MessageMenu_ClearMessageQueueHead();', 1)):
        s = edit(s, decl, '', count)
    s = edit(s, 'MsgData* pMessagePtr = GetCurrentArrayElement();',
             'auto* pMessagePtr = reinterpret_cast<MsgData*>(GetCurrentArrayElement());')
    s = edit(s, 'if (!pMessagePtr->GetByteAtOffset56())',
             'if (!::GetByteAtOffset56(reinterpret_cast<char*>(pMessagePtr)))')
    s = edit(s, 'MessageMenu_Close();', '::fnv_007a8df0::MessageMenu_Close();', 3)
    s = edit(s, 'MessageMenu_ClearMessageQueueHead();', '::fnv_007aa530::MessageMenu_ClearMessageQueueHead();', 3)
    for arg in ('abDisable', '0', 's_savedDisable'):
        call = f'MessageMenu_DisableMessageMenu({arg});'
        s = edit(s, call, '::fnv_007aa6b0::' + call)
    return '#include "fnv_win32_message_queue.inl"\n' + s


def message_queue(text, path):
    if path == GLOBAL:
        return HEADER + block(text, 'class GlobalObject_007ab590\n', 'class GlobalObject_007ab610\n', '')
    if path == RTM:
        return HEADER + yes_to_all(text)
    if path == MENU:
        return menu(text)
    if path == START:
        for decl in ('unsigned int GetCurrentArrayElement();', 'void __cdecl MessageMenu_SetPauseMenuMode(bool);',
                     'void MessageMenu_SetPauseMenuMode(bool);', 'void MessageMenu_ClearMessageQueueHead();'):
            text = edit(text, decl, '')
        text = edit(text, 'void __cdecl MessageMenu_ClearMessageQueue();', '', 2)
        text = edit(text, 'MessageMenu_SetPauseMenuMode(', '::fnv_007aaf20::MessageMenu_SetPauseMenuMode(', 2)
        text = edit(text, 'MessageMenu_ClearMessageQueueHead();',
                    '::fnv_007aa530::MessageMenu_ClearMessageQueueHead();')
        return HEADER + edit(text, 'MessageMenu_ClearMessageQueue();',
                             '::fnv_007aa480::MessageMenu_ClearMessageQueue();', 2)
    if path == UI + 'interface.cpp':
        return HEADER + block(text, 'struct fnv_007aa480\n', 'struct FocusH\n', '')
    if path == UI + 'interfacemanager.cpp':
        text = edit(text, 'void MessageMenu_ClearMessageQueue();', '')
        return HEADER + edit(text, 'MessageMenu_ClearMessageQueue();',
                             '::fnv_007aa480::MessageMenu_ClearMessageQueue();')
    return text
