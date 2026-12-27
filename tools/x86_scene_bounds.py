"""Win32 overlays for verified scene-bound reads. Keep VC9 recipes intact."""

CORE = 'src/gamebryo2.2/corelibs/'
STAGE = 'src/staging/'

# Each replacement is limited to the unit and the expected number of uses.
# Do not apply an address-wide alias: some clients take a pointer, others
# read only a center component, and the saved renderer records are values.
EDITS = {
    'src/bsshader/bsfadenodeculler.cpp': (
        # 00BC2B58: the target is a partial AVObject view. The plane loop
        # borrows its sphere on every iteration; no ownership transfer.
        ('struct SpawnedBound\n{\n    float m_fVectorY;\n    float m_fVectorZ;\n'
         '    float m_fScalarPart;\n    float m_fBoundRadius;\n};\n\n', ''),
        ('    int unk20;\n    int unk24;\n    int unk28;\n    int unk2C;',
         '    NiBound* worldBound;\n    int unk24;\n    int unk28;\n    int unk2C;'),
        ('    SpawnedBound* GetBoundingVolume();\n};',
         '};\nstatic_assert(offsetof(SpawnedObject, worldBound) == 0x20);\n'
         'static_assert(offsetof(SpawnedObject, m_uiObjectFlags) == 0x30);'),
        ('SpawnedBound* pBound = pTarget->GetBoundingVolume();',
         'const auto* pBound = FnvScene::BoundOrDefault(pTarget->worldBound);'),
        ('pBound->m_fVectorY', 'pBound->m_kCenter.x'),
        ('pBound->m_fVectorZ', 'pBound->m_kCenter.y'),
        ('pBound->m_fScalarPart', 'pBound->m_kCenter.z'),
        ('pBound->m_fBoundRadius', 'pBound->m_fRadius'),
    ),
    'src/fallout/ai/combat/combatthreatmap.cpp': (  # 0043D450
        ('struct NiBound;\nextern NiBound DAT_011f4288;', ''),
        ('struct FUN_0043d450_Owner\n{',
         'struct FUN_0043d450_Owner\n{\n    unsigned char prefix[0x20];\n    NiBound* worldBound;'),
        ('((NiBound**)this)[8] ? ((NiBound**)this)[8] : &DAT_011f4288',
         'FnvScene::BoundOrDefault(worldBound)'),
    ),
    'src/fallout_shared/globalfunc_o2_variant.cpp': (  # 00BA61A5: slot +78, after transform
        ('extern int DAT_011f4288;', ''),
    ),
    CORE + 'nicollision/nicollisiontraversals.cpp': (  # 00E9C332
        ('extern Bound DAT_011f4288;', ''),
        ('    Bound* bound;', '    NiBound* bound;'),
        ('Bound sphere = pkTBG->bound ? *pkTBG->bound : DAT_011f4288;',
         'const NiBound& sphere = *FnvScene::BoundOrDefault(pkTBG->bound);'),
        ('*reinterpret_cast<const NiPoint3*>(&sphere.x)', 'sphere.m_kCenter'),
    ),
    CORE + 'nimain/niscreenloddata.cpp': (  # 00A95FE9
        ('extern int DAT_011f4288;', ''),
        ('b = (NiBound*)&DAT_011f4288;', 'b = &::DAT_011f4288;'),
    ),
    CORE + 'nimain/nialphaaccumulator.cpp': (  # 00A9B66F, 67B, 6DF
        ('extern S00a9b570_Bound DAT_011f4288;', ''),
        ('const S00a9b570_Bound& GetBoundingVolume()', 'S00a9b570_Bound GetBoundingVolume()'),
        ('return p ? *p : DAT_011f4288;',
         'S00a9b570_Bound value;\n        FnvScene::CopySceneBound(value, p);\n        return value;'),
    ),
    CORE + 'niparticle/nimeshparticlesystem.cpp': (  # 00C21C79
        ('extern FUN_00c21c60_src DAT_011f4288;', ''),
        ('FUN_00c21c60_src* pSource = y->m_kWorldBound != 0 ? reinterpret_cast<FUN_00c21c60_src*>(y->m_kWorldBound) : &DAT_011f4288;',
         'FUN_00c21c60_src value;\n    FnvScene::CopySceneBound(value, y->m_kWorldBound);\n'
         '    const auto* pSource = &value;'),
    ),
    CORE + 'niconsolerenderer/niconsolerenderer.cpp': (
        ('extern char DAT_011f4288[16];', ''),
        ('extern NiBound DAT_011f4288;', ''),
        ('extern const LineColorA g_kLineDefaultColor_e70be0;', ''),
        # 00E71220/2EB/347 forward the address through virtual calls.
        ('(void*)DAT_011f4288', '&::DAT_011f4288', 3),
        ('unsigned int* src = (p20 != 0) ? p20 : (unsigned int*)DAT_011f4288;\n'
         '            FUN_00e744b0_Blk16 A;\n'
         '            A.d[0] = src[0]; A.d[1] = src[1]; A.d[2] = src[2]; A.d[3] = src[3];',
         'FUN_00e744b0_Blk16 A;\n            FnvScene::CopySceneBound(A, p20);'),
        ('if (!colorPtr) colorPtr = (StripColor*)DAT_011f4288;\n    StripColor savedColor = *colorPtr;',
         'StripColor savedColor;\n    FnvScene::CopySceneBound(savedColor, colorPtr);'),
        ('if (!pkColor)\n        pkColor = &g_kLineDefaultColor_e70be0;\n    LineColorA kColor = *pkColor;',
         'LineColorA kColor;\n    FnvScene::CopySceneBound(kColor, pkColor);'),
        ('if (!passes) passes = (Material*)DAT_011f4288;\n    Material p28 = *passes;',
         'Material p28;\n    FnvScene::CopySceneBound(p28, passes);'),
    ),
    STAGE + 'blk_00b60000_o2.cpp': (
        ('extern RSCmdOwnerParam DAT_011f4288;', ''),
        # 00B641EA reads only Z; the local receiver has no radius field.
        ('RSCmdOwnerParam* pParam = pOwner->m_pParam ? pOwner->m_pParam : &DAT_011f4288;',
         'const float z = pOwner->m_pParam ? pOwner->m_pParam->m_fValue : DAT_011f4288.m_kCenter.z;'),
        ('if (pParam->m_fValue < pSettings->m_iLodLevel)', 'if (z < pSettings->m_iLodLevel)'),
        ('ShaderVector* position = source;\n            if (position == 0)\n'
         '                position = reinterpret_cast<ShaderVector*>(&DAT_011f4288);',
         'ShaderVector origin;\n            if (!source) {\n'
         '                const auto& c = DAT_011f4288.m_kCenter;\n'
         '                origin = {c.x, c.y, c.z};\n            }\n'
         '            ShaderVector* position = source ? source : &origin;'),
    ),
    STAGE + 'blk_00bc0000_o2.cpp': (
        ('extern Bound DAT_011f4288;', ''),
        ('extern const S3e40_Xform DAT_011f4288;', ''),
        ('Bound* bound', 'NiBound* bound', 3),
        ('if (!wp)\n                    wp = &DAT_011f4288;\n                SharedWork world(*wp);',
         'S3e40_Xform value;\n                FnvScene::CopySceneBound(value, wp);\n'
         '                SharedWork world(value);'),
    ),
    STAGE + 'blk_00c00000_o2.cpp': (
        ('extern char DAT_011f4288;', ''),
        ('const char* m_20;', 'NiBound* m_20;'),
        ('void* a7, const char* a8, int a9,', 'void* a7, const NiBound* a8, int a9,'),
        ('const char* name = x->m_20 != 0 ? x->m_20 : reinterpret_cast<const char*>(&DAT_011f4288);',
         'const NiBound* worldBound = FnvScene::BoundOrDefault(x->m_20);'),
        ('pos, name, 0, 1);', 'pos, worldBound, 0, 1);', 2),
        ('P440Position bound = geometry->position ? *geometry->position : *(P440Position*)&DAT_011f4288;',
         'P440Position bound;\n        FnvScene::CopySceneBound(bound, geometry->position);', 2),
    ),
    STAGE + 'blk_00c40000_od_ob1_variant.cpp': (  # 00C49206
        ('extern TreeVector DAT_011f4288;', ''),
        ('const TreeVector& GetAudioPosition() const', 'TreeVector GetSceneBound() const'),
        ('return m_pkVector ? *m_pkVector : DAT_011f4288;',
         'TreeVector result;\n        FnvScene::CopySceneBound(result, m_pkVector);\n        return result;'),
        ('apObject->GetAudioPosition()', 'apObject->GetSceneBound()'),
    ),
    STAGE + 'blk_00c60000_o2.cpp': (  # 00C6D6B0
        ('extern BC6D6B0Bound g_kC6D6B0DefaultBound;', ''),
        ('const BC6D6B0Bound* pkBound = pkObject->m_pkWorldBound ? pkObject->m_pkWorldBound : &g_kC6D6B0DefaultBound;',
         'BC6D6B0Bound value;\n    FnvScene::CopySceneBound(value, pkObject->m_pkWorldBound);\n'
         '    const auto* pkBound = &value;'),
    ),
    STAGE + 'blk_00c60000_od_o2_nood_variant.cpp': (
        ('extern Bound DAT_011f4288;', ''),
        ('    Bound* bound;\n    Bound* GetBound() const', '    NiBound* bound;\n    NiBound* GetBound() const'),
        ('Bound* local = fallbackNode->GetBound();', 'NiBound* local = fallbackNode->GetBound();'),
        ('local->radius;', 'local->m_fRadius;', 2),
        ('Bound* local = auxNode->bound;\n            Bound existing = local ? *local : DAT_011f4288;\n'
         '            auxRadius = existing.radius;', 'auxRadius = FnvScene::BoundOrDefault(auxNode->bound)->m_fRadius;'),
    ),
    STAGE + 'blk_00ca0000_o2_rtm_variant.cpp': (
        ('extern BoundView_00cbe8d0 DAT_011f4288;', ''),
        ('BoundView_00cbe8d0* __restrict source = pkItem->m_pkBound ? pkItem->m_pkBound : &DAT_011f4288;\n'
         '        BoundView_00cbe8d0 kBound = *source;',
         'BoundView_00cbe8d0 kBound;\n        FnvScene::CopySceneBound(kBound, pkItem->m_pkBound);'),
    ),
    STAGE + 'blk_00ea0000_o2.cpp': (
        ('extern SphereBound DAT_011f4288;', ''),
        ('SphereBound bound = object->bound ? *object->bound : DAT_011f4288;',
         'SphereBound bound;\n    FnvScene::CopySceneBound(bound, object->bound);'),
    ),
}


