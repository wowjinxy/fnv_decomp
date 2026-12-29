"""Exercise the default-object getter with the TESForm flag read and all 34 slots."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_default_objects import SLOTS


def run():
    table = source('src/fallout_shared/bgsdefaultobjectmanager.cpp')
    forms = source('src/fallout_shared/bgsdehydration.cpp')
    code = [r'''
#include <cassert>
#include <cstring>
#include "DEFAULT_OBJECT.h"
class TESForm {
public:
    unsigned int iFormFlags;
    bool GetInitialized() const;
};
class BGSDefaultObjectManager : public TESForm {
public:
    TESForm* m_apDefaultObjects[DEFAULT_OBJECT_DO_COUNT];
    static int calls;
    static BGSDefaultObjectManager* Instance() {
        ++calls;
        static BGSDefaultObjectManager instance{};
        return &instance;
    }
    static TESForm* GetDefaultObjectByIndex(DEFAULT_OBJECT);
    void ResetFormData();
};
int BGSDefaultObjectManager::calls;
''', method(forms, 'bool TESForm::GetInitialized() const'),
        method(table, 'TESForm* BGSDefaultObjectManager::GetDefaultObjectByIndex('),
        method(table, 'void BGSDefaultObjectManager::ResetFormData()')]
    for slots in SLOTS.values():
        for value, name, _ in slots:
            code.append(f'static_assert(DEFAULT_OBJECT_DO_{name} == {value});')
    code.append(r'''
int main() {
    using Manager = BGSDefaultObjectManager;
    auto* table = Manager::Instance();
    TESForm items[34]{};
    for (int i = 0; i < 34; ++i)
        table->m_apDefaultObjects[i] = &items[i];
    for (int i = 0; i < 34; ++i) {
        auto slot = static_cast<DEFAULT_OBJECT>(i);
        table->iFormFlags = ~8u;
        Manager::calls = 0;
        assert(!Manager::GetDefaultObjectByIndex(slot) && Manager::calls == 1);
        table->iFormFlags = 8u;
        Manager::calls = 0;
        assert(Manager::GetDefaultObjectByIndex(slot) == &items[i] && Manager::calls == 2);
    }
    table->ResetFormData();
    assert(table->iFormFlags == 8u);
    for (int i = 0; i < 34; ++i)
        assert(!Manager::GetDefaultObjectByIndex(static_cast<DEFAULT_OBJECT>(i)));
}
''')
    check('default_objects', '\n'.join(code), headers=['include/DEFAULT_OBJECT.h'])


if __name__ == '__main__':
    run()
