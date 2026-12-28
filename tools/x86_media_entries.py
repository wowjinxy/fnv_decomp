"""Win32 aggregate teardown, media-format ownership and secondary entry."""
from x86_doors import block, edit

MEDIA = 'src/staging/blk_009e0000_o2.cpp'


def media_entries(text, path):
    if path != MEDIA:
        return text
    text = edit(text, 'struct FUN_009fddd0_class\n',
                'void __cdecl FormHeapFreeAndLog_00401030(void*);\nstruct FUN_009fddd0_class\n')
    text = edit(text, '''    ProcessAndReturnValue_009fd3c0();
    if (a & 1)
        delete this;''', '''    ProcessAndReturnValue_009fd3c0();
    if (a & 1)
        FormHeapFreeAndLog_00401030(this);''')
    text = block(text, 'void __stdcall Object_ReleaseMediaTypeData(SpectatorPackage*);',
                 'int __fastcall Object_UpdateFields_009fce80(int);', '''struct FUN_009f9c20_cls;
void __stdcall Object_ReleaseMediaTypeData(FUN_009f9c20_cls*);
extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void* pv);

// @fnv 0x009f9cb0
void __stdcall Runtime_ProcessState_009f9cb0(FUN_009f9c20_cls* media)
{
    if (media)
    {
        Object_ReleaseMediaTypeData(media);
        CoTaskMemFree(media);
    }
}

''')
    text = edit(text, 'void __stdcall Object_ReleaseMediaTypeData(SpectatorPackage* pkg);',
                '''static_assert(offsetof(FUN_009f9c20_cls, m_3c) == 0x3c);
static_assert(offsetof(FUN_009f9c20_cls, m_40) == 0x40);
static_assert(offsetof(FUN_009f9c20_cls, m_44) == 0x44);''')
    text = edit(text, 'void __fastcall Object_ForwardCall_009f9c60(SpectatorPackage* self, void*)',
                'void __fastcall Object_ForwardCall_009f9c60(FUN_009f9c20_cls* self, void*)')
    text = block(text, 'int __cdecl FormHeapFreeAndLog_00401030(int);\n\nclass SubA4',
                 '// @fnv 0x009fa1f0', '''class SubA4
{
  public:
    unsigned int unk00, unk04, unk08, unk0c;
    ~SubA4() { fnv_009fce80::Object_UpdateFields_009fce80(); }
};

class SubB34
{
  public:
    FUN_009f9c20_cls media;
    ~SubB34() { Object_ForwardCall_009f9c60(&media, nullptr); }
};

class FUN_009fa1f0_cls
{
  public:
    unsigned int unk00;
    SubA4 m_04;
    void* m_14;
    unsigned char unk18[0x1c];
    SubB34 m_34;
    ~FUN_009fa1f0_cls();
};
static_assert(offsetof(FUN_009fa1f0_cls, m_04) == 4);
static_assert(offsetof(FUN_009fa1f0_cls, m_14) == 0x14);
static_assert(offsetof(FUN_009fa1f0_cls, m_34) == 0x34);

''')
    text = edit(text, 'struct S009fd3c0_FUN_009fa1f0_class\n{\n    void FUN_009fa1f0();\n};', '')
    text = edit(text, '    return reinterpret_cast<S009fd3c0_FUN_009fa1f0_class*>(base + 8)->FUN_009fa1f0();',
                '    reinterpret_cast<FUN_009fa1f0_cls*>(base + 8)->~FUN_009fa1f0_cls();')
    start = text.rindex('// sub ecx,8; jmp target', 0, text.index('virtual void FUN_009fdd50();'))
    end = text.index('// FUN_009fdd60:', start)
    if text[start:end].count('// @fnv ') != 1:
        raise ValueError('Review media secondary')
    return edit(text, text[start:end], '''struct AggregateMediaEntry
{
    FUN_009fddd0_class* Destroy(int flags);
};
// @fnv 0x009fdd50
FUN_009fddd0_class* AggregateMediaEntry::Destroy(int flags)
{
    auto* owner = reinterpret_cast<unsigned char*>(this) - 8;
    return reinterpret_cast<FUN_009fddd0_class*>(owner)->FUN_009fddd0(flags);
}

''')
