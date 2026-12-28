"""Keep the ItemChange list's base initialization independent of Havok."""


def listbox_base(text, path):
    if path != 'src/fallout/interface/listbox.cpp':
        return text

    # PC 730810 invokes 7240c0 on this before constructing the list at +4.
    # Use the mapped initializer, not Parent (a viewer adjustor fixture) or
    # the unrelated empty constructor in the recipe unit.
    declaration = """struct FUN_007240c0_shell
{
    int* vtable;
    void* __thiscall DoNothing_007240c0();
};"""
    old = """struct Parent
{
    void* vptr;
    Parent();
};
struct FUN_00730810 : Parent"""
    new = declaration + """
struct ItemChangeListBase : FUN_007240c0_shell
{
    ItemChangeListBase() { DoNothing_007240c0(); }
};
static_assert(sizeof(ItemChangeListBase) == 4, "ListBox list starts at +4");
struct FUN_00730810 : ItemChangeListBase"""
    for before, after in ((declaration, ''), (old, new),
                          ('    vptr = &DAT_01070890;',
                           '    vtable = reinterpret_cast<int*>(&DAT_01070890);')):
        if text.count(before) != 1:
            raise ValueError('Unexpected ItemChange list declaration: ' + before)
        text = text.replace(before, after)
    return text
