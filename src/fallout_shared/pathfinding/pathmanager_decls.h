#include "../../../include/Pathing.h"
#include "../../../include/RecursiveSpinLock.h"
// fallout_shared/pathfinding/pathmanager_decls.h: unit-specific path manager declarations


#include "../../../include/ActorPathingMessage.h"
class PathingRequest;


#include "../../../include/NiMemObject.h"





class ParentSpaceNode;
#include "../../../include/BSSimpleArray.h"


template <class T> class NiTNewInterface;

#include "../../../include/NiTArray.h"

struct Struct_004b0680
{
    int m_val;
    void* m_ptr;
    Struct_004b0680(int val, void* ptr);
    ~Struct_004b0680();
};


class PerformanceMeasurement;
class PerformanceTimerManager
{
  public:
    PerformanceMeasurement* Register(char*, char*, bool, bool);
};

#include "../../../include/MEM_CONTEXT.h"


// pdb: class PathManagerImpl, size 0x1498 (here 0x14c0), 11 members
class PathManagerImpl
{
  public:
    char pad[0x14c0];
    PathManagerImpl();
    bool Initialize();
    bool BuildPath(NiPointer<PathingRequest> m_pPathingRequest, NiPointer<ActorPathingMessageQueue> spQueue);

    bool PathManagerImpl_TaskTryLock();
    void PathManagerImpl_TaskUnlock();
    bool GetByteAtOffsetC34();
    void DispatchPathingMessage(const Struct_004b0680& item);
};

class INISettingCollection;

extern SettingT<INISettingCollection> g_011d77cc;

struct DummyTimer
{
    void FUN_00483710();
};

// pdb: class PathManager, size 0x8, 2 members
class PathManager
{
  public:
    PathManagerImpl* pImpl; // src: XBOX_RETAIL_PDB +0x0 (old: m_pPathManagerImpl)
    PerformanceTimerManager PerformanceTimer; // src: XBOX_RETAIL_PDB +0x4 (old: m_kPerformanceTimerManager)
    PathManager();
    bool Initialize();
    bool BuildPath(NiPointer<PathingRequest> aspRequest, NiPointer<ActorPathingMessageQueue> aspMessageQueue,
                   bool abQueue);

    static PathManager* GetRandomGenerator();
    PathManagerImpl* Modelloader_GetReferencedThis();
    DummyTimer* FUN_00717e50();
};

extern "C" char DAT_0103a1bc[];
extern "C" char DAT_0106d624[];
extern "C" char DAT_0106d560[];
