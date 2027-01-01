"""Restore the remaining NiMain/NiAnimation PC object-loader ABI on Win32."""
from x86_controller_targets import ANIM
from x86_doors import edit

MAIN = 'src/gamebryo2.2/corelibs/nimain/'
STAGE = 'src/staging/'
TREAD = 'BSMultiTargetTreadTransfController_CreateObject'
PERSISTENT = 'NiPersistentSrcTextureRendererData_CreateObject'
SCOPES = {TREAD: 'sa359d0', PERSISTENT: 'fnv_00a982d0', 'NiScreenPolygon_CreateObject': 'fnv_00a8ffc0'}
# Registration key, entry point, factory TU, reconstructed return type,
# expression returning an opaque zero-offset object, if not a C++ subtype.
MAIN_LOADERS = (
    ('NiLines', '00a74750', 'CreateSceneFactoryObject', STAGE + 'blk_00a60000_o2.cpp', 'SceneFactoryObject', 'object'),
    ('NiLinesData', '00a8a700', 'CreateNiPairHolder', STAGE + 'blk_00a80000_o2.cpp', 'NiPairHolder', 'obj'),
    ('NiPersistentSrcTextureRendererData', '00a982d0', 'NiPersistentSrcTextureRendererData_CreateObject',
     STAGE + 'blk_00a80000_o2.cpp', 'void', '((BSFadeNode*)p)->FUN_00a981d0()'),
    ('NiSourceTexture', '00a60070', 'CreateA5FC10Stub', STAGE + 'blk_00a60000_o2.cpp',
     'A5FC10Stub', 'object->NiSourceTexture_NiSourceTexture()'),
    ('NiSourceCubeMap', '00a60f30', 'CreateNiSourceCubeMap', MAIN + 'nisourcecubemap.cpp', 'NiSourceCubeMap', None),
    ('NiTextureEffect', '00a929b0', 'NiTextureEffect_CreateObject', MAIN + 'nitextureeffect.cpp',
     'void', 'obj->InitializeEffect()'),
    ('BSSegmentedTriShape', '00a87140', 'BSSegmentedTriShape_CreateObject', STAGE + 'blk_00a80000_o2.cpp',
     'FUN_00a87140_class', 'p'),
    ('NiScreenPolygon', '00a8ffc0', 'NiScreenPolygon_CreateObject', MAIN + 'nioldscreenspace.cpp', 'void', 'p'),
)
ANIM_LOADERS = (
    (27, '00a4f970', 'CreateNiFlipController', ANIM + 'niflipcontroller.cpp', 'void', '((NiFlipController*)p)->FUN_00a4f820()'),
    (33, '00a3b550', 'NiGeomMorpherController_CreateObject', ANIM + 'nigeommorphercontroller.cpp',
     'NiGeomMorpherController', None),
    (36, '00a4db60', 'NiKeyframeManager_CreateObject', ANIM + 'nikeyframemanager_o2_variant.cpp',
     'void', 'static_cast<AllocatedAnimationController*>(storage)->FUN_00a4da20()'),
    (42, '00a415a0', 'CreateA51BF0', STAGE + 'blk_00a40000_o2.cpp', 'A51BF0', 'p'),
    (43, '00a30330', 'CreateCtl', ANIM + 'nimultitargettransformcontroller.cpp', 'NiMultiTargetTransformController', None),
    (45, '00a3f4b0', 'CreateA51BF0Base', ANIM + 'nipathinterpolator.cpp', 'void', None),
    (68, '00a359d0', TREAD, STAGE + 'blk_00a20000_o2.cpp', 'ControllerBase', None),
)


