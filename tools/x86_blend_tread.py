"""Win32 tread phase blend and its controller's 0x34-byte array elements."""
from x86_doors import block, edit
from x86_blend_loaders import ANIM, SDM, check_functions
from x86_blend_transform import STAGE

TREAD = ANIM + 'bsblendtreadtransfinterpolator.cpp'
CONTROL = ANIM + 'bsmultitargettreadtransfcontroller.cpp'
STORAGE = ANIM + 'bsmultitargettreadtransfcontroller_ehsc_noehsc_variant.cpp'


def blend_tread(text, path):
    if path == SDM:
        factory = 'BSBlendTreadTransfInterpolator_CreateObject'
        if 'static const char s_sz67[] = "BSBlendTreadTransfInterpolator";' not in text:
            raise ValueError('Review tread registration')
        text = edit(text, f'void {factory}();', f'NiObject* __cdecl {factory}();')
        return edit(text, f'FUN_00a64900(s_sz67, {factory});',
                    f'NiStream::RegisterObjectLoader(s_sz67, {factory});')
    if path == 'include/BSBlendTreadTransfInterpolator.h':
        return edit(text, '    bool Update(float, NiObjectNET*, NiQuatTransform&);', '''    BSBlendTreadTransfInterpolator();
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;''')
    if path == TREAD:
        return samples(text)
    if path in (STAGE + '.cpp', STAGE + '_noehsc_variant.cpp'):
        text = edit(text, 'extern "C" void __fastcall NiBlendInterpolator_NiBlendInterpolator(void*);\n', '')
        text = block(text, 'void __fastcall NiBlendInterpolator_NiBlendInterpolator(void*);',
                     'struct CloningProcess;' if path == STAGE + '.cpp' else 'struct FUN_00a44850_holder', '')
        if path == STAGE + '.cpp':
            text = block(text, '// Allocates a 0x34-byte BSFadeNode, runs FUN_00a36890', '// @fnv 0x00a4d6d0', '')
            return block(text, 'struct FUN_00a42f80_base', 'struct FUN_00a44830_base', '')
        return edit(text, 'void* __cdecl BSBlendTreadTransfInterpolator_CreateObject();', '')
    if path == STORAGE:
        return storage(text)
    if path == CONTROL:
        # The compiler owns the vector deleting destructor for the typed array.
        text = block(text, 'struct TreadElem_00a35b90', 'struct Entry_00a35fe0', '')
        text = block(text, 'extern char DAT_011f6238;', 'struct S00a35960_Cls', '''#include "fnv_win32_tread_storage.h"

''')
        text = edit(text, 'S00a35960_Obj* m34;', 'BSBlendTreadTransfInterpolator* m34;')
        text = edit(text, '    void** m3c;\n    unsigned short m40;', '    NodeA35** m3c;\n    unsigned short m40;')
        return block(text, '    S00a35960_Obj* pObj = m34;', '    FUN_00a6d290();', '''    *reinterpret_cast<void**>(this) = &DAT_01096694;
    ReleaseTreadStorage(m34, m3c, m40);
''')
    return text


def samples(text):
    check_functions(text, 'a432d0 a42fe0 a42ff0 a39100 a43160 a40a00 a40a10 a42fc0 a42fd0 a43040 a36890')
    text = ('#include "fnv_win32_blend_tread.inl"\n\n' +
            text[text.index('// @fnv 0x00a432d0'):text.index('struct GlobalObjectO2_00a7b610;')] +
            text[text.index('// @fnv 0x00a43160'):text.index('void __cdecl NiBlendInterpolator_RegisterStreamables();')] +
            text[text.index('// @fnv 0x00a43040'):text.index('static volatile float BlendTimeValue')])
    text = edit(text, 'item.interpolator', 'item.m_spControllerInterpolator.m_pObject', 3)
    text = edit(text, 'item.normalizedWeight', 'item.m_fNormalizedWeight', 3)
    text = edit(text, 'item.time', 'item.m_fLastEvaluationTime')
    text = edit(text, '-3.4028234663852886e38f', '-FLT_MAX', 6)
    text = edit(text, 'arTransform.qy != -3.4028234663852886e38', 'arTransform.qy != -FLT_MAX')
    return block(text, '            NiQuaternion qRotation =', '        }\n        return true;', '''            auto rotation = TransformChannels::Rotation(arTransform);
            rotation.MakeUnitLength();
            TransformChannels::Store(arTransform, rotation);
''')


def storage(text):
    check_functions(text, 'a35a80')
    text = '#include "fnv_win32_tread_storage.h"\n\n' + text[text.index('// @fnv 0x00a35a80'):]
    text = edit(text, 'new (ArrayCount(usCount)) FUN_00a42f60[usCount]', 'new BSBlendTreadTransfInterpolator[usCount]')
    text = edit(text, 'FnvWin32InterlockedIncrement(&entries[i].refs);', 'entries[i].NiRefObject::IncRefCount();')
    text = edit(text, 'FUN_00ec61c0(nodes, 0,', 'std::memset(nodes, 0,')
    return edit(text, '            nodes[i] = new NodeA35();', '''            if (auto* p = g_memoryManager.Allocate(sizeof(NodeA35)))
                nodes[i] = ::new (p) NodeA35{};''')
