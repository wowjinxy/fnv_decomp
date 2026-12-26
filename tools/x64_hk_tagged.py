"""Win32 raw hkStringPtr slots using the Havok router's allocation header."""
from x64_hk_string_calls import STAGE, STATS

COLLECTOR = STATS + 'stream/hkstreamstatisticscollector'
SCENE = 'src/havok/common/scenedata/'


def port_hk_tagged(source, path):
    def change(old, new='', count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'{path}: expected {count} {old!r}, got {source.count(old)}')
        source = source.replace(old, new)

    def cut(first, last, replacement=''):
        start = source.index(first)
        change(source[start:source.index(last, start)], replacement)

    if path == STAGE + '00ca0000_o2.cpp':
        change('void* strDup(char* s)', 'void* strDup(const char* s)')
        cut('namespace fnv_00cb0b80 {', 'extern volatile int cbCount;',
            '#include "fnv_win32_hk_tagged.inl"\nnamespace fnv_00cb0b80 {\n')
        change('    StringSlot slot = {cbOut};\n    assign_00cb0b10(cbText, cbCount, slot);',
               '    FnvHkTagged::assign(cbOut, cbText, cbCount);')
        cut('    m_data = DAT_01268358;', '    return this;', '    FnvHkTagged::construct(&m_data, string);\n')
        cut('extern unsigned int DAT_01268358;', 'void zz_probe_call(')
        cut('    StringStorageCB* self = ref.ptr;', '// src: HAVOK_LIB 0x00cb0b10',
            '    FnvHkTagged::assign(&ref.ptr->handle, text, count);\n}\n\n')
        change('    handle = DAT_01268358;', '    FnvHkTagged::construct(&handle);')
        cut('extern int DAT_01268358;\nvoid CB0Free', 'struct CB0StringPtr')
        cut('struct CB0SelfRef\n', '// @fnv 0x00cb0bd0')
        cut('    m_pcText = DAT_01268358;', '}\n', '    FnvHkTagged::construct(&m_pcText, strRef.cString());\n')
        cut('void __cdecl hkMemoryRouter_easyFree(void*, void*);\n\nextern int DAT_01268358;', 'void StringSetCaller(')
        change('    StringSlot r = {slot};\n    assign_00cb0b10(r, s, len);', '    FnvHkTagged::assign(slot, s, len);')
        cut('static volatile int g_helperSink;', '// @fnv 0x00cb0c00')
        change('    int x = assign_00cb0b10(0, -1, p);\n    (void)x;',
               '    FnvHkTagged::release(reinterpret_cast<void*>(p));')
        change('struct SStringPtr\n{\n', 'struct SStringPtr\n{\n    unsigned tagged;\n', 2)
        change('''struct SelfRef
{
    void* p;
};
static int g_sink;
// src: HAVOK_LIB 0x00cb0b10
static __declspec(noinline) void assign_00cb0b10(SelfRef ptr, const char* s, int len)
{
    g_sink = (int)s + len;
    *(int*)ptr.p = g_sink;
}
''', count=2)
        for limit in ('-1', 'len'):
            change('    SelfRef ref;\n    ref.p = this;\n    assign_00cb0b10(ref, s, ' + limit + ');',
                   '    FnvHkTagged::assign(&tagged, s, ' + limit + ');')
        change('    CB0SelfRef self = {(CB0StringPtr*)this};\n    assign_00cb0b10(self, other.cString(), -1);',
               '    FnvHkTagged::assign(&m_pcText, other.cString());')
        return source
    elif path in (COLLECTOR + '.cpp', COLLECTOR + '_ehsc_noehsc_variant.cpp'):
        cut('    void InitializeTextHandle(const char* s);', '};', '''    void InitializeTextHandle(const char* s) { FnvHkTagged::construct(&tagged, s); }
    void FUN_00cb0bd0(const MonitorString& s) { FnvHkTagged::construct(&tagged, FnvHkTagged::read(&s.tagged)); }
    void Object_UpdateFields_00cb0c00() { FnvHkTagged::release(&tagged); }
''')
    elif path == 'src/havok/common/base/reflection/registry/hkvtableclassregistry.cpp':
        change('    void FUN_00cb0a60();', '    void FUN_00cb0a60() { FnvHkTagged::construct(&value); }')
        change('    void Object_UpdateFields_00cb0c00();',
               '    void Object_UpdateFields_00cb0c00() { FnvHkTagged::release(&value); }')
    elif path == SCENE + 'attributes/hkxsparselyanimatedstringclass.cpp':
        change('    void Object_UpdateFields_00cb0c00() throw();\n')
        change('        Object_UpdateFields_00cb0c00();', '        FnvHkTagged::release(&m_ptr);')
    elif path == SCENE + 'material/hkxtexturefileclass.cpp':
        change('    void Object_UpdateFields_00cb0c00();\n')
        for field in ('part10', 'part0c', 'part08'):
            change(field + '.Object_UpdateFields_00cb0c00();', 'FnvHkTagged::release(&' + field + '.unk00);')
    elif path == SCENE + 'scene/hkxscene.cpp':
        change('    FUN_00cb0a60();', '    FUN_00cb0a60() : m_pcText(nullptr) {}')
        change('    void Object_UpdateFields_00cb0c00();\n')
        change('    void Object_UpdateFields_00cb0c00() throw();\n')
        for field in ('unk0c', 'unk08', 'm_name'):
            change(field + '.Object_UpdateFields_00cb0c00();', 'FnvHkTagged::release(&' + field + ');')
    elif path == STAGE + '00d80000_o2_rtm_variant.cpp':
        change('extern "C" void __cdecl CopyIfNonEmpty(char*, const char*, int);')
        return '#include "fnv_win32_hk_dup.h"\n' + source
    else:
        return source
    return '#include "fnv_win32_hk_tagged.h"\n' + source
