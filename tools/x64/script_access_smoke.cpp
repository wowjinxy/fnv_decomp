#if !defined(_M_IX86) || defined(NDEBUG)
#error Requires Win32 and enabled assertions
#endif
#include <cassert>
#include <cstddef>
#include <cstring>
#include <mutex>
#include <new>
#include "ScriptExecutor.h"
#include "ScriptRunner.h"
#include "Script.h"
#include "ScriptLocals.h"
#include "ExtraDataList.h"
#include "ExtraScript.h"
#include "script_access_bodies.inl"

template<class T> struct Image {
    alignas(T) unsigned char bytes[sizeof(T)]{};
    T* get() { return reinterpret_cast<T*>(bytes); }
};

static void CheckExpression()
{
    static_assert(sizeof(CExpression) == 0x70c);
    alignas(CExpression) unsigned char bytes[sizeof(CExpression)];
    unsigned char expected[sizeof(bytes)];
    std::memset(bytes, 0xa5, sizeof(bytes));
    std::memcpy(expected, bytes, sizeof(bytes));
    std::memset(expected, 0, 4);
    std::memset(expected + 0x504, 0xff, 4);
    std::memset(expected + 0x708, 0xff, 4);
    auto* expression = ::new (bytes) CExpression;
    assert(expression->m_kOperatorStack.top == -1);
    assert(expression->m_kOperandStack.top == -1);
    assert(!std::memcmp(bytes, expected, sizeof(bytes)));
    expression->~CExpression();
    assert(!std::memcmp(bytes, expected, sizeof(bytes)));
}

static void CheckRunners(Script* script)
{
    static_assert(sizeof(ScriptRunManager) == 8);
    static_assert(offsetof(ScriptRunManager, m_pScriptRunner) == 0);
    static_assert(offsetof(ScriptRunManager, pCurrentRunner) == 4);
    // Start from dirty storage so zero-initialization cannot mask a missing store.
    alignas(ScriptRunManager) unsigned char storage[16];
    std::memset(storage, 0xa5, sizeof(storage));
    auto* manager = ::new (storage + 4) ScriptRunManager;
    assert(!manager->m_pScriptRunner && !manager->pCurrentRunner);
    for (unsigned i = 0; i < 4; ++i)
        assert(storage[i] == 0xa5 && storage[12 + i] == 0xa5);

    static_assert(offsetof(ScriptRunner, m_scriptRunning) == 0x14);
    ScriptRunner runner;
    const auto& view = runner;
    assert(!view.IsRunning());
    runner.m_global = reinterpret_cast<TESGlobal*>(script);
    runner.m_error = SCRIPT_ERROR_ERROR_SCRIPT_SYNTAX;
    const auto check = [&](Script* active) {
        runner.m_scriptRunning = active;
        unsigned char before[sizeof(runner)];
        std::memcpy(before, &runner, sizeof(runner));
        assert(view.IsRunning() == (active != nullptr));
        assert(!std::memcmp(before, &runner, sizeof(runner)));
    };
    check(nullptr);
    check(script);
    check(nullptr);
}

static void CheckHeader(Image<Script>& script)
{
    static_assert(offsetof(Script, m_header) == 0x18 && sizeof(ScriptHeaderData) == 0x14);
    static_assert(offsetof(ScriptHeaderData, dataSize) == 8);
    std::memset(script.bytes, 0x5a, sizeof(script.bytes));
    auto expected = script;
    auto* header = script.get()->GetHeader();
    assert(reinterpret_cast<unsigned char*>(header) == script.bytes + 0x18);
    assert(!std::memcmp(script.bytes, expected.bytes, sizeof(script.bytes)));
    const unsigned size = 0x12345678;
    header->dataSize = size;
    std::memcpy(expected.bytes + 0x20, &size, sizeof(size));
    assert(script.get()->GetHeader()->dataSize == size);
    assert(!std::memcmp(script.bytes, expected.bytes, sizeof(script.bytes)));
}

static void CheckExtras()
{
    static_assert(offsetof(BaseExtraList, pHead) == 4);
    static_assert(offsetof(BSExtraData, cEtype) == 4 && offsetof(BSExtraData, pNext) == 8);
    static_assert(sizeof(ExtraScript) == 0x14);
    static_assert(offsetof(ExtraScript, pScript) == 0x0c && offsetof(ExtraScript, m_pLocals) == 0x10);
    struct Records {
        Image<ExtraDataList> list;
        Image<ExtraScript> other, first, second;
        Image<Script> script, alternate;
        Image<ScriptLocals> locals, alternateLocals;
    } records;
    CheckHeader(records.script);
    CheckRunners(records.script.get());
    auto* list = records.list.get();
    auto* other = records.other.get();
    auto* first = records.first.get();
    auto* second = records.second.get();
    const auto check = [&](Script* script, ScriptLocals* locals) {
        const auto before = records;
        assert(list->ExtraDataList_GetScript() == script);
        assert(list->ExtraDataList_GetScriptLocals() == locals);
        assert(list->GetScriptLocalData() == locals);
        assert(!std::memcmp(&records, &before, sizeof(records)));
    };
    check(nullptr, nullptr);
    other->cEtype = 0x0c;
    other->pScript = records.alternate.get();
    other->m_pLocals = records.alternateLocals.get();
    list->pHead = other;
    check(nullptr, nullptr);
    other->pNext = first;
    first->cEtype = second->cEtype = 0x0d;
    first->pNext = second;
    second->pScript = records.alternate.get();
    second->m_pLocals = records.alternateLocals.get();
    check(nullptr, nullptr); // A later match must not fill null fields in the first.
    first->pScript = records.script.get();
    check(records.script.get(), nullptr);
    first->m_pLocals = records.locals.get();
    check(records.script.get(), records.locals.get());
    first->pScript = nullptr;
    check(nullptr, records.locals.get());
    first->cEtype = 0x0e;
    check(records.alternate.get(), records.alternateLocals.get());
    list->pHead = second;
    check(records.alternate.get(), records.alternateLocals.get());
}

int main()
{
    CheckExpression();
    CheckExtras();
}
