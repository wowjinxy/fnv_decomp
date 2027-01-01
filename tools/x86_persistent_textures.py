"""PC A982D0 / E916D0 persistent texture factories, not two versions of a fade node."""
from x86_doors import block, edit
from x86_startup_loaders import MAIN, STAGE

DX = 'src/gamebryo2.2/corelibs/niconsolerenderer/'
DATA = 'NiPersistentSrcTextureRendererData'


def persistent_textures(text, path):
    if path == 'include/NiDX9Renderer.h':
        return edit(text, '    bool RegisterPersistentTextureLoader();\n', '')
    if path == 'include/' + DATA + '.h':
        # 010A080C: A89AF0 takes a source texture twice; only E7CD40 returns null.
        text = edit(text, '''    virtual void vf35();
    virtual void ReloadFromSource(NiSourceTexture&);
    virtual void* FinishSourceLoad(NiSourceTexture&);''', '''    virtual void ReloadFromSource(NiSourceTexture&);
    virtual void FinishSourceLoad(NiSourceTexture&);
    virtual void* vf37();''')
        text = block(text, '    void LinkPalette(', '    unsigned int GetWidth(', '')
        return edit(text, '    virtual ~' + DATA + '();', '    ' + DATA + '();\n    ~' + DATA + '() override;')
    if path == DX + 'niconsoletexturedata.cpp':
        # Both of the matching unit's private layouts are now real classes.
        # A981A0 belongs to NiTexture::RendererData in fnv_native_nitexture.
        if text.count('// @fnv ') != 2 or '0x00a981d0' not in text or '0x00a981a0' not in text:
            raise ValueError('Check additional texture constructors')
        return '#include "fnv_win32_texture_loaders.inl"\n'
    if path == STAGE + 'blk_00a80000_o2.cpp':
        text = block(text, 'namespace fnv_00a98240 {', 'extern int DAT_010a13ac;', '')
        text = edit(text, '''    void* p = NiMemObject::operator new(0x94);
    if (p)
        return reinterpret_cast<NiObject*>(((BSFadeNode*)p)->FUN_00a981d0());
    return 0;''', '''    void* p = NiMemObject::operator new(sizeof(NiPersistentSrcTextureRendererData));
    return p ? ::new (p) NiPersistentSrcTextureRendererData : nullptr;''')
        return '#include "NiPersistentSrcTextureRendererData.h"\n#include <new>\n' + text
    if path == DX + 'niconsolerenderer.cpp':
        text = edit(text, 'NiObject* NiPersistentSrcTextureRendererDataLoader();', '')
        text = edit(text, 'extern const char DAT_0109f0a0[];', '')
        return '#include "fnv_win32_texture_loaders.h"\n' + edit(text, ''' NiStream::UnregisterObjectLoader(DAT_0109f0a0);
 NiStream::RegisterObjectLoader(DAT_0109f0a0,NiPersistentSrcTextureRendererDataLoader);''',
            ' FnvTextures::RegisterDX9Loader();')
    if path == DX + 'niconsolepersistentsrctexturerendererdata.cpp':
        text = block(text, 'char __stdcall RegisterStreamables_00a98170(int);', 'struct FUN_00e90e40_Class', '')
        text = block(text, 'namespace fnv_00e916d0 {', 'extern int DAT_010efb7c;', '')
        return block(text, 'void __cdecl LinkPalette();', 'extern "C" int __cdecl rand();', '')
    if path == MAIN + 'nipersistentsrctexturerendererdata.cpp':
        return persistent_stream(text)
    return text


def persistent_stream(text):
    text = block(text, 'extern char const* const g_0126f9f8_arg1;', 'namespace fnv_00a982d0 {', '''
#include "fnv_win32_texture_loaders.h"
#include "fnv_win32_persistent_stream.inl"

''')
    text = edit(text, 'void __cdecl RegisterNiStreamFactory() throw();', '')
    text = edit(text, '''    NiStream::UnregisterObjectLoader("NiPersistentSrcTextureRendererData");
    RegisterNiStreamFactory();''', '    FnvTextures::RestoreDefaultLoader();')
    text = block(text, 'extern "C" void __cdecl _NiFreeAlias(void*);', '// @fnv 0x00a980e0', '')
    text = edit(text, '_NiFreeAlias(m_pucPixels);', '_NiFree_00aa10f0(m_pucPixels);')
    text = edit(text, DATA + '::LinkPalette(', DATA + '::LinkObject(')
    text = edit(text, DATA + '::RegisterStreamables_00a98170(', DATA + '::RegisterStreamables(')
    text = block(text, 'void __cdecl UpdateFields_00a98240();', 'inline bool IsKindOf_s(', '')
    text = edit(text, 'extern "C" int __cdecl memcmp(const void*, const void*, size_t);', '')
    text = edit(text, 'IsEqual_00a982f0(NiObject* pkObject)', 'IsEqual(NiObject* pkObject) const')
    text = edit(text, 'memcmp(m_pucPixels,', 'std::memcmp(m_pucPixels,')
    text = block(text, 'struct ViewerArray\n', 'inline unsigned int NiPersistentSrcTextureRendererData::GetWidth', '')
    text = edit(text, 'inline unsigned int NiPersistentSrcTextureRendererData::', 'unsigned int NiPersistentSrcTextureRendererData::', 4)
    text = edit(text, 'inline const unsigned int& NiPersistentSrcTextureRendererData::',
                'const unsigned int& NiPersistentSrcTextureRendererData::', 2)
    text = block(text, '// @fnv 0x00a98740', 'namespace fnv_00e75a70 {', '')
    head, sep, tail = text.partition('void* __cdecl _NiMalloc_00aa1070(unsigned int size);')
    if not sep or tail.count('// @fnv ') != 1 or '// @fnv 0x00a98090' not in tail:
        raise ValueError('Check persistent texture allocation unit')
    return head