# Direct nonvirtual uses of 0043D450 on scene nodes described by local
# matching views. Keep each original receiver expression and multiplicity.
FALLOUT = 'src/fallout/'
MENUS = FALLOUT + 'interface/menus/'
READS = {
    FALLOUT + 'ai/combat/explosion_o2_variant_od_oy_noo2_variant.cpp': (
        ('body->NiAVObject_GetWorldBound()', 'body', 7),  # 009B1810, center then six radii
    ),
    FALLOUT + 'interface/forenderedmenuracesex.cpp': (
        ('qdqWL->NiAVObject_GetWorldBound()', 'qdqWL', 1),
    ),
    FALLOUT + 'interface/forenderedterminal.cpp': (
        ('rootP->GetBound()', 'rootP', 1),
    ),
    MENUS + 'lovetestermenu.cpp': (
        ('DAT_011da2c8->front->NiAVObject_GetWorldBound()', 'DAT_011da2c8->front', 1),
    ),
    MENUS + 'roulettemenu.cpp': (
        ('(*(SceneHolder*)&g_011da8a0).Modelloader_GetReferencedThis()->NiAVObject_GetWorldBound()',
         '(*(SceneHolder*)&g_011da8a0).Modelloader_GetReferencedThis()', 1),
        ('((AVCalls*)local3)->NiAVObject_GetWorldBound()', 'local3', 1),
    ),
    MENUS + 'slotmachinemenu.cpp': (
        ('((GObjW7*)(void*)&g_011da9fc)->Modelloader_GetReferencedThis()->NiAVObject_GetWorldBound()',
         '((GObjW7*)(void*)&g_011da9fc)->Modelloader_GetReferencedThis()', 1),
    ),
    MENUS + 'vatsmenu.cpp': (
        ('rayTarget->V1d0()->NiAVObject_GetWorldBound()', 'rayTarget->V1d0()', 1),
        ('rayTarget2->V1d0()->NiAVObject_GetWorldBound()', 'rayTarget2->V1d0()', 1),
    ),
    'src/fallout_shared/tesscriptfunctions.cpp': (
        ('pRef->Get3D()->NiAVObject_GetWorldBound()', 'pRef->Get3D()', 1),
    ),
    'src/fallout_shared/tesobjectcell.cpp': (
        ('((FUN_0043d450_Owner*)apRef3D)->NiAVObject_GetWorldBound()', 'apRef3D', 3),
        ('original9->NiAVObject_GetWorldBound()', 'original9', 1),
        ('Get3D_00545cb0()->NiAVObject_GetWorldBound()', 'Get3D_00545cb0()', 1),
    ),
}

