"""Separate Win32 00620B80 reads by receiver, not by the folded name."""


def port_havok_object(source, path):
    header = '#include "fnv_win32_havok_object.h"\n'
    remove = ('int __fastcall GetReferenceFlags(void*);', '')
    if path == 'src/fallout/ai/actor.cpp':
        edits = [remove, ('    ::TESPackage* ppack;\n    ppack = (::TESPackage*)GetReferenceFlags(this);',
                          '    auto* ppack = FnvHavok::borrowed<ProxyHolder>(this);')]
    elif path == 'src/fallout/magic/bhkcharacterlistenerspell.cpp':
        edits = [remove, ('(ProxyHolder*)GetReferenceFlags(this)', 'FnvHavok::borrowed<ProxyHolder>(this)')]
    elif path == 'src/fallout_shared/bipedanim.cpp':
        # 004AE750 forwards a nullable word. Its users do not all supply
        # a physics wrapper, so preserve the existing word-return ABI.
        header = '#include <cstring>\n'
        edits = [remove, ('    return p ? GetReferenceFlags(p) : 0;', '''    int word = 0;
    if (p)
        std::memcpy(&word, static_cast<const char*>(p) + 8, sizeof(word));
    return word;''')]
    elif path == 'src/fallout_shared/globalfunc.cpp':
        edits = [remove, ('int __fastcall GetReferenceFlags(bhkWorldObject*);', ''),
                 ('int __fastcall GetReferenceFlags(int* obj);', ''),
                 ('result && GetReferenceFlags(result)', 'result && FnvHavok::borrowed(result)'),
                 ('int r = GetReferenceFlags(w);', 'auto* r = FnvHavok::borrowed(w);'),
                 ('if (r == ((int*)arData)[4])', 'if (r == reinterpret_cast<void*>(((int*)arData)[4]))'),
                 ('int result = GetReferenceFlags(obj);', 'auto* result = FnvHavok::borrowed(obj);'),
                 ('arData[4] = result;', 'std::memcpy(arData + 4, &result, sizeof(result));')]
    elif path == 'src/fallout_shared/havok/teshavokutilities.cpp':
        edits = [remove, ('reinterpret_cast<FUN_0043b5b0_shell*>(GetReferenceFlags(this))',
                          'FnvHavok::borrowed<FUN_0043b5b0_shell>(this)'),
                 ('    CollisionShape* GetShape();', ''), ('wrapper_2->GetShape()', 'FnvHavok::borrowed<CollisionShape>(wrapper_2)'),
                 ('    PhysicsState* GetReferenceFlags();', ''), ('body->GetReferenceFlags()', 'FnvHavok::borrowed<PhysicsState>(body)')]
    elif path == 'src/staging/blk_00620000_od.cpp':
        edits = [remove, ('(FUN_00cac980_Holder*)GetReferenceFlags(this)', 'FnvHavok::borrowed<FUN_00cac980_Holder>(this)'),
                 ('    BodyCollection628* GetReferenceFlags();', ''),
                 ('body->GetReferenceFlags()', 'FnvHavok::borrowed<BodyCollection628>(body)')]
    elif path == 'src/fallout_shared/tesdatahandler.cpp':
        header = '#include <cstddef>\n'
        edits = [('    return reinterpret_cast<TESObjectREFR*>(self)->GetFlags();', '''    static_assert(offsetof(NavMeshCollection, meshes) == 0);
    static_assert(offsetof(BSSimpleArray<NavMeshPtr>, iSize) == 8);
    return self->meshes.iSize;''')]
    elif path in ('src/fallout_shared/tesobjectcell_ctx3_variant.cpp', 'src/unmapped/as_object.cpp'):
        header = ''
        edits = [(remove[0], 'unsigned int __fastcall GetNavMeshCollectionFlags(NavMeshCollection*);'),
                 ('i < GetReferenceFlags(', 'i < GetNavMeshCollectionFlags(')]
    else:
        return source
    for old, new in edits:
        if source.count(old) != 1:
            raise ValueError(f'Expected one {old!r} in {path}')
        source = source.replace(old, new)
    return header + source
