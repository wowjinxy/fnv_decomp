"""Win32 message queue: lifetime, growth, modal order and pause boundaries."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_message_queue import MENU, RTM


def run():
    menu = source(MENU)
    start = menu.index('    if (g_011da53c.size)')
    end = menu.index('    if (!DAT_011da4f0 && !s_messagesDisabled', start)
    check('message_queue', '\n'.join([
        FIXTURE,
        method(menu, 'FUN_007a8850::FUN_007a8850()'),
        method(menu, 'unsigned int __cdecl GetCurrentArrayElement()'),
        'namespace fnv_007aaf20 {',
        method(menu, 'void __cdecl MessageMenu_SetPauseMenuMode(bool abFlag)'), '}',
        'namespace fnv_007aa480 {', method(menu, 'void MessageMenu_ClearMessageQueue()'), '}',
        method(source(RTM), 'void MessageMenu_ProcessYesToAll()'),
        'void enqueue(FUN_007a8850* info) {', menu[start:end], '}',
        TEST,
    ]))


FIXTURE = r'''
#include <cassert>
#include <cstdlib>
#include "fnv_win32_message_queue.inl"
GlobalObject_007ab590 g_011da53c;
static unsigned made, freed, resized, strings;
static int closed, disabled, yes;
void* FormHeap_Allocate(unsigned bytes) {
    ++made;
    return std::malloc(bytes);
}
void* Reallocate(void* p, unsigned bytes) {
    ++resized;
    return std::realloc(p, bytes);
}
void FormHeapFreeAndLog_00401030(void* p) {
    if(p) ++freed;
    std::free(p);
}
StrMem::StrMem() : text(nullptr), length(0), capacity(0) {++strings;}
StrMem::~StrMem() {assert(strings); --strings;}
int Tile_TextToTrait(const char* text) {
    assert(!std::strcmp(text, "_background_fill_alpha"));
    return 71;
}
struct Interface {
    Interface* GetAVEffect() {return this;}
    float GetFloat(int id) {assert(id == 71); return 0.625f;}
};
Interface* InterfaceManager_GetSingleton() {static Interface instance;return &instance;}
namespace fnv_007a8df0 {
void MessageMenu_Close(){++closed; assert(g_messageQueueHead == g_011da53c.size);}
}
namespace fnv_007aa6b0 {
void MessageMenu_DisableMessageMenu(bool disabled) {s_messagesDisabled=disabled;}
}
struct MessageHandler {
    static MessageHandler* pHandler;
    void BSCoreMessage_DisableContextMessages(unsigned id){disabled=id;}
};
MessageHandler handler;
MessageHandler* MessageHandler::pHandler=&handler;
void MessageHandler_SetYesToAll(unsigned char v){yes=v;}
'''


TEST = r'''
using Record=FUN_007a8850;
Record* create(unsigned id, bool modal=true) {
    auto* item=new Record;
    assert(item->pause && item->alpha==0.625f && !item->icon && !item->context);
    assert(item->tileID==-1 && item->callbackID==-1 && !item->resultCallback);
    item->icon=static_cast<char*>(FormHeap_Allocate(11));
    item->context=id;
    item->pause=modal;
    return item;
}
int main() {
    auto& q=g_011da53c;
    using fnv_007aaf20::MessageMenu_SetPauseMenuMode;
    using fnv_007aa480::MessageMenu_ClearMessageQueue;
    assert(!q.buffer && !q.capacity && !GetCurrentArrayElement());
    MessageMenu_ProcessYesToAll();
    assert(!yes && !disabled);
    auto* first=create(6);
    enqueue(first);
    assert(q.capacity==4 && GetCurrentArrayElement()==reinterpret_cast<unsigned>(first));
    s_messagesDisabled=true;
    MessageMenu_SetPauseMenuMode(true);
    assert(closed==1 && !s_messagesDisabled && !GetCurrentArrayElement());
    auto* tail=create(5,false);
    enqueue(tail);
    enqueue(create(6));
    enqueue(create(6));
    auto* old=q.buffer;
    enqueue(create(6));
    assert(q.size==5 && q.capacity==8 && old!=q.buffer && q.Last()==tail);
    assert(q.buffer[0]==first && q.buffer[1]->context==6 && strings==25);
    MessageMenu_ProcessYesToAll();
    assert(disabled==6 && yes==1 && q.size==2 && strings==10);
    assert(q.buffer[0]==first && q.buffer[1]==tail && g_messageQueueHead==1);
    assert(q.capacity==8 && GetCurrentArrayElement()==reinterpret_cast<unsigned>(tail));
    MessageMenu_SetPauseMenuMode(false);
    assert(s_messagesDisabled && GetCurrentArrayElement()==reinterpret_cast<unsigned>(first));
    MessageMenu_ClearMessageQueue();
    assert(!strings && !q.buffer && !q.capacity && !g_messageQueueHead && made==freed);
    MessageMenu_ClearMessageQueue();
    Record borrowed;
    for(unsigned i=0;i<2049;++i) assert(q.Add(&borrowed)==i);
    assert(q.capacity==3072 && resized==10);
    while(q.size>1024) q.Remove(0,true);
    assert(q.capacity==3072);
    q.Remove(0,true);
    assert(q.capacity==2048 && q.size==1023);
    q.Clear(false);
    assert(!q.size && q.buffer && q.capacity==2048);
    q.Clear(true);
    for(unsigned i=0;i<8;++i) q.Add(&borrowed);
    while(q.size>2) q.Remove(q.size-1,false);
    q.Remove(0,true);
    assert(q.capacity==4 && q.size==1 && q.Last()==&borrowed);
    q.Clear(true);
    assert(made==freed && strings==5);
}
'''


if __name__ == '__main__':
    run()
