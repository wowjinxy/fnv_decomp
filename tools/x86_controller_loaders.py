"""NiAnimationSDM: restore the NiObject* loader contract at Win32 entries."""
from x86_controller_targets import ANIM, PARTICLE
from x86_doors import block, edit

SDM = ANIM + 'nianimationsdm.cpp'
SEQUENCE_CTOR = 'src/staging/blk_00a20000_o2_fpfast_variant.cpp'
# Registration indices in 00A2D8A0; see 00A55300, 00A4CDE0, 00A4B270,
# 00A48750 and 00A45F50 respectively. LookAt is not NiMorphData.
LOADERS = {
    'NiBoneLODController': (8, 'CreateBoneLODController', 0x68),
    'NiControllerManager': (25, 'NiControllerManager_CreateObject', 0x7C),
    'NiControllerSequence': (26, 'NiControllerSequence_CreateObject', 0x74),
    'NiLookAtController': (39, 'CreateMorphData', 0x3C),
    'NiPathController': (44, 'NiPathController_CreateObject', 0x64),
    'NiRollController': (49, 'NiRollController_CreateObject', 0x3C),
    'NiTextureTransformController': (55, 'NiTextureTransformController_CreateObject', 0x50),
    'NiUVController': (59, 'NiUVController_CreateObject', 0x50),
    'NiVisController': (61, 'NiVisController_CreateObject', 0x38),
    'BSFrustumFOVController': (69, 'BSFrustumFOVController_CreateObject', 0x38),
}


def controller_loaders(text, path):
    if path == SEQUENCE_CTOR:
        # The 00A316A0 constructor's unwind path owns its text-key reference.
        if 'NiControllerSequence::NiControllerSequence() :' not in text:
            raise ValueError('Missing sequence constructor')
        return '#define FNV_X86_POINTER_DTOR\n#include "NiStringPalette.h"\n' + text
    if path == 'include/NiVisController.h':
        text = edit(text, 'size 0x38 (here 0x3c)', 'size 0x38')
        return edit(text, '\n    NiBoolInterpController* m_pkBoolInterpController;\n', '')
    if path in (PARTICLE + 'nipsysemitterctlr.cpp', ANIM + 'nimultitargettransformcontroller.cpp'):
        # 00A38E00 and 00A30330 first run the same 00A2F8C0 base initializer.
        old = ('void __fastcall ConstructInterpController(NiInterpController* controller) throw();'
               if path.startswith(PARTICLE) else 'void* __fastcall ConstructInterpController(void*) throw();')
        text = edit(text, old, 'void* __fastcall NiInterpController_NiInterpController(void*);')
        return edit(text, '    ConstructInterpController(', '    NiInterpController_NiInterpController(')
    if not path.startswith(ANIM):
        return text
    for cls, (slot, old, size) in LOADERS.items():
        factory = 'NiLookAtController_CreateObject' if cls == 'NiLookAtController' else old
        signature = 'NiObject* __cdecl ' + factory + '()'
        if cls in ('NiPathController', 'NiUVController'):
            signature += ' throw()'
        if path == SDM:
            name = f's_sz{slot:02d}'
            if f'{name}[] = "{cls}";' not in text:
                raise ValueError('Unexpected animation entry: ' + name)
            text = edit(text, f'void {old}();', signature + ';')
            text = edit(text, f'FUN_00a64900({name}, {old});',
                        f'NiStream::RegisterObjectLoader({name}, {factory});')
        elif path == ANIM + cls.lower() + '.cpp':
            result = cls if slot in (8, 44, 55, 59) else 'void'
            orig = result + '* ' + ('__cdecl ' if slot != 8 else '') + old + '()'
            # Preserve the existing nothrow specifications.
            text = edit(text, orig, f'NiObject* __cdecl {factory}()')
            if slot == 8:
                text = edit(text, 'BSFadeNode::operator new(0x68)', 'NiMemObject::operator new(0x68)', 2)
                text = edit(text, 'pkObject = pkObject->FUN_00a550b0();',
                            'pkObject = new (pkObject) NiBoneLODController;')
                text = edit(text, 'return p->FUN_00a550b0();', 'return new (p) NiBoneLODController;')
            elif slot == 25:
                # 00A2F6C0 and 00A2F850 both enter 00A2EED0, not a fade-node method.
                text = edit(text, 'namespace fnv_00a2f850 {',
                            'NiControllerManager* __fastcall ConstructControllerManager(NiControllerManager*) throw();\n'
                            'namespace fnv_00a2f850 {')
                text = edit(text, 'BSFadeNode* mem = (BSFadeNode*)BSFadeNode::operator new(0x7c);',
                            'void* mem = NiMemObject::operator new(sizeof(NiControllerManager));')
                text = edit(text, 'BSFadeNode* p = (BSFadeNode*)BSFadeNode::operator new(0x7c);',
                            'void* p = NiMemObject::operator new(sizeof(NiControllerManager));')
                text = edit(text, '(NiObject*)mem->FUN_00a2eed0()',
                            'ConstructControllerManager(static_cast<NiControllerManager*>(mem))')
                text = edit(text, 'return p->FUN_00a2eed0();',
                            'return ConstructControllerManager(static_cast<NiControllerManager*>(p));')
                # 00A2EF5D: allocate the listener on 011F6238 via 00AA3E40.
                text = block(text, 'struct MgrPoolStub', 'struct MgrBlendSet', '')
                text = '#include "fnv_native_allocator.h"\n' + edit(
                    text, 'DAT_011f6238.Alloc(0x10)', 'FnvMemory::Allocate(0x10)')
            elif slot == 26:
                # 00A326C0 and 00A344F0 use 00A316A0; leave the named overload alone.
                for allocator in ('A51BF0Base::operator new', 'Object_DispatchCommandFour'):
                    text = edit(text, f'void* p = {allocator}(0x74);',
                                'void* p = NiMemObject::operator new(sizeof(NiControllerSequence));')
                text = edit(text, 'return reinterpret_cast<NiControllerSequence*>(p)->FUN_00a316a0();',
                            'return ::new (p) NiControllerSequence;')
                text = edit(text, 'void* result = p ? ((NiControllerSequence*)p)->FUN_00a316a0() : 0;',
                            'auto* result = p ? ::new (p) NiControllerSequence : nullptr;')
            elif slot == 39:
                text = edit(text, 'BSFaceGenMorphData::operator new(sizeof(NiLookAtController))',
                            'NiMemObject::operator new(sizeof(NiLookAtController))')
            elif slot == 44:
                text = edit(text, 'Object_DispatchCommandFour(0x64)', 'NiMemObject::operator new(0x64)', 2)
                text = edit(text, 'm4c = DAT_01012054;', 'm4c = -1.0f;', 2)
            elif slot == 49:
                text = edit(text, 'BSFadeNode::operator new(0x3c)', 'NiMemObject::operator new(0x3c)')
                text = edit(text, 'return pFadeNode;', 'return static_cast<NiRollController*>(pFadeNode);')
            elif slot == 55:
                # 00A46950 and 00A468F0 both pass three zeros to 00A46740.
                text = edit(text, 'BSFadeNode::operator new(0x50)', 'NiMemObject::operator new(0x50)')
                text = edit(text, 'BSFadeNode::operator new(sizeof(NiTextureTransformController))',
                            'NiMemObject::operator new(sizeof(NiTextureTransformController))')
                text = texture_maps(text)
            elif slot == 61:
                text = visibility(text)
            elif slot == 69:
                # 00A42EE0 calls the float initializer 00A57640, not 00A57790.
                text = edit(text, 'extern int DAT_0109780c;',
                            'NiInterpController* __fastcall ConstructInterpController(NiInterpController*, void*);\n'
                            'extern int DAT_0109780c;')
                text = edit(text, 'BSFadeNode::operator new(0x38)', 'NiMemObject::operator new(0x38)')
                text = edit(text, 'NiFloatInterpController* pController = static_cast<NiFloatInterpController*>(p);',
                            'auto* pController = static_cast<BSFrustumFOVController*>(p);')
                text = edit(text, 'pController->Init();', 'ConstructInterpController(pController, nullptr);')
            return text + f'\nstatic_assert(sizeof({cls}) == {size:#x});\n'
    return text


