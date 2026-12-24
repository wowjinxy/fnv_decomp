"""Give the native Tile node path one provider and keep x86 matching recipes."""

import re

from x64_fixes import replace_region
from x64_startup_objects import drop_functions


MENU = 'src/bsmenu/'
INTERFACE = 'src/fallout/interface/interfacemanager.cpp'
LOOKUP_HEADER = '#include "fnv_native_tile_lookup.h"\n'


def port_tile_storage(source):
    # The native implementations own the queues, trait storage, and their
    # destructors together. Never leave a second list for readers to walk.
    for start, end in (
        ('struct TV { bool IsVisible(); };', 'struct FUN_00a079d0_shell'),
        ('namespace fnv_00a077c0 {', 'namespace fnv_00a07c60 {'),
        ('struct FUN_00a00e90_shell : public Tile {', 'void __cdecl _FNV_Warning(const char*, ...);'),
        ('struct FUN_00a00f30_shell : public Tile {', 'struct FUN_00a0c900_shell {'),
        ('extern void* DAT_01094c2c;', '// @fnv 0x00a0ab70'),
        ('namespace fnv_00a07dc0 {', '// @fnv 0x00a08f20'),
        ('namespace sa040a0 {', 'extern int renderUpdateCount;'),
    ):
        source = replace_region(source, start, end, '')
    source = drop_functions(source, r'(?m)^void Tile_PromoteHibernators\(\)\s*\{')
    a = source.index('struct FUN_00a074d0_shell')
    b = source.index('struct FUN_00a07ed0_shell', a)
    source = source[:a] + source[a:b].replace('*(unsigned int*)((char*)this + 0x30)', 'uiFlags') + source[b:]

    # The three queries walk the very same controls as the fade tick.
    a = source.index('struct FUN_00a07ed0_shell')
    b = source.index('// Walks up the parent chain until a tile with a non-null NiNode', a)
    queries = source[a:b]
    queries = replace_region(queries, 'struct FUN_00a07ed0_shell', '// @fnv 0x00a07ed0', '')
    queries = replace_region(queries, 'struct FadeItem_00a07f30', '// @fnv 0x00a07f30', '')
    queries = replace_region(queries, 'namespace fnv_00a07fc0 {', '// @fnv 0x00a07fc0',
                             'extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();\n')
    queries = queries.replace('}  // namespace fnv_00a07fc0', '')
    queries = re.sub(r'FUN_00a07(?:ed0|fc0)_shell::', 'Tile::', queries)
    queries = re.sub(r'for \(\w+\* pfade = &DAT_011f3348;', 'for (auto* pfade = &FnvTile::fades;', queries)
    for old, new in (('m_pkNext', 'next'), ('m_item', 'item'), ('m_iValueId', 'trait'), ('pTile', 'tile'),
                     ('m_fAlpha', 'end'), ('iType', 'type'), ('m_uiState', 'time'), ('fDuration', 'duration')):
        queries = queries.replace('->' + old, '->' + new)
    source = source[:a] + queries + source[b:]

    a = source.index('namespace fnv_00a07c60 {')
    b = source.index('// @fnv 0x00a08f20', a)
    start = replace_region(source[a:b], 'namespace fnv_00a07c60 {', 'struct P09TileFade',
                           'namespace fnv_00a07c60 {\n')
    start = start.replace('void FUN_00a07c60_shell::StartFade', '}\nvoid Tile::StartFade')
    start = start.replace('}  // namespace fnv_00a07c60', '')
    start = start.replace('__declspec(dllimport) unsigned long __stdcall GetTickCount();', '')
    start = start.replace('    P09Fade* pFade;', '    using namespace fnv_00a07c60;\n    FnvTile::Fade* pFade;')
    start = replace_region(start, '        {\n            void* pMem = g_memoryManager.Allocate(0x1c);',
                           '        pFade->pTile', '        pFade = FnvTile::NewFade();\n')
    start = start.replace('DAT_011f3348.AddToHead(&pFade)', 'FnvTile::AddFade(pFade)')
    for old, new in (('pTile', 'tile'), ('m_iValueId', 'trait'), ('fStart', 'start'), ('m_fEndValue', 'end'),
                     ('fScaleMultiplier', 'duration'), ('m_uiState', 'time'), ('eType', 'type')):
        start = start.replace('pFade->' + old, 'pFade->' + new)
    return source[:a] + start + source[b:]