def register(text, rows, old):
    text = edit(text, old, '')
    for key, _, fn, *_ in rows:
        tag = f's_sz{key}' if isinstance(key, int) else f'"{key}"'
        signature = 'NiObject* __cdecl ' + fn + '();'
        target = fn
        if fn in SCOPES:
            signature = 'namespace ' + SCOPES[fn] + ' { ' + signature + ' }'
            target = SCOPES[fn] + '::' + fn
        prefix = 'void ' if isinstance(key, int) else 'void __cdecl '
        text = edit(text, prefix + fn + '();', signature)
        text = edit(text, f'FUN_00a64900({tag}, {fn});', f'NiStream::RegisterObjectLoader({tag}, {target});')
    if 'FUN_00a64900(' in text:
        raise ValueError('Review outstanding loader registrations')
    return text.replace('via FUN_00a64900.', 'via NiStream::RegisterObjectLoader.')


def startup_loaders(text, path):
    if path == MAIN + 'nimainsdm.cpp':
        return register(text, MAIN_LOADERS, 'void __cdecl FUN_00a64900(const void*, void(__cdecl*)());')
    if path == ANIM + 'nianimationsdm.cpp':
        # A2DE70: all 71 entries unregister via A63520.
        text = edit(text, 'void __cdecl NiStream_UnregisterLoader(const char* pcClassName);', '')
        text = edit(text, 'NiStream_UnregisterLoader(s_sz', 'NiStream::UnregisterObjectLoader(s_sz', 57)
        return register(text, ANIM_LOADERS, 'void FUN_00a64900(const char*, void (*)());')
    if path == MAIN + 'nipersistentsrctexturerendererdata.cpp':
        # A98460 unregisters then re-registers the same class (0109F0A0).
        text = edit(text, 'extern char const* const DAT_0109f0a0;', '')
        text = edit(text, '(char const*)&DAT_0109f0a0', '"NiPersistentSrcTextureRendererData"', 2)
        decl = 'NiObject* __cdecl ' + PERSISTENT + '();'
        text = edit(text, decl, 'namespace ' + SCOPES[PERSISTENT] + ' { ' + decl + ' }')
        return edit(text, ', ' + PERSISTENT + ');', ', ' + SCOPES[PERSISTENT] + '::' + PERSISTENT + ');')
    changed = False
    for _, address, fn, owner, result, opaque in MAIN_LOADERS + ANIM_LOADERS:
        if owner != path:
            continue
        changed = True
        entry = text.index('// @fnv 0x' + address + '\n')
        pos = text.index(fn + '(', entry)
        start = text.rindex('\n', entry, pos) + 1
        end = text.index('\n}', pos) + 2
        if text[start:pos] not in (result + '* ', result + '* __cdecl '):
            raise ValueError('Factory signature changed at ' + address)
        body = 'NiObject* __cdecl ' + text[pos:end]
        # All 15 PC factories use AA13E0. Keep their individual construction
        # paths. Only the result of a local zero-offset view needs conversion,
        # never reinterpret a function pointer at registration.
        if opaque:
            body = edit(body, 'return ' + opaque + ';', 'return reinterpret_cast<NiObject*>(' + opaque + ');')
        if fn == TREAD:
            body = edit(body, 'return new Controller;', '''static_assert(sizeof(Controller) == 0x44);
    void* storage = NiMemObject::operator new(sizeof(Controller));
    return storage ? reinterpret_cast<NiObject*>(::new (storage) Controller) : nullptr;''')
        elif address == '00a3b550':
            body = edit(body, 'return new NiGeomMorpherController(0);', '''static_assert(sizeof(NiGeomMorpherController) == 0x44);
    void* storage = NiMemObject::operator new(sizeof(NiGeomMorpherController));
    return storage ? ::new (storage) NiGeomMorpherController(0) : nullptr;''')
        else:
            for allocator in ('BSFadeNode::operator new', 'NiObject::operator new', 'Object_DispatchCommandFour'):
                body = body.replace(allocator + '(', 'NiMemObject::operator new(')
        if body.count('NiMemObject::operator new(') != 1:
            raise ValueError('Review allocation at ' + address)
        text = text[:start] + body + text[end:]
    if changed:
        text = '#include "NiMemObject.h"\nclass NiObject;\n' + text
        if path == ANIM + 'nigeommorphercontroller.cpp':
            text = '#include <new>\n' + text
    return text
