"""Win32: construct the real base at each NiStream loader entry point."""
from x86_doors import block, edit
from x86_startup_loaders import ANIM, MAIN, STAGE


def startup_constructors(text, path):
    if path == STAGE + 'blk_00a60000_o2.cpp':
        text = '#include <new>\n#include "NiGeometry.h"\n' + text
        text = block(text, 'struct A5FC10Stub\n', 'struct This;', '''// @fnv 0x00a60070
NiObject* __cdecl CreateA5FC10Stub()
{
    static_assert(sizeof(NiSourceTexture) == 0x48);
    void* storage = NiMemObject::operator new(sizeof(NiSourceTexture));
    return storage ? ::new (storage) NiSourceTexture : nullptr;
}

''')
        # A74750: A80540 constructs NiGeometry. The final NiLines table
        # is still a distinct dependency, not the base geometry table.
        return block(text, 'struct SceneFactoryObject\n', '#include "fnv_win32_processor.h"', '''// @fnv 0x00a74750
NiObject* __cdecl CreateSceneFactoryObject()
{
    static_assert(sizeof(NiGeometry) == 0xc4);
    auto* object = static_cast<NiGeometry*>(NiMemObject::operator new(sizeof(NiGeometry)));
    if (object)
    {
        object->NiGeometry::NiGeometry();
        *reinterpret_cast<void**>(object) = &DAT_0109d55c;
    }
    return object;
}

''')
    if path == MAIN + 'nioldscreenspace.cpp':
        text = edit(text, 'void __fastcall ConstructNiRefObject(NiRefObject*);', '')
        return edit(text, 'ConstructNiRefObject((NiRefObject*)p);',
                    'static_cast<NiObject*>(p)->NiObject::NiObject();')
    if path == STAGE + 'blk_00a40000_o2.cpp':
        text = edit(text, '    void FUN_00a5d3a0();\n', '')
        return edit(text, 'p->FUN_00a5d3a0();', '''static_assert(sizeof(NiObject) == 8 && sizeof(A51BF0) == 0x18);
        reinterpret_cast<NiObject*>(p)->NiObject::NiObject();''')
    if path == STAGE + 'blk_00a80000_o2.cpp':
        text = '#include "NiGeometryData.h"\n#include "NiTriShape.h"\n' + text
        text = edit(text, '    void FUN_00a67c00();\n', '')
        text = edit(text, '    void FUN_00a87140_ctor();\n', '')
        text = edit(text, 'obj->FUN_00a67c00();', '''static_assert(sizeof(NiGeometryData) == offsetof(NiPairHolder, unk40));
        static_assert(sizeof(NiPairHolder) == 0x44);
        reinterpret_cast<NiGeometryData*>(obj)->NiGeometryData::NiGeometryData();''')
        return edit(text, 'p->FUN_00a87140_ctor();', '''static_assert(sizeof(NiTriShape) == offsetof(FUN_00a87140_class, m_c4));
        static_assert(sizeof(FUN_00a87140_class) == 0xd0);
        reinterpret_cast<NiTriShape*>(p)->NiTriShape::NiTriShape();''')
    if path == STAGE + 'blk_00a20000_o2.cpp':
        text = '#include "NiInterpController.h"\n' + text
        return edit(text, '''    static void* operator new(size_t uiSize);
    ControllerBase() throw();''', '''    ControllerBase() throw()
    {
        static_assert(sizeof(ControllerBase) == sizeof(NiInterpController));
        reinterpret_cast<NiInterpController*>(this)->NiInterpController::NiInterpController();
    }''')
    if path == 'include/NiFlipController.h':
        return edit(text, '    void* __thiscall FUN_00a4f820();\n', '')
    if path == ANIM + 'niflipcontroller.cpp':
        text = '#include <new>\n' + text
        text = edit(text, 'return reinterpret_cast<NiObject*>(((NiFlipController*)p)->FUN_00a4f820());',
                    'return ::new (p) NiFlipController;')
        text = edit(text, 'void* p = NiMemObject::operator new(0x54);',
                    'static_assert(sizeof(NiFlipController) == 0x54);\n    void* p = NiMemObject::operator new(sizeof(NiFlipController));')
        return edit(text, 'pkObject = (NiFlipController*)pkObject->FUN_00a4f820();',
                    'pkObject = ::new (pkObject) NiFlipController;')
    return text
