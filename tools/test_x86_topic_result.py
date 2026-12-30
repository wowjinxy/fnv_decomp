"""Win32 result dispatch, topic state and record transfer, with isolated services."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_topic_result import MARK, TOPIC


def run():
    check('topic_result', '\n'.join([r'''
#include <cassert>
#include <initializer_list>
#include "fnv_win32_topic_result.h"
static unsigned lookups, lastIndex, runs, checks, reads, mobileTests;
struct ScriptLocals {};
struct ExtraDataList {
    ScriptLocals locals;
    FnvSaidTopic* pending;
    ScriptLocals* ExtraDataList_GetScriptLocals() { ++reads; return &locals; }
    void AddSaidTopic(FnvSaidTopic* p) { assert(!pending && p); pending = p; }
};
struct TESObjectREFR {
    bool mobile;
    unsigned modified;
    char gap[0x44 - 8];
    ExtraDataList m_Extra;
    bool IsMobileObject() { ++mobileTests; return mobile; }
    void MarkAsModified(unsigned mask) { assert(m_Extra.pending); modified = mask; }
};
struct MobileObject : TESObjectREFR {
    char gap2[0x6C - sizeof(TESObjectREFR)];
    TESObjectREFR* pTalkingActivator;
    char gap3[0x81 - 0x70];
    bool bTalkingActivator;
    void RememberSaidTopic(TESTopicInfo*);
};
static bool enabled;
static TESObjectREFR* expected;
struct ScriptHeaderData { unsigned a, b, dataSize; };
struct Script {
    char pad[0x18];
    ScriptHeaderData m_header;
    static bool IsConsolePlatform() { ++checks; return enabled; }
    ScriptHeaderData* GetHeader() { assert(enabled); return &m_header; }
    bool Run(TESObjectREFR* speaker, ScriptLocals* locals, TESObjectREFR* container, bool skip) {
        assert(speaker == expected && locals == &expected->m_Extra.locals && !container && skip);
        ++runs;
        return false;
    }
};
struct TopicInfoData { unsigned char type, flags, DialogueMetadata; };
class TESTopicInfo {
public:
    char prefix[0x22];
    bool bSaidOnce;
    char gap;
    TopicInfoData m_Data;
    Script* script;
    unsigned modified;
    Script* GetResultScript(unsigned i) { ++lookups; lastIndex = i; return script; }
    void MarkAsModified(unsigned mask) { assert(bSaidOnce); modified = mask; }
    bool IsSayOnceADay();
    bool IsSpeechChallenge();
    void MarkAsRefusal();
    void RunResult(unsigned, TESObjectREFR*);
};
unsigned DAT_011a39c4 = 7, DAT_011e035c = 123;
signed char DAT_011e0360 = 58;
float g_f5920GameTime = 3.5f;
''', method(source(TOPIC), 'bool TESTopicInfo::IsSayOnceADay()'),
        method(source('src/fallout_shared/testopicinfo.cpp'), 'bool TESTopicInfo::IsSpeechChallenge()'),
        method(source(MARK), 'void __thiscall TESTopicInfo::MarkAsRefusal()'), r'''
#include "fnv_win32_said_topic.inl"
#include "fnv_win32_topic_result.inl"
int main() {
    TESTopicInfo t{};
    t.RunResult(1, nullptr);
    assert(!lookups && !checks && !t.bSaidOnce && !mobileTests);
    Script script{};
    for (unsigned k = 0; k != 128; ++k) {
        t = {};
        MobileObject actor{};
        TESObjectREFR proxy{};
        expected = &actor;
        lookups = runs = reads = checks = mobileTests = 0;
        enabled = (k & 1) != 0;
        t.script = (k & 2) ? &script : nullptr;
        script.m_header.dataSize = k & 4;
        t.m_Data.flags = (k & 8) ? 0x10 : 0xEF;
        t.m_Data.DialogueMetadata = (k & 16) ? 1 : 0xFE;
        actor.mobile = (k & 32) != 0;
        actor.bTalkingActivator = (k & 64) != 0;
        actor.pTalkingActivator = &proxy;
        DAT_011e0360 = (k & 1) ? -2 : 58;
        t.RunResult(k & 1, &actor);
        const unsigned run = (k & 7) == 7;
        assert(lookups == 1 && lastIndex == (k & 1) && checks == 1);
        assert(runs == run && reads == run && mobileTests == ((k >> 4) & 1));
        assert(t.bSaidOnce == !(k & 8) && t.modified == ((k & 8) ? 0 : 0x80000000u));
        const bool daily = (k & 48) == 48;
        for (TESObjectREFR* ref : {expected, &proxy}) {
            bool used = daily && (actor.bTalkingActivator == (ref == &proxy));
            auto* row = ref->m_Extra.pending;
            assert(!!row == used && ref->modified == (used ? 0x80000000u : 0));
            if (!used) continue;
            assert(row->info == &t && row->gameTime == 3.5f);
            assert(row->stamp == ((k & 1) ? 0xFFFFFFFEu : (123u * 8192 + 7 * 512 + 58)));
            delete row;
        }
    }
}
''']))


if __name__ == '__main__':
    run()
