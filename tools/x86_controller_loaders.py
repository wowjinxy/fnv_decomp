"""NiAnimationSDM: restore the NiObject* loader contract at five Win32 entries."""
from x86_controller_targets import ANIM
from x86_doors import edit

SDM = ANIM + 'nianimationsdm.cpp'
# Registration indices in 00A2D8A0; see 00A55300, 00A4CDE0, 00A4B270,
# 00A48750 and 00A45F50 respectively. LookAt is not NiMorphData.
LOADERS = {
    'NiBoneLODController': (8, 'CreateBoneLODController', 0x68),
    'NiLookAtController': (39, 'CreateMorphData', 0x3C),
    'NiPathController': (44, 'NiPathController_CreateObject', 0x64),
    'NiRollController': (49, 'NiRollController_CreateObject', 0x3C),
    'NiUVController': (59, 'NiUVController_CreateObject', 0x50),
}


def controller_loaders(text, path):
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
            result = 'void' if cls in ('NiLookAtController', 'NiRollController') else cls
            orig = result + '* ' + ('__cdecl ' if slot != 8 else '') + old + '()'
            # Preserve the existing nothrow specifications.
            text = edit(text, orig, f'NiObject* __cdecl {factory}()')
            if slot == 8:
                text = edit(text, 'BSFadeNode::operator new(0x68)', 'NiMemObject::operator new(0x68)', 2)
                text = edit(text, 'pkObject = pkObject->FUN_00a550b0();',
                            'pkObject = new (pkObject) NiBoneLODController;')
                text = edit(text, 'return p->FUN_00a550b0();', 'return new (p) NiBoneLODController;')
            elif slot == 39:
                text = edit(text, 'BSFaceGenMorphData::operator new(sizeof(NiLookAtController))',
                            'NiMemObject::operator new(sizeof(NiLookAtController))')
            elif slot == 44:
                text = edit(text, 'Object_DispatchCommandFour(0x64)', 'NiMemObject::operator new(0x64)', 2)
                text = edit(text, 'm4c = DAT_01012054;', 'm4c = -1.0f;', 2)
            elif slot == 49:
                text = edit(text, 'BSFadeNode::operator new(0x3c)', 'NiMemObject::operator new(0x3c)')
                text = edit(text, 'return pFadeNode;', 'return static_cast<NiRollController*>(pFadeNode);')
            elif slot == 59:
                text = edit(text, 'return Object_DispatchCommandFour(size);',
                            'return NiMemObject::operator new(size);')
            return text + f'\nstatic_assert(sizeof({cls}) == {size:#x});\n'
    return text
