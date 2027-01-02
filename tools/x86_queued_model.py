"""Win32: use one QueuedModel layout and lifetime for 443D30, 443DC0 and 447080."""

from x86_doors import block, edit
from x86_terminal_geometry import LOADER


HEADER = '''#pragma once
#include "QueuedFileEntry.h"

class Model;
class TESModel;
class FileEntryList;

// 01016890. The MSVC PC allocator and QueuedTreeModel both use 0x48.
class alignas(8) QueuedModel : public QueuedFileEntry
{
public:
    QueuedModel(const char*, int, int, bool, bool);
    QueuedModel(TESModel*, int, int, bool, bool);
    QueuedModel(Model*, int);
    ~QueuedModel() override;
    void Run() override;
    void Finish() override;
    bool GetDescription(char*, unsigned) override;
    void GenerateKey() override;
    void DispatchToManager() override;
    void OnChildCompletion() override;
    unsigned char GetFileIndex() override;
    virtual void QueueTextureFiles(FileEntryList*);

    enum : unsigned char {
        Prepare = 1, AddManual = 2, DoneQueuing = 4, Cached = 8, Force = 16, FaceGen = 32
    };
    NiPointer<Model> model;
    TESModel* source;
    int lod;
    unsigned char flags;
    float distance;
    unsigned char reserved44[4]; // Keep the first derived field at +48.
};
static_assert(sizeof(QueuedModel) == 0x48);
static_assert(offsetof(QueuedModel, model) == 0x30);
static_assert(offsetof(QueuedModel, source) == 0x34);
static_assert(offsetof(QueuedModel, lod) == 0x38);
static_assert(offsetof(QueuedModel, flags) == 0x3c);
static_assert(offsetof(QueuedModel, distance) == 0x40);
'''


def loader(text):
    text = block(text, '// Retrieves the spell list from the TESSpellList at offset 0x34',
                 '// @fnv 0x0043ec60', '')
    text = block(text, '// @fnv 0x0043ca30', '// @fnv 0x0043c4b0', '')
    text = block(text, 'namespace fnv_0043c6e0 {', 'namespace fnv_0043e0f0 {', '')
    for name in ('fnv_0043c960', 'fnv_0043cb50'):
        end = '}  // namespace ' + name
        text = edit(block(text, 'namespace ' + name + ' {', end, ''), end, '')
    text = block(text, 'namespace fnv_0043d180 {', 'class NodePointer\n',
                 '''namespace fnv_0043d180 {
struct Obj43;
NiPoint3 __cdecl TESObjectREFR_GetBoundMax(Obj43*);
}

''')
    text = block(text, '// HighProcess_MLd model-file loader', '__if_not_exists(WaitForSingleObject)',
                 '#include "fnv_win32_queued_model.inl"\n\n')
    text = block(text, 'struct QueueObj\n{\n    int state;', 'class MagicItem;', '')
    text = block(text, 'namespace fnv_00443dc0 {', 'namespace fnv_00448080 {', '')
    text = block(text, 'namespace fnv_00444dc0 {', 'struct FUN_00444dc0_ref\n',
                 '''#include "fnv_win32_model_request.inl"
namespace fnv_00444dc0 {
struct QHeadPtrDest { QueuedModel* task; };
''')
    text = edit(text, '    QueueObj kQueued(0);', '    ModelRequest kQueued;')
    text = block(text, '    ((QueueModelHolder*)g_modelLoader)->ModelLoader_QueueModel_00443dc0(',
                 '\n}', '''    QueueModelRequest(*g_modelLoader, reinterpret_cast<TESModel*>(iHandle),
                      kQueued.task, aePriority, reinterpret_cast<QueuedFile*>(apParent),
                      iLOD, true, false, false, fFadeDist);
    AssignModelRequest(aspQueuedModel->task, kQueued.task);''')
    text = edit(text, 'extern QueueModelHolder* g_QueueHolder;\n', '')
    text = edit(text, '    unsigned int m_2c[20];', '    QueuedModel* m_2c[20];')
    text = block(text, '            g_QueueHolder->ModelLoader_QueueModel_00443dc0(',
                 '            reinterpret_cast<SaveHolder*>(g_QueueHolder)',
                 '''            QueueModelRequest(*g_modelLoader, reinterpret_cast<TESModel*>(v),
                              m_2c[i], IOTask_GetIOTaskPriority(), reinterpret_cast<QueuedFile*>(this),
                              3, true, true, true, 0.f);
''')
    return edit(text, 'reinterpret_cast<SaveHolder*>(g_QueueHolder)',
                'reinterpret_cast<SaveHolder*>(g_modelLoader)')


def queued_model(text, path):
    if path == 'include/QueuedModel.h':
        return HEADER
    if path == LOADER:
        return loader(text)
    if path == 'src/generated/global_object_initializers.cpp':
        for address in ('011c3be4', '011c3bb8'):
            key = 'g_' + address
            text = edit(text, f'GlobalObject_0044f440 {key}({key}_arg0, {key}_arg1);\n', '')
    return text
