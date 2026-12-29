"""Run all 43 CompileFiles form walks with isolated InitItem targets on Win32."""
import re

from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    handler = source('src/fallout_shared/tesdatahandler.cpp')
    body = method(handler, 'bool TESDataHandler::CompileFiles(')
    walks = list(re.finditer(r'    auto\* (\w+) = (Get\w+List)\(\);\n    while \(\1.*?\n    \}', body, re.S))
    assert len(walks) == 43 and body.count('pObjectList->GetFirst()') == 2
    lists = source('src/bscore/bssimplelist.cpp')
    start = lists.index('template <class T> BSSimpleList<T>::BSSimpleList()')
    code = ['#include <cassert>\n#include "BSSimpleList.h"', lists[start:lists.index('{}', start) + 2]]
    for name in ('T& BSSimpleList<T>::GetItem(', 'BSSimpleList<T>* BSSimpleList<T>::GetNext(',
                 'BSSimpleList<T>::~BSSimpleList(', 'void BSSimpleList<T>::RemoveAll('):
        code.append(method(lists, 'template <class T> ' + name))
    code.append(r'''
struct TESForm {
    int order = 0;
    static int calls;
    virtual void InitItem() { assert(!order); order = ++calls; }
};
int TESForm::calls;
using Node = BSSimpleList<TESForm*>;
struct Handler {
    Node* head;
''')
    for _, getter in (walk.groups() for walk in walks):
        code.append(f'    Node* {getter}() {{ return head; }}')
    for i, walk in enumerate(walks):
        item = re.search(r'\b(\w+) = \(TESForm\*\)\w+->GetItem\(\)', walk[0])[1]
        var = '' if 'TESForm* ' in walk[0] else f'TESForm* {item};'
        code.append(f'    void visit{i}() {{ {var}\n{walk[0]}\n    }}')
    code.append(r'''
};
void test(void (Handler::*visit)(), bool skipEmpty) {
    Handler h{};
    (h.*visit)();
    TESForm a, b, c;
    Node head;
    h.head = &head;
    head.m_item = &a;
    auto* second = head.m_pkNext = new Node;
    second->m_item = &b;
    auto* gap = second->m_pkNext = new Node;
    auto* tail = gap->m_pkNext = new Node;
    tail->m_item = &c;
    TESForm::calls = 0;
    (h.*visit)();
    assert(a.order == 1 && b.order == 2 && c.order == (skipEmpty ? 3 : 0));
    assert(head.GetNext() == second && second->GetNext() == gap && gap->GetNext() == tail);
    assert(!gap->GetItem() && tail->GetItem() == &c);
}
int main() {
''')
    for i in range(43):
        code.append(f'    test(&Handler::visit{i}, {"true" if i >= 35 else "false"});')
    code.append('}')
    check('compile_lists', '\n'.join(code), headers=['include/BSSimpleList.h'])


if __name__ == '__main__':
    run()
