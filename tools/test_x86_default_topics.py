"""Default topic creation, lookup, reload and PC table identity on Win32."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_default_topics import CALLS, TOPICS


def run():
    emitted = source(TOPICS)
    add = method(emitted, 'void __cdecl TESTopic_AddDefaultTopics()')
    fields = emitted[emitted.index('struct TopicDefaultEntry\n'):emitted.index('struct DataHandlerEx\n')]
    assert sum(CALLS.values()) == 37
    assert 'DAT_0119a4' not in emitted
    check('default_topics', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include "fnv_win32_default_topics.h"
enum MEM_CONTEXT { TestContext = 53 };
struct AutoMemContext {
    AutoMemContext(MEM_CONTEXT c, bool enter, const char*, int) {
        assert(c == TestContext && enter);
    }
};
static unsigned made, registered, destroyed, added;
struct TESForm {
    static void RegisterEditorID(const char* name, TESTopic* topic);
};
class TESTopic {
public:
    int group;
    unsigned id = 0;
    const char *name = nullptr, *full = nullptr;
    explicit TESTopic(int type) : group(type) { ++made; }
    ~TESTopic() { ++destroyed; }
    void SetRefID(unsigned i, bool forced) { assert(forced && !id); id = i; }
    void SetEditorID_AtRuntime(const char* s) { assert(id && !name); name = s; }
    void SetFullName(const char* s) { assert(s == name); full = s; }
    static void RemoveDefaultTopics();
};
const char* PrepareScriptMessage(const char* s, bool flag) { assert(!flag); return s; }
struct Handler {
    void AddTopic(TESTopic* t) { assert(t->full && added == registered); ++added; }
};
Handler handler, *g_dataHandler = &handler;
void TESForm::RegisterEditorID(const char* name, TESTopic* t) {
    assert(name == t->name && added == registered + 1);
    ++registered;
}
''', fields, '#include "fnv_win32_default_topics.inl"', add, r'''
int main() {
    using namespace FnvDefaultTopics;
    const int sizes[8] = {15,6,21,0,10,9,3,1};
    assert(!groups[3] && !FnvDefaultTopic(3, 0));
    assert(!FnvDefaultTopic(0, -1) && !FnvDefaultTopic(7, 1));
    for (unsigned round = 1; round <= 2; ++round) {
        for (int i = 0; i < 8; ++i) {
            assert(counts[i] == sizes[i]);
            for (int j = 0; j < counts[i]; ++j) assert(!FnvDefaultTopic(i, j));
        }
        TESTopic_AddDefaultTopics();
        TESTopic_AddDefaultTopics();
        assert(made == 65 * round && registered == made && added == made);
        assert(!FnvDefaultTopic(6, 12));
        assert(!strcmp(FnvDefaultTopic(0, 14)->name, "PLAYERPICKPOCKET "));
        assert(!strcmp(FnvDefaultTopic(7, 0)->name, "RadioHello"));
        assert(FnvDefaultTopic(7, 0)->id == 294);
        assert(FnvDefaultTopic(0, 11)->id == 253);
        for (int i = 0; i < 8; ++i) {
            assert(!FnvDefaultTopic(i, counts[i]));
            for (int j = 0; j < counts[i]; ++j) {
                TESTopic* t = FnvDefaultTopic(i, j);
                assert(t && t->group == i && t == groups[i][j].topic);
                assert(t->id == groups[i][j].formID && t->name == groups[i][j].editorID);
                delete t;
            }
        }
        TESTopic::RemoveDefaultTopics();
        TESTopic::RemoveDefaultTopics();
        assert(destroyed == made && !FnvDefaultTopic(7, 0));
    }
}
''']))


if __name__ == '__main__':
    run()
