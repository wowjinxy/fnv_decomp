"""Win32 master particle system: match the PC factory and the complete NiNode table."""
from x86_doors import block
from x86_scene_owners import OWNER, OB1


def master_particle(text, path):
    if path == 'src/bsshader/bstexturemanager.cpp':
        # C5DB90 used to be reconstructed here against a private list and a
        # second particle-array destructor. Keep both unrelated renderer calls.
        before, marker, tail = text.partition('void NiFree(void* p);')
        if not marker or tail.count('// @fnv') != 1 or '// @fnv 0x00c5db90' not in tail:
            raise ValueError('Review master destructor ownership')
        return before.rstrip() + '\n'
    if path == OB1:
        text = block(text, 'void* NiMalloc660(unsigned int uiSize);', 'struct Key8\n', '')
        return block(text, 'extern "C" char DAT_010c2fb4;', '#include "fnv_win32_texture_data.h"', '')
    if path != OWNER:
        return text
    text = block(text, 'void* __cdecl NiMalloc(unsigned int);', 'extern int DAT_010c1b2c;',
                 '#include "fnv_win32_master_particle.inl"\n\n')
    for begin, end in (
        ('extern int DAT_010c30b8;\nvoid NiFreeAlias(void*);', 'void __cdecl FUN_00c3f8c0();'),
        ('struct FUN_00c5dea0_Entry {', 'struct FUN_00c5ed60_Class {'),
        ('struct FUN_00c5e620_Class {', 'struct ObjA { void __thiscall BSTask_int64_DecRefCount(); };'),
        ('namespace fnv_00c5e4d0 {', 'struct FUN_00c5ede0_Class {'),
        ('struct ResetHelper {', '// @fnv 0x00c5e010'),
        # C5F080 still consumes C5E7A0Stream and the unsigned writer.
        ('struct Walk_TreeNode_cls', 'class C5E7A0Object;'),
        ('class C5E7A0Node {', '// BSTextureData : NiExtraData (RTTI vftable'),
        ('namespace fnv_00c5e350 {', '// Refresh every key whose time lags'),
        ('struct Node_00c5e080 {', 'struct C48Entry { int type; int a; int b; };'),
    ):
        text = block(text, begin, end, '')
    return text
