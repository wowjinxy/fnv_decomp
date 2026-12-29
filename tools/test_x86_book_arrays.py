"""Exercise the Win32 menu array views and actual close-loop ownership rules."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_book_arrays import ARRAYS, TESTER, BOOK
from x86_curve_owners import definition


def run():
    cases = []
    declarations = []
    for path, entries in ARRAYS.items():
        header = source(path)
        for name, item in entries:
            declarations.append(f'struct {item} {{ unsigned guard; }};')
            declarations.append(definition(header, f'    struct {name} :') + ';')
            cases.append(f'    exercise<{name}, {item}>();')
        declarations.append(definition(header, '    struct ' + ('ClickGroup' if 'Love' in path else 'BkGroup') + '\n') + ';')
    tester = method(source(TESTER), 'void __cdecl LoveTesterMenu_Close()')
    book = method(source(BOOK), 'void __cdecl SPECIALBookMenu_Close()')
    check('book_arrays', r'''
#include "fnv_win32_trivial_array.h"
#include <cassert>
#include <type_traits>
''' + '\n'.join(declarations) + r'''
static unsigned freed, destroyed, raw;
static void __fastcall release(FnvArray::Storage* self, void*, void* buffer) {
    assert(buffer && buffer == self->buffer && self->capacity == 3);
    ++freed;
}
static const FnvArray::Slots methods = {
    nullptr, nullptr, reinterpret_cast<decltype(FnvArray::Slots::release)>(&release), nullptr
};
template<class View, class Item>
void exercise() {
    static_assert(sizeof(View) == 16);
    Item a{71}, b{42};
    Item* slots[] = {&a, &b, nullptr};
    View view{{&methods, slots, 2, 3}};
    assert(view.Size() == 2);
    if constexpr (std::is_same_v<View, ClickArray>) {
        assert(view.At(1) == slots + 1);
        *view.At(0) = &b;
    } else {
        assert(&view.At(1) == slots + 1);
        view.At(0) = &b;
    }
    assert(slots[0] == &b && slots[1] == &b);
    unsigned before = freed;
    view.Clear(false);
    assert(!view.Size() && view.capacity == 3 && view.buffer == slots && freed == before);
    view.Clear(true);
    view.Clear(true);
    assert(!view.buffer && !view.capacity && freed == before + 1);
    assert(a.guard == 71 && b.guard == 42);
}

struct FUN_00791a80_shell {
    void* FUN_00791a80(unsigned flags) { assert(flags == 1); ++destroyed; return this; }
};
void Deallocate(void* p) { assert(p); ++raw; }
struct Tester { ClickGroup groups[9]; ClickArray list1a4, list1b4, list64, list74; };
struct Book { BkGroup m_groups[9]; };
int main() {
''' + '\n'.join(cases) + r'''
    int menu, i;
    unsigned m, j, k, l;
    Tester state{};
    Tester* DAT_011da2c8 = &state;
    Book book{};
    Book* DAT_011daa38 = &book;
    FUN_00791a80_shell button;
    ClickNode* clicks[] = {reinterpret_cast<ClickNode*>(&button), nullptr};
    ClickArray objects{{&methods, clicks, 2, 3}}, allocations{{&methods, clicks, 1, 3}};
    for (auto& group : state.groups) group = {objects, allocations};
    state.list1a4 = objects;
    state.list1b4 = state.list64 = state.list74 = allocations;
    for (auto& group : book.m_groups) {
        group.buttons = BkButtonList{{&methods, clicks, 1, 3}};
        group.displays = BkDisplayList{{&methods, clicks, 1, 3}};
    }
    freed = 0;
    for (int repeat = 0; repeat < 2; ++repeat) {
''' + tester[tester.index('    for (menu = '):tester.index('    if (DAT_011da2c8)')] + r'''
        assert(freed == 22 + 18 * repeat && destroyed == 10 && raw == 10);
''' + book[book.index('    i = 0;'):book.index('    if (DAT_011daa38)')] + r'''
        assert(freed == 40 && destroyed == 10 && raw == 10);
    }
}
''')


if __name__ == '__main__':
    run()