def port_tile_queues(source):
    # Replace the recipe-local queue types and 32-bit reaction keys. Actual
    # deletion must also remove the entries that the update loop consumes.
    source = replace_region(source, 'struct FlaggedTile {', 'class A0B1F0Tile {', '')
    source = replace_region(source, 'namespace fnv_00a07580 {', 'struct ClipRect {', '')
    end = '}  // namespace fnv_00a0a130'
    source = replace_region(source, 'namespace fnv_00a0a130 {', end, '').replace(end, '')
    source = source.replace('void __cdecl Tile_CheckHibernatingTiles();', '')
    source = source.replace('UpdateTreeNode* __cdecl Tile_GetNextDirtyTile(bool);', '')
    source = replace_region(source, 'extern void* DAT_011f3320;', 'extern bool DAT_011f32c9;', '')
    a = source.index('void __cdecl Tile_UpdateAll(bool abDoNiUpdate)')
    b = source.index('}  // namespace fnv_00a04200', a)
    update = source[a:b].replace('UpdateTreeNode* pTile;', 'Tile* pTile;')
    update = update.replace('while (GetPendingTiles())', 'while (FnvTile::PendingCount())')
    update = update.replace('pTile->flags', 'pTile->uiFlags').replace('pTile->changed', 'pTile->bNeedsNiUpdate')
    update = update.replace('pTile->GetParent()', 'pTile->pParent')
    update = update.replace('DAT_011d8a80->AddTileToUpdateList(pTile);', 'FnvTile::QueueModel(pTile);')
    update = update.replace('pTile->Tile_UpdateTile(true)', 'reinterpret_cast<UpdateTreeNode*>(pTile)->Tile_UpdateTile(true)')
    update = update.replace('pTile->FUN_00a011b0(', 'pTile->GetFloat(').replace('pTile->Tile_Set(', 'pTile->Set(')
    source = source[:a] + update + source[b:]

    source = replace_region(source, '    for (SimpleListA00<FadeNodeA00*>* pkIter2', '\n}', '    FnvTile::ClearFades();')
    source = source.replace('extern SimpleListA00<FadeNodeA00*> DAT_011f3348;', '')
    source = replace_region(source, 'struct FadeTile {', 'extern const float DAT_01094c18;',
                            'using FadeList = FnvTile::FadeLink;\nint __cdecl Tile_TextToTrait(const char*);\n')
    source = re.sub(r'inline NiAVObject\* modelOf\(FadeTile\* tile\)[^\n]*\n', '', source)
    a = source.index('void __cdecl Tile_UpdateFadeControls()')
    b = source.index('// 1 Nov: fnv_FloatToInt', a)
    # Collect finished items before erasing them. Preserve the original
    # AddToHead removal order without a second, separately allocated list.
    tick = replace_region(source[a:b], '    for (pending3=&local2;', '\n}',
                          '    for (auto it = finished.rbegin(); it != finished.rend(); ++it)\n        FnvTile::RemoveFade(*it);')
    tick = replace_region(tick, '    FadeList* list6 =', '    FadeList* local1;', '    std::vector<FnvTile::Fade*> finished;\n')
    tick = replace_region(tick, '    FadePending* pending3;', '    for (local1 =', '')
    tick = tick.replace('local2.AddToHead(', 'finished.push_back(')
    tick = tick.replace('reinterpret_cast<FadeList*>(&DAT_011f3348)', '&FnvTile::fades').replace('DAT_011f3348', 'FnvTile::fades')
    tick = tick.replace('static_cast<FadeTile* volatile&>(local1->item->tile)->GetType()', 'local1->item->tile->GetType()')
    tick = tick.replace('local1->item->tile->Tile_FadeIn3D(modelOf(local1->item->tile),',
                        'reinterpret_cast<FUN_00a08720_t*>(local1->item->tile)->Tile_FadeIn3D(local1->item->tile->spModel.m_pObject,')
    tick = tick.replace('->Tile_Set(', '->Set(').replace('->FUN_00a011b0(', '->GetFloat(')
    return '#include <vector>\n' + source[:a] + tick + source[b:]


