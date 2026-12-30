"""Exercise Win32 topic startup and player list operations with the production list bodies."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check


def run():
    lists = source('src/bscore/bssimplelist.cpp')
    start = lists.index('template <class T> BSSimpleList<T>::BSSimpleList()')
    end = lists.index('#include', lists.index('template <class T> void BSSimpleList<T>::RemoveHead()'))
    handler = source('src/fallout_shared/tesdatahandler.cpp')
    topics = source('src/fallout_shared/testopic.cpp')
    floats = source('src/fallout_shared/containeritemextra.cpp')
    check('topic_setup', '\n'.join([r'''
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstring>
#include "BSSimpleList.h"
class TESTopic;
''', lists[start:end], method(lists, 'template<class T> void RemoveSourceItem('),
        method(lists, 'template<> void BSSimpleList<TESTopic*>::Remove('),
        method(floats, 'bool __cdecl FloatEQ(float aX,'), r'''
struct QuestData { unsigned char flags, ucPriority; };
struct TESQuest { char pad[60]; QuestData data; };
struct TopicInfoArray { char pad[12]; unsigned m_uiSize; };
struct QuestDialogueInfo {
    TESQuest* pQuest;
    TopicInfoArray infoArray;
    TopicInfoArray* GetInfoArray();
};
class TESTopic {
public:
    char pad[40];
    float m_fPriority;
    BSSimpleList<QuestDialogueInfo*> m_listQuestInfo;
    const char* name;
    int init;
    const char* GetName() const { return name; }
    void InitItem() { ++init; }
    bool SortQuests();
    bool HasQuest(TESQuest*, bool);
    BSSimpleList<QuestDialogueInfo*>* GetQuestInfoList() const;
    static bool IsQuestValidForTopics(TESQuest*);
    static void ReorderTopics(bool, BSSimpleList<TESTopic*>*);
};
struct Handler {
    BSSimpleList<TESTopic*> all;
    BSSimpleList<TESTopic*>* GetTESTopicList() { return &all; }
} dataHandler, *g_dataHandler = &dataHandler;
struct PlayerCharacter {
    unsigned char pad[0x6A8];
    BSSimpleList<TESTopic*> topics;
    unsigned guard;
    BSSimpleList<TESTopic*>* GetSelfOffset6A8();
    bool AddTopic(TESTopic*, bool, bool);
    void AddTopics(BSSimpleList<TESTopic*>*);
};
''', method(handler, 'BSSimpleList<TESTopic*>* PlayerCharacter::GetSelfOffset6A8()'),
        method(topics, 'bool __cdecl TESTopic_CompareTopics(TESTopic* apTopic1,'), r'''
#include "fnv_win32_topic_sort.inl"
#include "fnv_win32_quest_topics.inl"
#include "fnv_win32_player_topics.inl"

template<class T> void append(BSSimpleList<T*>& list, T* value) { list.AddTail(value); }

int main() {
    TESTopic a{}, b{}, c{}, empty{};
    a.name = b.name = c.name = "topic";
    a.m_fPriority = 1; b.m_fPriority = 3; c.m_fPriority = 2;
    auto& all = dataHandler.all;
    assert(TESTopic::IsQuestValidForTopics(nullptr));
    append(all, &a); append(all, &empty);
    TESQuest q{}, high{}, equal{};
    high.data.ucPriority = equal.data.ucPriority = 255;
    QuestDialogueInfo lo{&q}, hi{&high}, hi2{&equal}, none{}, other{&q};
    other.infoArray.m_uiSize = hi.infoArray.m_uiSize = 1;
    auto& info = a.m_listQuestInfo;
    assert(a.GetQuestInfoList() == &info && hi.GetInfoArray() == &hi.infoArray);
    append(info, &none); append(info, &lo); append(info, &hi); append(info, &hi2); append(info, &other);
    auto* second = info.m_pkNext;
    assert(!a.HasQuest(nullptr, false) && !a.HasQuest(&q, true) && a.HasQuest(&q, false));
    assert(a.HasQuest(&high, true) && TESTopic::IsQuestValidForTopics(&high));
    assert(a.init == 1 && !empty.init && info.m_item == &hi && info.m_pkNext == second);
    assert(second->m_item == &hi2 && second->m_pkNext->m_item == &lo);
    assert(second->m_pkNext->m_pkNext->m_item == &other);
    assert(second->m_pkNext->m_pkNext->m_pkNext->m_item == &none);
    second->m_item = nullptr;
    info.m_item = &none;
    assert(!a.HasQuest(&q, false) && TESTopic::IsQuestValidForTopics(nullptr));
    assert(a.init == 2 && empty.init == 1 && info.m_item == &none && !second->m_item);

    all.RemoveAll();
    append(all, &a); append(all, &b); append(all, &c);
    TESTopic::ReorderTopics(true, nullptr);
    assert(all.m_item == &b && all.m_pkNext->m_item == &c && all.m_pkNext->m_pkNext->m_item == &a);
    PlayerCharacter player{};
    player.guard = 0xABADCAFE;
    auto& list = player.topics;
    assert(player.GetSelfOffset6A8() == &list && !player.AddTopic(nullptr, true, true));
    assert(player.AddTopic(&a, false, false) && player.AddTopic(&b, false, true));
    assert(!player.AddTopic(&a, true, true) && !list.m_pkNext->m_pkNext);
    assert(player.AddTopic(&c, true, false));
    assert(list.m_item == &b && list.m_pkNext->m_item == &c && list.m_pkNext->m_pkNext->m_item == &a);
    list.RemoveAll();
    append(list, &b); append(list, &a); append(list, &c);
    player.AddTopics(&all); // no new topics, so no resort
    assert(list.m_pkNext->m_item == &a);
    TESTopic::ReorderTopics(true, &list);
    assert(list.m_item == &b && list.m_pkNext->m_item == &c && list.m_pkNext->m_pkNext->m_item == &a);
    list.RemoveAll();
    player.AddTopics(nullptr);
    player.AddTopics(&all);
    assert(list.m_item == &b && list.m_pkNext->m_item == &c && list.m_pkNext->m_pkNext->m_item == &a);
    assert(!list.m_pkNext->m_pkNext->m_pkNext && player.guard == 0xABADCAFE);
    list.RemoveAll();
    TESTopic_AddTopicToSortedList(&b, &list, true);
    TESTopic_AddTopicToSortedList(&b, &list, true);
    assert(list.m_item == &b && !list.m_pkNext);
    list.m_pkNext = new BSSimpleList<TESTopic*>();
    TESTopic_AddTopicToSortedList(&a, &list, true);
    assert(!list.m_pkNext->m_item && !list.m_pkNext->m_pkNext);
    a.m_fPriority = 0; b.m_fPriority = 0.0001f;
    assert(!TESTopic_CompareTopics(&a, &b, true));
    b.m_fPriority = std::nextafter(b.m_fPriority, 1.0f);
    assert(TESTopic_CompareTopics(&a, &b, true));
    a.name = "A"; b.name = "B";
    b.m_fPriority = -0.001f;
    assert(!TESTopic_CompareTopics(&a, &b, true));
    b.m_fPriority = std::nextafter(b.m_fPriority, 0.0f);
    assert(TESTopic_CompareTopics(&a, &b, true));
    assert(TESTopic_CompareTopics(&a, &b, false) && TESTopic_CompareTopics(&b, &a, false));
}
''']), headers=['include/BSSimpleList.h'])


if __name__ == '__main__':
    run()
