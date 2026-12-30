"""Win32 BSAnimNotes factory, stream passes and array ownership."""
from x86_bool_data import ANIM, SDM
from x86_doors import block, edit

UNIT = ANIM + 'bsanimnote.cpp'


def anim_notes(text, path):
    if path == SDM:
        if 'static const char s_sz62[] = "BSAnimNotes";' not in text:
            raise ValueError('Check BSAnimNotes loader name')
        text = edit(text, 'void BSAnimNotes_CreateObject();', 'NiObject* __cdecl BSAnimNotes_CreateObject();')
        return edit(text, 'FUN_00a64900(s_sz62, BSAnimNotes_CreateObject);',
                    'NiStream::RegisterObjectLoader(s_sz62, BSAnimNotes_CreateObject);')
    if path == 'include/BSAnimNotes.h':
        return block(text, '    virtual ~BSAnimNotes();', '    NiObject** NoteA;', '''    static const NiRTTI ms_RTTI;
    ~BSAnimNotes() override;
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;

''')
    if path != UNIT:
        return text
    # Preserve BSAnimNote (singular) and the collection's typed registration loop.
    text = block(text, 'extern "C" void* g_011f3f00;', 'struct TimedTextEntry',
                 '#include "fnv_win32_anim_notes.inl"\n\n')
    text = block(text, 'extern int DAT_01097dd4;', 'bool __stdcall IsSameAs(NiObject*);', '')
    text = block(text, 'extern MemoryManager g_memoryManager;', '// FUN_00a84c70', '')
    text = block(text, '// Links the base object from the stream,', '// GetViewerStrings for an animation note:', '')
    text = block(text, 'void __cdecl AppendCameraPathEntries();', 'template <class T> inline void NiBinaryStreamSave', '')
    return block(text, 'template <class T> inline void B80SaveBinary', 'template <class T> inline void StreamLoadBinary', '')