def port_tiles(source, path):
    if path in (MENU + 'tilemenu.cpp', MENU + 'menu.cpp', MENU + 'tilemenu_decls.h'):
        source = source.replace('extern bool DAT_011f308f[];', '')
        source = source.replace('DAT_011f308f[id] = visible;', 'FnvMenu::SetVisible(id, visible);')
        source = source.replace('DAT_011f308f[id] = b;', 'FnvMenu::SetVisible(id, b);')
        source = source.replace('DAT_011f308f[menuClass] = false;', 'FnvMenu::SetVisible(menuClass, false);')
        # menu.cpp must also take ownership of the Tileptr key below.
        source = '#include "fnv_menu_visibility.h"\n' + source
    if path == 'include/Tile.h':
        source = source.replace('class NiNode;', 'class NiNode;\nclass NiAVObject;')
        return source.replace('        Extra(Tile* tile, NiNode* node);', '''        Extra(Tile* tile, NiNode* node);
        ~Extra() override;''').replace('    static Menu* FindMenuById(unsigned int menuID);', '''    static Tile* GetTileFromNode(NiAVObject* node);
    void SeverExtraData();
    void RemoveFadeItemsForTile(int trait);

    static Menu* FindMenuById(unsigned int menuID);''')

    if path == 'include/TileText.h':
        return source.replace('    virtual ~TileText();', '''    ~TileText() override;
    static void* operator new(size_t);
    static void operator delete(void*) noexcept;''')

    if path == 'src/fallout/interface/interface.cpp':
        source = replace_region(source, 'extern bool DAT_011f308f[];', 'namespace fnv_007027e0 {',
                                '''#include "fnv_menu_visibility.h"
static_assert(InterfaceInterfaceView::eFirstMenu == FnvMenu::First &&
              InterfaceInterfaceView::eLastMenu == FnvMenu::Last &&
              InterfaceInterfaceView::eLoadingMenu == FnvMenu::Loading);
bool __cdecl Menu_IsMenuVisible(int id) { return FnvMenu::IsVisible(id); }
bool Menu::IsMenuVisible(Interface::enumMenus id) { return Menu_IsMenuVisible(static_cast<int>(id)); }

''')
        # 0x00709930 is a deleting thunk, not a second (empty) base destructor.
        source = replace_region(source, '// Destructor for Tile; performs no additional cleanup',
                                '// Candidate for FUN_0079ffb0', '')
        source = drop_functions(source, r'(?m)^void Interface_TileIsBeingDeleted\(unsigned int apTile\)\s*\{')
        # The removed SetParent recipe used to incidentally emit two inline
        # specializations. Walk the actual child links, retaining the caller's
        # bound and null padding instead of casting to an unrelated list type.
        children = 'reinterpret_cast<NiTPointerListBase<NiTPointerAllocator<unsigned int>, Tile*>*>(&apDisplayTile->xChildren)'
        source = source.replace('void* pos = ' + children + '->GetHeadPos();',
                                'auto* pos = apDisplayTile->xChildren.m_pkHead;')
        source = source.replace(children + '->GetNext(pos);', 'pos->tile;\n                pos = pos->next;')
        return LOOKUP_HEADER + source + '''
void Interface_TileIsBeingDeleted(Tile* tile)
{
    FnvTile::ForgetTile(InterfaceManager_GetSingleton(), tile);
}
'''

    if path == MENU + 'tile3d_h_unit.cpp':
        # Construct the same member types as the native destructor.
        return replace_region(source, '// @fnv 0x00709860', None, '')

    if path == 'include/NiObjectNET.h':
        return source.replace('    bool AddExtraData(NiExtraData* extra);', '''    bool AddExtraData(NiExtraData* extra);
    NiExtraData* GetExtraData(const NiFixedString& key);
    NiPointer<NiExtraData> FindExtraData(const NiFixedString& key);''')

    if path == 'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolerenderstate.inl':
        # The native scene unit owns this lookup (and locks it with insertion).
        return drop_functions(source, r'(?m)^NiExtraData\* NiAVObject::GetExtraData\([^\n]+\)\s*\{')

    if path == 'src/gamebryo2.2/corelibs/nimain/nitexture.cpp':
        return drop_functions(source, r'(?m)^void NiObjectNET::DeleteExtraData\([^\n]+\)\s*\{')

    if path == 'src/gamebryo2.2/corelibs/nimain/niswitchnode.cpp':
        return drop_functions(source, r'(?m)^bool __thiscall NiObjectNET::RemoveExtraDataAt\([^\n]+\)\s*\{')

    if path == MENU + 'menu.cpp':
        # A real interned fixed string, allocated by the existing SDM routine.
        return source.replace('extern NiFixedString* DAT_011f34cc;', 'NiFixedString* DAT_011f34cc = nullptr;')

    if path == 'src/staging/blk_00a00000_od_ob1_variant.cpp':
        return source.replace('    delete DAT_011f34cc;', '''    delete DAT_011f34cc;
    DAT_011f34cc = nullptr;''')

    if path == MENU + 'tile.cpp':
        source = port_tile_storage(source)
        source = replace_region(source, 'extern int DAT_011f3330;', 'struct FUN_00a074d0_shell', '')
        # This is the compiler-generated deleting destructor of Tile::Extra.
        # Native new/delete already use the target size and own that entry.
        source = replace_region(source, 'struct FUN_00a0c090_Class {', 'struct FUN_00a0d260_Class {', '')
        source = source.replace('    DAT_00fdf05c(&DAT_011f3330);', '    AutoTileLock_AutoTileLock();')
        source = source.replace('    DAT_00fdf100(&DAT_011f3330);', '    _FUN_00a04500();')
        source = source.replace('namespace fnv_00a04500 { void __cdecl Object___imp__LeaveCriticalSection_Thunk(); }', '')
        source = source.replace('fnv_00a04500::Object___imp__LeaveCriticalSection_Thunk()', '_FUN_00a04500()')
        return LOOKUP_HEADER + port_tile_lock(source)

    if path in (MENU + 'tile_ob1_variant.cpp', MENU + 'tile_ob1_variant_helpers_variant.cpp'):
        # These /Ob1 units describe the same retail function and payload.
        # Remove both private reconstructions once Tile owns the definition.
        source = replace_region(source, 'namespace tileext {',
                                'extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile* lpAddend);', '')
        helper = path.endswith('_helpers_variant.cpp')
        source = replace_region(source, 'int __cdecl Tile_GetTileFromNode(void*);',
                                'extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);'
                                if helper else 'extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);', '')
        source = replace_region(source, 'class FUN_00a7b2e0\n',
                                '// Scalar deleting destructor of a Tile subclass:' if helper else 'namespace fnv_00aaa7d0 {', '')
        # Both matcher recipes synthesize a factory to force emission of
        # 0x00a0bbf0. The native factory already constructs a real TileText.
        source = replace_region(source, '// Scalar deleting destructor of a Tile subclass:',
                                'void __cdecl _NiFree_00aa10f0(void* p);' if helper else '// @fnv 0x00a0c0c0', '')
        source = replace_region(source, 'class FUN_009ff340;',
                                'void Interface_TileIsBeingDeleted(FUN_009ff340*);' if helper else 'namespace fnv_00a00a30 {', '')
        source = source.replace('void Interface_TileIsBeingDeleted(FUN_009ff340*);', '')
        if not helper:
            source = port_tile_queues(source)
            source = drop_functions(source, r'(?m)^__forceinline TileText::TileText\(Tile3D\* parent\)\s*\{')
            source = drop_functions(source, r'(?m)^void FUN_00a087d0_shell::Tile_SetParent\([^\n]*\)\s*\{')
            source = replace_region(source, 'struct TileNode;\nstruct TileObject {', '// @fnv 0x00a01a70', '')
            source = replace_region(source, 'class MenuLockA01 {', 'namespace fnv_00a01e20 {', '')
            # These address-matched callers are temporary class views of Tile.
            # Call the actual method rather than redeclaring an unresolved one.
            source = source.replace('    void Tile_SeverExtraData();\n', '')
            source = source.replace('    Tile_SeverExtraData();',
                                    '    reinterpret_cast<Tile*>(this)->SeverExtraData();')
        # Some recipes declared the same leave thunk inside a namespace or
        # with C linkage. Use the same real lock and function everywhere here.
        source = re.sub(r'(?m)^(?:extern "C" )?void (?:__cdecl )?Object___imp__LeaveCriticalSection_Thunk\(\);[^\n]*\n', '', source)
        source = re.sub(r'(?:\b\w+::|(?<!\w)::)?\bObject___imp__LeaveCriticalSection_Thunk\(', '::_FUN_00a04500(', source)
        # Qualify calls to the one lock even inside isolated recipe namespaces.
        source = re.sub(r'(?m)^void (?:__cdecl )?AutoTileLock_AutoTileLock\(\);[^\n]*\n', '', source)
        return LOOKUP_HEADER + port_tile_lock(source)

    if path == MENU + 'tilerect_ob1_variant.cpp':
        source = replace_region(source, 'extern const char DAT_010954cc[];', 'NiNode* Interface_GetInterfaceRoot();', '')
        return LOOKUP_HEADER + source.replace('spModel->AddExtraData(new Tile::Extra(this, spModel));',
                                              'AttachTileExtra(this, spModel.m_pObject);')

    if path == MENU + 'tileimage.cpp':
        source = replace_region(source, 'extern char DAT_010954cc[];', 'extern void* __cdecl FUN_00a5b690(const char*);', '')
        return LOOKUP_HEADER + source.replace('spModel->SetExtraDataName(new FUN_00a1f610(this, (NiNode*)spModel));',
                                              'AttachTileExtra(this, spModel.m_pObject);')

    if path == MENU + 'tile3d.cpp':
        source = source.replace('return (*(const unsigned int*)((const char*)this + 0x30) & mask) != 0;',
                                'return (uiFlags & mask) != 0;')
        source = source.replace('        Tile_Release(this);', '        Release();')
        source = replace_region(source, 'struct Tile__Extra : NiExtraData\n', 'NiNode* __fastcall GetTileNiNode', '')
        return LOOKUP_HEADER + source.replace('node->AddExtraData(new Tile__Extra(reinterpret_cast<Tile*>(this), node));',
                                              'AttachTileExtra(reinterpret_cast<Tile*>(this), node.m_pObject);')

    if path == MENU + 'tiletext.cpp':
        source = replace_region(source, 'struct TileExtra\n{', 'TextNode* __cdecl Interface_GetInterfaceRoot();', '')
        return LOOKUP_HEADER + source.replace(
            'reinterpret_cast<NodePtr&>(spModel)->SetExtraDataName(new TileExtra((Tile*)this, reinterpret_cast<NodePtr&>(spModel)));',
            'AttachTileExtra(this, spModel.m_pObject);')

    if path == INTERFACE:
        source = replace_region(source, '    if (apTile && !g_011d8b44.', '\n}', '    FnvTile::QueueModel(apTile);')
        source = replace_region(source, 'void S3de0::InterfaceManager_RemoveTileFromUpdateList(', '\n}',
                                '''void InterfaceManager::RemoveTileFromUpdateList(Tile* tile)
{
    FnvTile::RemoveModel(tile);''')
        source = re.sub(r'if \(!\(\(ArrHelper\*\)&g_011d8b44\)->[^\n]+', 'if (FnvTile::ModelCount())', source)
        source = source.replace('((TileModelsUpdateDetail::UpdateList*)&g_011d8b44)->FUN_0044ddc0()', 'FnvTile::ModelCount()')
        source = source.replace('*((TileModelsUpdateDetail::UpdateList*)&g_011d8b44)->FUN_00877a30(iTileIndex)',
                                'FnvTile::ModelAt(iTileIndex)')
        source = source.replace('((TileModelsUpdateDetail::UpdateList*)&g_011d8b44)->FUN_008454f0(true)',
                                'FnvTile::ClearModels()')
        source = source.replace('DAT_011f3324.FUN_004ed900();', 'FnvTile::ClearHibernating();')
        source = source.replace('ptile->GetModel_0056c7f0()', 'ptile->spModel.m_pObject')
        source = source.replace('Tile* __cdecl Tile_GetTileFromNode(void*);\n', '')
        source = source.replace('Tile* Tile_GetTileFromNode(class PickObject* apNode);\n', '')
        source = re.sub(r'\bTile_GetTileFromNode\((pNode|pkObject)\)',
                        r'Tile::GetTileFromNode(reinterpret_cast<NiAVObject*>(\1))', source)
        return LOOKUP_HEADER + source.replace('extern int DAT_011f3330;\n', '').replace(
            'int* Tile_GetTileUpdateAllCriticalSectionLock()\n{\n    return &DAT_011f3330;',
            '_RTL_CRITICAL_SECTION* Tile_GetTileUpdateAllCriticalSectionLock()\n{\n    return GetTileUpdateLock();')

    return source


def port_tile_lock(source):
    source = re.sub(r'(?m)^extern (?:int|char) DAT_011f3330;\n', '', source)
    return source.replace('&DAT_011f3330', 'GetTileUpdateLock()')