EDITS.update({
    MENUS + 'lockpickmenu.cpp': (
        ('((TimeObj*)((NiNode*)((Glob*)&DAT_011da24c)->Modelloader_GetReferencedThis())->NiAVObject_GetWorldBound())->FUN_0084d030()',
         '((NiNode*)((Glob*)&DAT_011da24c)->Modelloader_GetReferencedThis())->NiAVObject_GetWorldBound()->GetRadius()'),
    ),
    MENUS + 'caravanmenu.cpp': (
        ('((SceneNode*)sceneRoot)->GetBound().Radius()', 'FnvScene::WorldBound(sceneRoot)->GetRadius()'),
        ('MatchVector placement = selected->NiAVObject_GetWorldBound();',
         'const auto placement = FnvScene::WorldBound(selected)->m_kCenter;', 2),
        ('DAT_011d91e4.Modelloader_GetReferencedThis()->NiAVObject_GetWorldBound().FUN_0084d030()',
         'FnvScene::WorldBound(DAT_011d91e4.Modelloader_GetReferencedThis())->GetRadius()'),
        ('pos3 = *card4->NiAVObject_GetWorldBound()->Center();',
         'const auto& center = FnvScene::WorldBound(card4)->m_kCenter;\n'
         '            pos3.x = center.x; pos3.y = center.y; pos3.z = center.z;', 2),
    ),
    FALLOUT + 'misc/main.cpp': (
        ('actor->Get3D()->NiAVObject_GetWorldBound()->FUN_0084d030()',
         'FnvScene::WorldBound(actor->Get3D())->GetRadius()'),
        ('ShadowBound bounds = *shadow4->ShadowSceneLight_GetShadowScene()->NiAVObject_GetWorldBound();',
         'ShadowBound bounds;\n                            FnvScene::CopySceneBound(bounds, '
         'FnvScene::WorldBound(shadow4->ShadowSceneLight_GetShadowScene()));'),
    ),
    'src/fallout_shared/modelloader.cpp': (
        ('node2->NiAVObject_GetWorldBound().FUN_0084d030()', 'FnvScene::WorldBound(node2)->GetRadius()'),
    ),
    FALLOUT + 'misc/taskqueueinterface.cpp': (
        ('return Head()->Tail();', 'return reinterpret_cast<::NiAVObject*>(this)->GetWorldBoundRadius();'),
    ),
    FALLOUT + 'ai/actor.cpp': (
        ('Get3D()->NiAVObject_GetWorldBoundRadius()', 'reinterpret_cast<::NiAVObject*>(Get3D())->GetWorldBoundRadius()'),
        ('SelBound sphere = actor->GetSceneNode()->NiAVObject_GetWorldBound();',
         'SelBound sphere;\n                FnvScene::CopySceneBound(sphere, FnvScene::WorldBound(actor->GetSceneNode()));'),
        ('BoundView bound = node->NiAVObject_GetWorldBound();', 'auto bound = FnvScene::Snapshot(node);'),
        ('bound.FUN_006815c0()).FUN_00457990() - bound.FUN_0084d030() * 1.25',
         'bound.center).FUN_00457990() - bound.radius * 1.25'),
        ('::Bound boundary = GetNode()->Call_0043d450();', 'auto boundary = FnvScene::Snapshot(GetNode());'),
        ('reinterpret_cast< ::NiPoint3&>(boundary.FUN_006815c0())', 'boundary.center'),
        ('LimbForceBound kTmpBound = *((LimbForceBoundView*)pRoot)->NiAVObject_GetWorldBound();',
         'auto kTmpBound = FnvScene::Snapshot(pRoot);'),
        ('*kTmpBound.FUN_006815c0()', 'kTmpBound.center'),
    ),
    FALLOUT + 'ai/actor_o2_variant_od_oy_noo2_variant.cpp': (
        ('namespace fnv_008bdbd0 {\nstruct xP3\n{\n    xP3();',
         'namespace fnv_008bdbd0 {\nstruct xP3\n{\n    xP3();\n'
         '    explicit xP3(const ::NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}'),
        ('xP3 TPOS = *apTarget->FUN_1d0()->NiAVObject_GetWorldBound()->FUN_006815c0();',
         'xP3 TPOS(FnvScene::WorldCenter(apTarget->FUN_1d0()));'),
    ),
    FALLOUT + 'ai/playercharacter.cpp': (
        ('positionScope4 = nodeScope3->NiAVObject_GetWorldBound()->FUN_006815c0();',
         'FnvScene::CopyCenter(positionScope4, FnvScene::WorldCenter(nodeScope3));'),
        ('X->NiAVObject_GetWorldBound()->FUN_006815c0()', 'static_cast<void*>(FnvScene::WorldBound(X)->FUN_006815c0())'),
        ('PlayerCharacter_GetAutoAimActor()->GetRoot()->NiAVObject_GetWorldBound()->FUN_006815c0()',
         'FnvScene::WorldCenter(PlayerCharacter_GetAutoAimActor()->GetRoot())', 2),
        ('PlayerCharacter_Get3D_00950bb0(false)->NiAVObject_GetWorldBound()->FUN_006815c0()',
         'FnvScene::WorldCenter(PlayerCharacter_Get3D_00950bb0(false))', 2),
        ('target4->NiAVObject_GetWorldBound()->FUN_0084d030()', 'FnvScene::WorldBound(target4)->GetRadius()', 2),
        ('target4->NiAVObject_GetWorldBound()->FUN_006815c0()', 'FnvScene::WorldCenter(target4)'),
        ('xBound boundHead;', 'FnvScene::BoundSnapshot<NiPoint3> boundHead;'),
        ('boundHead = qQMZREG->GetBoundingVolume();', 'boundHead = FnvScene::Snapshot(qQMZREG);'),
        ('boundHead.SetGridPosition(qxWmVch->GetWorldTranslate());',
         'FnvScene::CopyCenter(boundHead.center, qxWmVch->GetWorldTranslate());'),
        ('boundHead.SetRadius(32.0f);', 'boundHead.radius = 32.0f;'),
        ('qpqRa = boundHead.GetNavMeshData();', 'FnvScene::CopyCenter(qpqRa, boundHead.center);'),
        ('boundHead.GetRadius()', 'boundHead.radius'),
    ),
    'src/fallout_shared/bgsdecalmanager.cpp': (
        ('DecalBound kBound = *arDecalData->pTarget->NiAVObject_GetWorldBound();',
         'auto kBound = FnvScene::Snapshot<DecalPoint>(arDecalData->pTarget);'),
        ('DecalBound kHolderBoundCur = *arDecalData->pHolder->Get3D()->NiAVObject_GetWorldBound();',
         'auto kHolderBoundCur = FnvScene::Snapshot<DecalPoint>(arDecalData->pHolder->Get3D());'),
        ('kBound.FUN_006815c0()->SubtractIntoVector(kEyeOut)', 'kBound.center.SubtractIntoVector(kEyeOut)'),
        ('kHolderBoundCur.FUN_006815c0()->SubtractIntoVector(kViewerNew)', 'kHolderBoundCur.center.SubtractIntoVector(kViewerNew)'),
        ('kBound.FUN_0084d030()', 'kBound.radius'),
        ('kHolderBoundCur.FUN_0084d030()', 'kHolderBoundCur.radius'),
    ),
    STAGE + 'blk_00920000_od.cpp': (
        ('refB->vf1d0()->NiAVObject_GetWorldBoundRadius()', 'reinterpret_cast<::NiAVObject*>(refB->vf1d0())->GetWorldBoundRadius()'),
    ),
})

