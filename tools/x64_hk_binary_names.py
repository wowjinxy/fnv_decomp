"""Win32 binary writer: class name indices and the temporary deduplication set."""


def port_binary_names(source):
    def change(old, new, count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'Review binary packfile names: {old}')
        source = source.replace(old, new)

    def span(start, end, replacement=''):
        i = source.index(start)
        j = source.index(end, i)
        change(source[i:j], replacement)

    # DBC960: finish fixups refer to names, not indices. The root record
    # carries its hkClass in word zero; ordinary objects use word one.
    span('struct KeyLookup\n', 'struct RootEntry\n')
    change('RootObject* object;', 'const hkClass* object;')
    change('struct LocalFixup\n{\n    int location;\n    int key;',
           'struct LocalFixup\n{\n    int location;\n    const char* key;')
    span('    KeyLookup keys;', '    LocalArray<SectionFixups>', '    FnvHkStringMap keys;\n')
    change('    WriterBool reverse;\n};', '''    WriterBool reverse;
};
static_assert(sizeof(SourceData) == 80 && offsetof(SourceData, keys) == 0x30);
static_assert(offsetof(SourceData, fixups) == 0x40 && offsetof(SourceData, reverse) == 0x4c);
static_assert(sizeof(RootEntry) == 24 && offsetof(WriterOwner, objectIndex) == 0x90);
static_assert(sizeof(LocalFixup) == 8 && offsetof(LocalFixup, key) == 4);''')
    change('int localKey = b->data[k].key;', 'const char* localKey = b->data[k].key;')
    change('source->keys.GetValue(', 'source->keys.getOrDefault(', 2)
    span('    RootObject* section;', '    ptr.ReleaseReference_00d60590();', '''    const hkClass* section = roots[objectIndex].object;
    ptr.WriteInt(0);
    ptr.WriteInt(source->keys.getOrDefault(section->getName(), -1));
''')
    # DBC6F0 takes exactly three stack arguments; the incoming writer
    # receiver is unused. Use DBCEA0's existing context, not a second view.
    span('struct FUN_00dbc6f0_cls_callee\n', 'struct FUN_00dbc6f0_cls_key\n', '''unsigned int __fastcall ComputeSignature(const hkClass*, void*, int);
int __cdecl hkString_strLen(const char*);

''')
    span('struct FUN_00dbc6f0_cls_bytes\n', 'static inline void S_Swap(')
    record = source[source.index('// @fnv 0x00dbc6f0'):source.index('void __stdcall hkBinaryPackfileWriter_writeClassName(')]
    span('// @fnv 0x00dbc6f0', 'struct Target\n')
    change('    virtual void c10(int a, int b);', '    virtual int c10(const void* data, int bytes);')
    change('context->clock1c->c10(pEntry->t00,', 'context->clock1c->c10(reinterpret_cast<const void*>(pEntry->t00),')
    change('    int unk30;\n    int unk34;\n    int unk38;\n    int unk3c;\n    Arr52 arr40;',
           '    FnvHkStringMap names;\n    Arr52 arr40;')
    change('struct ThisEntry\n', '''static_assert(sizeof(Src) == 80 && offsetof(Src, clock1c) == 0x1c);
static_assert(offsetof(Src, names) == 0x30 && offsetof(Src, flag4c) == 0x4c);

''' + record + '''void __stdcall hkBinaryPackfileWriter_writeClassName(Src* context, const hkClass* k, int absoluteDataStart)
{
    int signature = ComputeSignature(k, nullptr, 0);
    FUN_00dbc6f0_cls_key key;
    key.m_iValue = context->flag4c ? S_Rev(signature) : signature;
    key.m_byTag = 9;
    context->clock1c->c10(&key, 5);
    const char* name = k->getName();
    context->names.insert(name, context->clock1c->Get20() - absoluteDataStart);
    context->clock1c->c10(name, hkString_strLen(name) + 1);
}

struct ThisEntry
''')
    change('    void hkBinaryPackfileWriter_writeClassName(Src* context, void* k, int absoluteDataStart);', '')
    change('extern int __cdecl hkString_strLen(void* p);', '')
    change('hkString_strLen((void*)', 'hkString_strLen((const char*)', 2)
    # DBCEA0 owns only a temporary set; the file offsets above survive it.
    span('struct FUN_00d46d40_s\n', 'struct FUN_00d874b0_class\n')
    span('struct MapBool\n', 'struct Pair8\n')
    change('    int t04;', '    const hkClass* t04;')
    change('int saved4 = pEntry->t04;', 'const hkClass* saved4 = pEntry->t04;')
    change('virtual void write(ClockObj* c, int a, int b, Arr8* arr);',
           'virtual void write(ClockObj* c, int a, const hkClass* b, Arr8* arr);')
    change('    return ((FUN_00d46d40_s*)t04)->FUN_00d46d40();',
           '    static_assert(sizeof(ThisEntry) == 24 && offsetof(ThisEntry, t04) == 4);\n    return t04->getName();')
    span('        LocObj locObj;', '        padUp(context->clock1c, 16);', '''        FnvHkStringMap seen;
        seen.init(0);
        const hkClass* builtin[] = {&g_0126cae8, &g_0126ca58, &g_0126cab8, &g_0126ca88};
        for (const hkClass* type : builtin)
        {
            seen.insert(type->getName(), 1);
            hkBinaryPackfileWriter_writeClassName(context, type, stats->start);
        }
        for (j = 0; j < entries.m_iElementCount; ++j)
        {
            int index = seen.find(entries.m_data[j].getName());
            char present;
            if (!*seen.valid(&present, index))
            {
                seen.insert(entries.m_data[j].getName(), 1);
                hkBinaryPackfileWriter_writeClassName(context, entries.m_data[j].t04, stats->start);
            }
        }
''')
    change('        locObj.FreeBuffer();', '        seen.release();')
    return source