def visibility(text):
    # 00A44F10 / 00A44EC0. Fastcall already supplies ECX; no need to cast
    # to a different calling convention to ignore the unused second register.
    text = edit(text, 'typedef NiBoolInterpController* (__thiscall* BoolInterpControllerConstructor)'
                '(NiBoolInterpController*);', '__forceinline NiVisController* InitializeVisController(void*);')
    text = block(text, '    void* mem = BSFadeNode::operator new(0x38);', '\n}',
                 '    void* mem = NiMemObject::operator new(sizeof(NiVisController));\n'
                 '    return mem ? InitializeVisController(mem) : nullptr;')
    text = edit(text, 'BSFaceGenMorphData::operator new(0x38)', 'NiMemObject::operator new(0x38)')
    text = edit(text, 'reinterpret_cast<BoolInterpControllerConstructor>(&ConstructBoolInterpController)(controller);',
                'ConstructBoolInterpController(controller, nullptr);')
    text = block(text, '// The shared header has no declaration for this controller base initializer.',
                 'extern void* DAT_0109ab44;',
                 'NiSingleInterpController* __fastcall ConstructSingleInterpController(NiSingleInterpController*);\n')
    return edit(text, 'reinterpret_cast<InterpControllerBaseInitializer>(&InitializeInterpControllerBase)(controller);',
                'ConstructSingleInterpController(static_cast<NiSingleInterpController*>(controller));', 2)


def texture_maps(text):
    # 00A46410 reads the shader array's logical size, not its capacity.
    text = block(text, 'struct FUN_00a46410_shell', 'struct FUN_00a461a0_shell', '''
static_assert(offsetof(TexturePropertyLayout, maps) == 0x20);
static_assert(offsetof(TexturePropertyLayout, shaders) == 0x2c);
static_assert(offsetof(TextureShaderMaps, data) == 4);
static_assert(offsetof(TextureShaderMaps, size) == 0xa);
static_assert(offsetof(NiTextureTransformController, m_pkMap) == 0x3c);
static_assert(offsetof(NiTextureTransformController, m_bShaderMap) == 0x40);
static_assert(offsetof(NiTextureTransformController, m_uiMapIndex) == 0x44);

unsigned int TexturePropertyLayout::UpdateState_00a46410()
{
    return shaders ? shaders->size : 0;
}

''')
    # 00A46420 only bounds-checks shader maps. Keep its cache-first behavior.
    return block(text, 'struct S7 : NiTextureTransformController',
                 '\n{\n    if (m_pkMap)', 'bool NiTextureTransformController::IsTextureMapValid()')