for unit, reads in READS.items():
    EDITS[unit] = tuple((before, f'FnvScene::WorldBound({receiver})', count)
                        for before, receiver, count in reads)

SHARED = 'src/fallout_shared/'
EDITS[SHARED + 'tesobjectcell.cpp'] += (
    ('ref = pos->vfn_1d0()->NiAVObject_GetWorldBound()->FUN_006815c0();',
     'FnvScene::CopyCenter(ref, FnvScene::WorldCenter(pos->vfn_1d0()));'),
)
EDITS.update({
    FALLOUT + 'ai/playercharacter_o2_variant_od_oy_noo2_variant.cpp': (
        # 009608DC follows the 1D0 virtual call; this Get3D is 0043D450.
        ('NiPoint3 tgt = *(*reinterpret_cast<VObj**>(reinterpret_cast<char*>(this) + 0x638))->vGet1D0()->Get3D()->GetPos();',
         'NiPoint3 tgt = FnvScene::WorldCenter((*reinterpret_cast<VObj**>(reinterpret_cast<char*>(this) + 0x638))->vGet1D0());'),
    ),
    FALLOUT + 'magic/magicmodelhiteffect.cpp': (
        ('vecPosition = node->NiAVObject_GetWorldBound()->FUN_006815c0();',
         'FnvScene::CopyCenter(vecPosition, FnvScene::WorldCenter(node));'),
    ),
    SHARED + 'tesconditionfunctions.cpp': (
        ('kPos = p3D->NiAVObject_GetWorldBound()->FUN_006815c0();',
         'FnvScene::CopyCenter(kPos, FnvScene::WorldCenter(p3D));'),
    ),
    SHARED + 'tesobjectrefr.cpp': (
        ('*scene.Modelloader_GetReferencedThis()->NiAVObject_GetWorldBound()->FUN_006815c0()',
         'FnvScene::WorldCenter(scene.Modelloader_GetReferencedThis())'),
        ('Plane577 bound = node->NiAVObject_GetWorldBound();', 'auto bound = FnvScene::Snapshot(node);'),
        ('bound.FUN_006815c0()', 'bound.center', 3),
        ('bound.FUN_0084d030()', 'bound.radius', 2),
        ('i = ba->bound().point();', 'FnvScene::CopyCenter(i, FnvScene::WorldCenter(ba));'),
    ),
    SHARED + 'testerrainlodmanager.cpp': (
        ('unsigned int kBounds[sizeof(NiBound) / sizeof(unsigned int)];\n'
         '            memcpy(kBounds, &pCell->NiAVObject_GetWorldBound(), sizeof(NiBound));',
         'auto kBounds = FnvScene::Snapshot(pCell);'),
        ('*reinterpret_cast<NiBound*>(kBounds)->FUN_006815c0()', 'kBounds.center'),
        ('reinterpret_cast<const NiBound*>(kBounds)->FUN_0084d030()', 'kBounds.radius'),
    ),
    STAGE + 'blk_00460000_od.cpp': (
        ('    DPoint();', '    DPoint();\n    explicit DPoint(const ::NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}'),
        ('DBound newTransform;\n                newTransform = ((DNode*)root)->Bound();',
         'auto newTransform = FnvScene::Snapshot((DNode*)root);'),
        ('newTransform.Radius()', 'newTransform.radius'),
        ('newTransform.Center()', 'DPoint(newTransform.center)'),
    ),
    STAGE + 'blk_00880000_od.cpp': (
        ('Bound bound = node2->NiAVObject_GetWorldBound();', 'auto bound = FnvScene::Snapshot(node2);'),
        ('bound.FUN_0084d030()', 'bound.radius'),
        ('bound.FUN_006815c0()', 'bound.center'),
    ),
    STAGE + 'blk_00940000_od.cpp': (
        ('Node97* a;', 'NiBound* a;'),
        ('a = b->NiAVObject_GetWorldBound();', 'a = FnvScene::WorldBound(b);'),
        ('a->FUN_006815c0()', 'static_cast<void*>(&a->m_kCenter)'),
        ('a->FUN_0084d030()', 'a->GetRadius()'),
    ),
})


