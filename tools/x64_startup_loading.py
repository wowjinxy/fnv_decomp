"""Use one queue, model loader and job hierarchy for both Windows targets."""

from x64_startup_objects import drop_functions
from x64_startup_tasks import replace_region


def port_loading(source, path):
    if path == 'include/IOManager.h':
        # No x86 byte padding or anonymous vtable slots in a native manager.
        source = replace_region(source, '    virtual void vfn_00();', '    unsigned QueuedCount();',
                                '''    IOManager();
    ~IOManager();
    IOManager(const IOManager&) = delete;
    IOManager& operator=(const IOManager&) = delete;
    bool AddTask(IOTask*);
    bool AddTask(QIOTask* task) { return AddTask(reinterpret_cast<IOTask*>(task)); }
    void Post(IOTask*);
    void Cancel(IOTask*, void* owner = nullptr);
    bool TryCancel(IOTask*);
    bool ProcessReady(IOTask*);
    void Pause();
    void AddClone(QueuedFile*, bool (*)(QueuedFile*));
    unsigned Outstanding();
    unsigned BackgroundCount();
#if defined(_M_IX86)
    bool DrainingPriority() const;
    void RequestWorkerExit();
#endif
    void ParallelFor(unsigned, void (*)(void*, unsigned), void*);
    void StartParallelWorker();
    void (*m_progressFn)(float) = nullptr;
''')
        return ('class IOTask;\nclass QueuedFile;\n' +
                source[:source.index('    char unk04[')] +
                'private:\n    struct State;\n    State* state;\n};\n')
    if path in ('include/BSTask.h', 'include/IOTask.h'):
        # The original base vtables point at _purecall for Run and Finish.
        return source.replace('virtual void Run();', 'virtual void Run() = 0;').replace(
            'virtual void Finish();', 'virtual void Finish() = 0;')
    if path == 'include/QueuedFile.h':
        return source.replace('    QueuedChildren* pChildren;', '    struct Children* pChildren;').replace(
            '    QueuedParents* pAdditionalParents;', '    struct Parents* pAdditionalParents;').replace(
            '    struct Children*', '    struct Children;\n    struct Parents;\n    Children*').replace(
            '    struct Parents*', '    Parents*')
    if path == 'include/QueuedFileEntry.h':
        return source.replace('\n};', '''
#if !defined(_M_IX86)
    BSFileEntry* ownedEntry;
    unsigned char archiveIndex;
#endif
};''')
    if path == 'include/QueuedKF.h':
        return source.replace('    void QueuedKF_Run();', '''    unsigned char GetFileIndex() override;
    KFModel* model;
    bool cached;
    void QueuedKF_Run();''')
    if path == 'include/QueuedReference.h':
        return source.replace('virtual void vfn_38();', 'virtual bool BackgroundClone();')
    if path == 'include/ExteriorCellLoaderTask.h':
        return source.replace('class ExteriorCellLoaderTask :', '''class ExteriorCellLoader;
class TESWorldSpace;
struct CellLoadData;
class ExteriorCellLoaderTask :''').replace('    void Finish_00527ce0();', '''    ExteriorCellLoaderTask(ExteriorCellLoader*, TESWorldSpace*, int x, int y);
    ExteriorCellLoader* loader;
    CellLoadData* data;''').replace('    virtual void GenerateKey();', '').replace(
            '    virtual void ChangePriority(IO_TASK_PRIORITY priority);', '')
    if path == 'include/TESQueuedCellManager.h':
        return source.replace('class TESObjectCELL;', '''class TESObjectCELL;
class TESWorldSpace;
class ExteriorCellLoaderTask;
namespace FnvStartup { class CellRequests; }''').replace(
            '    void ExteriorCellLoader_QueueCellLoad(TESObjectCELL*);', '''    ExteriorCellLoader();
    ~ExteriorCellLoader();
    ExteriorCellLoader(const ExteriorCellLoader&) = delete;
    ExteriorCellLoader& operator=(const ExteriorCellLoader&) = delete;
    void ExteriorCellLoader_QueueCellLoad(TESWorldSpace*, int, int);
    void RemoveCell(int, int, ExteriorCellLoaderTask*);
private:
    FnvStartup::CellRequests* requests;
public:''')
    if path == 'src/fallout_shared/teswater.cpp':
        for coords in ('iQueuedX, j + iCurrentQueuedY', 'j + iCurrentQueuedX, iY', 'iQueuedX, iY'):
            source = source.replace('ExteriorCellLoader_QueueCellLoad(FindCellByGridCoordinates(' + coords + '))',
                                    'ExteriorCellLoader_QueueCellLoad(pWorldSpace, ' + coords + ')')
        return source
    if path == 'src/bsmain/threadsafestructures.inl':
        # CellRequests replaces these two explicit specializations. Keep
        # the unrelated reference/physics queues in the same unit.
        return replace_region(source, 'template<>\n// @fnv 0x005289E0',
                              'template<>\n// @fnv 0x006C73B0')
    if path == 'src/staging/blk_00520000_od.cpp':
        # All these functions belong to the same coordinate -> task table.
        for start, end in (
                ('struct FUN_00527e30\n{', 'extern "C" int __cdecl sprintf_s('),
                ('// These task-manager signatures are not declared', 'void __cdecl Deallocate(void* p);'),
                ('struct FUN_00527c00 : public IOTask', 'struct FUN_00449f80_Class'),
                ('struct FUN_00527e30_Alloc', 'extern unsigned int _data_011c16bc;'),
                ('// @fnv 0x005285a0', 'class Sub24_b5481'),
                ('struct FUN_00528be0\n{', 'extern const char kThreadSafeStructuresSourceFile[];'),
                ('struct QueryState175\n{', 'struct FUN_00528bb0_class')):
            source = replace_region(source, start, end)
        return source

    if path == 'include/TESWorldSpace.h':
        return source.replace('    TESObjectCELL* GetCellAtGridPosition(int, int);',
                              '''    TESObjectCELL* GetCellAtGridPosition(int, int);
    TESObjectCELL* LoadExteriorCell(int, int);
    bool SeekToCellInWorld(TESFile*, int, int);
    bool FindLandDataInFile(int, int, TESFile**, unsigned*);''')
    if path == 'include/TESDataHandler.h':
        return source.replace('    class BadFormList :', '''    TESObjectCELL* CreateExteriorCell(const char*, int, int, TESWorldSpace*);
    void UnloadCell(TESObjectCELL*);
    class BadFormList :''')
    if path == 'src/fallout_shared/tesdatahandler.cpp':
        source = source.replace('TESDataHandlerUnitOperations::CreateExteriorCell(', 'TESDataHandler::CreateExteriorCell(')
        source = source.replace('void DeletionDataHandler::DeleteObject(DeletionObject* apCell)\n{',
                                '''void TESDataHandler::UnloadCell(TESObjectCELL* cell)
{
    auto* apCell = reinterpret_cast<DeletionObject*>(cell);''')
        start = source.index('TESObjectCELL* TESDataHandler::CreateExteriorCell(')
        end = source.index('    return pCell;', start)
        part = source[start:end].replace('((CellSetupHelper*)pCell)->SetupA(false);', 'pCell->TESObjectCELL_SetInterior(false);')
        part = part.replace('((CellSetupHelper*)pCell)->SetFlagsByte(cFlags);', 'pCell->cCellFlags = cFlags;')
        part = part.replace('((CellSetupHelper*)pCell)->CreateCellData();', 'pCell->CreateCellData();')
        part = part.replace('((CellSetupHelper*)pCell)->SetDataCoord(x, y);',
                            'pCell->exteriorData->x = x;\n    pCell->exteriorData->y = y;')
        part = part.replace('world->HasCell(pCell)', 'world->AddCell(pCell)')
        part = part.replace('((TESSaveLoadGameUnitOperations*)g_TESSaveLoadGame)->LookupCellID(((CellCoordHelper*)world)->GetCellKey(x, y))',
                            'g_TESSaveLoadGame ? g_TESSaveLoadGame->GetCreatedExteriorCellFormID(world->GetFormID(), x, y) : 0')
        source = source[:start] + part + source[end:]
        return replace_region(source, 'TESObjectCELL* TESDataHandler::GetCellAtGridPosition(', 'struct ExtraEditor', '''
TESObjectCELL* TESDataHandler::GetCellAtGridPosition(int x, int y, TESWorldSpace* world, bool create)
{
    if (!world)
    {
        auto* worlds = GetTESWorldSpaceList();
        world = worlds ? worlds->m_item : nullptr;
    }
    if (!world)
        return nullptr;
    if (x < -32768 || x > 32767 || y < -32768 || y > 32767)
    {
        Warning("Cell coordinates (%d, %d) outside [-32768, 32767].", x, y);
        return nullptr;
    }
    auto* cell = world->GetCellAtGridPosition(x, y);
    if (!cell && create && !bSaveLoad)
        cell = CreateExteriorCell(nullptr, x, y, world);
    return cell;
}

''')
    if path == 'src/fallout_shared/tesworldspace.cpp':
        source = replace_region(source, 'struct CellCoordinates\n{', '// The shared worldspace header does not declare')
        source = replace_region(source, 'struct CellOperations : CellRuntimeMethods', 'struct GlobalObject_006815c0')
        return source + '\n#include "fnv_native_tes_exterior.inl"\n'

    if path == 'src/fallout_shared/tes.cpp':
        return source.replace('switch (GetByteAtOffset38(pObj))', 'switch (pObj->cCellState)')
    if path == 'src/fallout_shared/exteriorcellloader.cpp':
        # Move the task bodies after the cell record definition. PC 0x527ce0
        # is the finish slot; 0x527d00 must run only as the postprocess slot.
        source = replace_region(source, '// @fnv 0x00527ce0', '// TES.h exposes', '''#include "TESDataHandler.h"
#include "TESQueuedCellManager.h"
#include "fnv_cell_requests.h"
#include "fnv_setting_globals.h"
#include <cstdio>
#include <memory>
#include <stdexcept>
struct IntPoint2D { int iX; int iY; };
extern TES* g_TES;
extern TESDataHandler* g_dataHandler;

''')
        # 0x00528820 is also used by distant object visibility.
        source = replace_region(source, 'struct FUN_005287e0_shell', 'struct FUN_00528820_shell')
        return source[:source.index('extern "C" void __cdecl _Deallocate(void*);')] + '#include "fnv_exterior_cell_tasks.inl"\n'
    if path == 'include/TESObjectLAND.h':
        return source.replace('class LandscapeColorData;', 'class NiPoint2;\nclass LandscapeColorData;').replace(
            '    TESObjectLAND();', '''    TESObjectLAND();
    bool LoadVertices(bool);
    void DrawLandBorder(bool);
    NiPoint2 GetMinMaxLandHeight();''')
    if path == 'src/fallout_shared/region system/tesregionobject.cpp':
        # 0x005471e0: the original shell reads two fixed x86 offsets.
        return source[:source.index('struct FUN_005471e0_shell')] + '''#include "TESWorldSpace.h"
#include "fnv_cell_water.h"

float TESObjectCELL::GetWaterHeight()
{
    const auto* world = GetParentWorldSpace();
    return FnvStartup::ExteriorWaterHeight(HasWater(), IsCellInterior(), GetStoredWaterHeight(),
                                         world ? &world->fDefaultWaterHeight : nullptr);
}
'''
    if path == 'src/fallout_shared/tesobjectcell.cpp':
        return source.replace('*afHeight = TESObjectCELL_GetWaterHeight(this);', '*afHeight = GetWaterHeight();')
    if path == 'src/staging/blk_00480000_od.cpp':
        source = replace_region(source, 'struct LandView', 'struct FUN_00c4cba0',
                                '#include "TESObjectCELL.h"\n#include "fnv_cell_water.h"\n')
        source = source.replace('BGSAutoWater_GeneratePolygons(CellView* apCell)',
                                'BGSAutoWater_GeneratePolygons(TESObjectCELL* apCell)')
        return replace_region(source, '        const int level3 = 0;', '        if (closed2)',
                              '''        NiPoint3 originX(FnvStartup::WaterOrigin(apCell->GetCellGridX()),
                         FnvStartup::WaterOrigin(apCell->GetCellGridY()), apCell->GetWaterHeight());
''')
    if path == 'src/fallout_shared/bgsautowater.cpp':
        source = replace_region(source, 'struct Pt\n{', '// Adapted from earlier contributor',
                                '''// 0x0049ef60, shared by the three mesh-edge tests.
unsigned GetCellCornerFlags(TESObjectCELL* cell, MeshPoint point)
{
    return FnvStartup::WaterEdgeMask(cell->GetCellGridX(), cell->GetCellGridY(), point.x, point.y);
}

''')
        source = source.replace('extern int __cdecl GetCellCornerFlags(', 'extern unsigned __cdecl GetCellCornerFlags(')
        source = replace_region(source, 'struct BufObj', 'struct Mgr\n{', '#include "TESWaterForm.h"\n')
        source = source.replace('BGSAutoWater_GeneratePlaceableWater(ParamObj* apCell)',
                                'BGSAutoWater_GeneratePlaceableWater(TESObjectCELL* apCell)')
        source = source.replace('reinterpret_cast<ParamObj*>(apCell)', 'apCell')
        source = source.replace('apCell->Actor_GetRadiationLevel()', 'apCell->GetAssociatedWaterForm()')
        source = replace_region(source, 'apCell->FUN_00548230(', 'p84->FUN_00484490();',
                                'apCell->AddReference(reinterpret_cast<TESObjectREFR*>(p84), false);\n                                                ')
        source = replace_region(source, '                (*reinterpret_cast<NiPoint3*>(&origin.position)).Set(',
                                '                origin.hasWaterForm = false;',
                                '''                (*reinterpret_cast<NiPoint3*>(&origin.position)).Set(
                    FnvStartup::WaterOrigin(apCell->GetCellGridX()),
                    FnvStartup::WaterOrigin(apCell->GetCellGridY()), apCell->GetWaterHeight());
''')
        # 0x0054ddd0 and 0x00586300 use the containing world and its flags.
        source = replace_region(source, 'struct MeshMode', 'extern FUN_0049f1c0* DAT_011c57ac;',
                                '#include "TESWorldSpace.h"\n#include "TESObjectLAND.h"\n#include "fnv_cell_water.h"\n')
        source = source.replace('MeshInput*', 'TESObjectCELL*')
        source = source.replace('!reinterpret_cast<TESObjectCELL*>(apCell)->HasWater()', '!apCell->HasWater()')
        source = source.replace('ScriptProgram* mesh = apCell->TESObjectCELL_GetLand();',
                                'auto* mesh = reinterpret_cast<ScriptProgram*>(apCell->GetLandscape());')
        source = source.replace('float height = apCell->TESObjectCELL_GetWaterHeight();',
                                'float height = apCell->GetWaterHeight();')
        source = source.replace('apCell->FUN_0054ddd0() && apCell->FUN_0054ddd0()->IsFlag80Set()',
                                'apCell->GetParentWorldSpace() && (apCell->GetParentWorldSpace()->cFlags & 0x80)')
        return source
    if path == 'src/staging/blk_00440000_od.cpp':
        # The native cancel operation lives on the shared ModelLoader.
        return replace_region(source, 'namespace fnv_00448420 {', '}  // namespace fnv_00448420').replace(
            '}  // namespace fnv_00448420', '')
    if path == 'src/staging/blk_00c20000_od_ob1_variant.cpp':
        # The old iterators read byte offsets of a VC9 lock-free map. These
        # operations now run under the same queue lock as submission.
        source = replace_region(source, 'extern long volatile DAT_01202d94;', 'extern int __cdecl BSsprintf(')
        source = replace_region(source, 'namespace fnv_00c3dbf0 { struct TaskPtr; }', 'struct Q\n{')
        return source
    if path == 'src/bsmain/iomanager.h':
        return '#include "iomanager_decls.h"\n'
    if path == 'src/bsmain/queuedfiles.cpp':
        source = replace_region(source, '// @fnv 0x0043bde0', 'struct FUN_00905ba0')
        source = replace_region(source, 'static __forceinline void DeallocateFileName', '#include <windows.h>')
        source = replace_region(source, 'struct PoolHolder', 'static __forceinline void DeadQ1()')
        return source
    if path == 'src/fallout_shared/tessaveloadgame.cpp':
        return drop_functions(source, r'(?m)^void IOManager::CancelAllTasks\(\)\s*\{')
    if path == 'src/fallout_shared/modelloader.cpp':
        source = '#include "fnv_world_loading.h"\n' + source.replace(
            '((FUN_004408d0_S*)g_modelLoader)->ModelLoader_AddBackgroundCloneReference(this);',
            'FnvStartup::QueueBackgroundClone(this, [](QueuedFile* job) { '
            'return static_cast<QueuedReference*>(job)->BackgroundClone(); });')
        source = replace_region(source, 'class ModelLoader\n{', '// Retained: include/Model.h',
                                '#include "fnv_model_loader.h"\n\n')
        source = replace_region(source, '// @fnv 0x00446500', '// If the NiPointer<QueuedFile>',
                                '#include "fnv_queue_file_list.inl"\n\n')
        source = drop_functions(source, r'(?m)^(?:unsigned char IOTask::GetPriorityFromKey|void QueuedKF::DispatchToManager|'
                                r'BSFile\* QueuedFileEntry::GetFile)\([^;{}]*\)\s*\{')
        return source
    if path == 'src/fallout_shared/animation.cpp':
        source = replace_region(source, '// No shared KFModel.h', 'extern ModelLoader* g_modelLoader;',
                                '#include "fnv_model_loader.h"\n')
        for receiver in ('model', 'apKFModel', 'static_cast<KFModel*>(m_pRenderedNodeEntry)'):
            source = source.replace(receiver + '->GetControllerSequence()', receiver + '->GetAnimGroup()')
        source = source.replace('apKFModel->GetRoot()', 'reinterpret_cast<Root490*>(apKFModel->GetControllerSequence())')
        source += ('\n#include "fnv_world_loading.h"\nvoid FnvStartup::UpdateQueuedAnimation(void* animation)\n'
                   '{ static_cast<C00493930*>(animation)->Animation_UpdateQueuedScenegraph(); }\n')
        return source.replace('        delete file;\n        apFileList->RemoveHead();',
                              '        delete[] file;\n        apFileList->RemoveHead();')
    if path == 'src/fallout/ai/processlists.cpp':
        # The array operation takes data, index; no integer pointer slots.
        source = '#include "fnv_world_loading.h"\n#include <vector>\n' + source
        source = source.replace('BSScrapArray<Animation*, 1024> animationArray;',
                                'std::vector<AnimUpdateHelper*> animationArray;')
        source = source.replace('animationArray.Add(panim);',
                                'animationArray.push_back(reinterpret_cast<AnimUpdateHelper*>(panim));')
        source = replace_region(source, '        if (animationArray.GetTarget())', '\n    }\n}',
                                '''        FnvStartup::ParallelFor(static_cast<unsigned>(animationArray.size()),
            [](void* data, unsigned i) {
                FnvStartup::UpdateQueuedAnimation(static_cast<AnimUpdateHelper**>(data)[i]);
            }, animationArray.data());''')
        source = replace_region(source, '    unsigned int count = ((EffectListCount*)&m_kTemporaryEffectList)',
                                '                if (update.finished)', '''    {
        std::vector<EffectUpdate> tasks;
        auto collect = [&](auto& list, unsigned char global) {
            for (auto* node = &list; node; node = node->GetNext())
                if (BSTempEffect* effect = node->GetItem())
                    tasks.push_back({effect, afDeltaTime, global, 0});
        };
        collect(m_kTemporaryEffectList, 1);
        collect(m_kTemporaryEffectList2, 0);
        if (!tasks.empty())
        {
            FnvStartup::ParallelFor(static_cast<unsigned>(tasks.size()), [](void* data, unsigned i) {
                auto& update = static_cast<EffectUpdate*>(data)[i];
                update.finished = !update.effect->Update(update.delta);
            }, tasks.data());
            for (auto& update : tasks)
            {
''')
        return source
    if path == 'src/fallout/misc/main.cpp':
        source = source.replace('extern Receiver86* _DAT_01202d98;\n', '')
        source = source.replace('FnvStartup::LoadAllQueuedPriorities(_DAT_01202d98);',
                                'FnvStartup::LoadAllQueuedPriorities();')
        source = source.replace('((FUN_00456520_Class*)DAT_01202d98)->IOManager_LoadAllQueuedPriorities();',
                                'FnvStartup::LoadAllQueuedPriorities();')
        source = source.replace('    DAT_01202d98->UpdateQueue();', '    FnvStartup::UpdateWorldLoading();')
    if path in ('src/fallout/misc/main.cpp', 'src/fallout/misc/saveload/bgssaveloadmanager.cpp'):
        return '#include "fnv_world_loading.h"\n' + source.replace(
            'g_modelLoader->CancelAllFiles_00448420();', 'FnvStartup::CancelWorldFiles();').replace(
            'IOManager_Pause(DAT_01202d98);', 'FnvStartup::PauseWorldLoading();').replace(
            'IOManager_Resume(DAT_01202d98);', 'FnvStartup::ResumeWorldLoading();')
    return source