def port_scene_bounds(source, path):
    if path not in EDITS:
        return source
    if path == MENUS + 'lovetestermenu.cpp':
        # 00796324 / 0079633C call the game's 00406D30 wrapper, not
        # the private CRT declaration that clashes with <string.h>.
        source = source.replace('int __cdecl strcpy_s(char* aDst, size_t aSize, const char* aSrc);', '')
        if source.count('strcpy_s(plat, 5, str_0101fd') != 2:
            raise ValueError('Unexpected Love Tester platform text calls')
        source = ('namespace FnvStartup { void CopyStringToBuffer(char*, unsigned int, const char*); }\n' +
                  source.replace('strcpy_s(plat, 5, str_0101fd', '::FnvStartup::CopyStringToBuffer(plat, 5, str_0101fd'))
    if path == CORE + 'niconsolerenderer/niconsolerenderer.cpp':
        start = source.rindex('#ifdef __clang__', 0, source.index('extern "C++" char DAT_011f4288[16];'))
        end = source.index('#endif', start)
        assert source[start:end].count('DAT_011f4288[16]') == 2
        source = source[:start] + source[end + len('#endif'):]
    for before, after, *expected in EDITS[path]:
        if source.count(before) != (expected[0] if expected else 1):
            raise ValueError(f'Unexpected scene bound call sites in {path}: {before}')
        source = source.replace(before, after)
    header = 'fnv_scene_bounds.h'
    if any(token in source for token in ('FnvScene::WorldBound(', 'FnvScene::Snapshot',
                                         'FnvScene::WorldCenter(', '->GetWorldBoundRadius()')):
        header = 'fnv_scene_bound_reads.h'
    if path == 'src/fallout_shared/tesobjectcell.cpp':
        # Let this unit configure inline NiPointer bodies before importing
        # NiAVObject transitively through the bound reader.
        marker = '#include "../../include/NiAVObject.h"'
        if source.count(marker) != 1 or '#define FNV64_NIPOINTER_INLINE_BODIES' not in source.partition(marker)[0]:
            raise ValueError('Unexpected cell smart-pointer include order')
        return source.replace(marker, marker + f'\n#include "{header}"', 1)
    return f'#include "{header}"\n' + source
