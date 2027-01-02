// Native counterparts of PC 0x00449090, 0x00440540 and 0x00c3c590.
// BSTask and IOTask are abstract. QueuedFile's empty base Run, queue and
// postprocess slots share 0x00483710; actual jobs override those slots.
#include "fnv_world_loading.h"
#include "IOManager.h"
#include "IO_TASK_PRIORITY.h"
#include "MEM_CONTEXT.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "QueuedFileEntry.h"
#include "QueuedKF.h"
#include "fnv_native_allocator.h"
#include "fnv_bsa_hash.h"
#include "fnv_animation_paths.h"
#include "fnv_file_finder.h"
#include "BSFileEntry.h"
#include "BSFile.h"
#include <atomic>
#include <algorithm>
#include <memory>
#include <new>
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <vector>
#include <intrin.h>

extern IOManager* DAT_01202d98;
namespace {
std::atomic<unsigned> serial{0}, fallbackOrder{0};
}

template<class T> BSTask<T>::BSTask() : unk04(0), BackgroundTask(0), eState(BS_TASK_STATE_PENDING), Key(0) {}
template<class T> BSTask<T>::~BSTask() = default;
template<class T> void BSTask<T>::Cancel(BS_TASK_STATE, void*) { eState = BS_TASK_STATE_CANCELED; }
template<class T> void BSTask<T>::Cancel() { Cancel(eState, nullptr); }
template<class T> bool BSTask<T>::GetDescription(char*, unsigned) { return false; }
template class BSTask<__int64>;

IOTask::IOTask(int priority) : IOTask(static_cast<IO_TASK_PRIORITY>(priority)) {}
IOTask::~IOTask() = default;
void IOTask::Cancel(BS_TASK_STATE, void*) { eState = BS_TASK_STATE_CANCELED; }
bool IOTask::GetDescription(char*, unsigned) { return false; }
void IOTask::ProcessLoadedAnimIdle() {}
void IOTask::AcquireReference() { _InterlockedIncrement(reinterpret_cast<volatile long*>(&BackgroundTask)); }
void IOTask::BSTask_int64_DecRefCount()
{
    if (!_InterlockedDecrement(reinterpret_cast<volatile long*>(&BackgroundTask)))
        delete this;
}

bool IOTask::BSTask_int64_GetTaskFinished()
{
    return eState == BS_TASK_STATE_FINISHED || eState == BS_TASK_STATE_COMPLETED;
}
bool IOTask::BSTask_int64_GetTaskCanceled() { return eState == BS_TASK_STATE_CANCELED; }
void IOTask::SetState(long value) { eState = static_cast<BS_TASK_STATE>(value); }

unsigned short IOTask::IOTask_GetNextCounter() { return static_cast<unsigned short>(++serial); }
unsigned IOTask::InitScriptRunLockTask() { return ++fallbackOrder; }
unsigned char IOTask::GetPriorityFromKey(__int64& key) { return static_cast<unsigned char>(key >> 16); }
unsigned char IOTask::GetPriority() { return GetPriorityFromKey(Key); }
IO_TASK_PRIORITY IOTask::IOTask_GetIOTaskPriority() { return static_cast<IO_TASK_PRIORITY>(GetPriority()); }
void IOTask::SetKey(char file, unsigned offset, unsigned char priority, unsigned short counter)
{
    Key = (std::uint64_t(static_cast<unsigned char>(file)) << 56) |
          (std::uint64_t(offset) << 24) | (unsigned(priority) << 16) | counter;
}
void IOTask::GenerateKey() { SetKey(3, InitScriptRunLockTask(), GetPriority(), IOTask_GetNextCounter()); }
void IOTask::ChangePriority(int priority)
{
    Key = (Key & ~0xff0000LL) | ((static_cast<unsigned>(priority) & 0xffu) << 16);
}
void IOTask::ChangePriority(IO_TASK_PRIORITY priority) { ChangePriority(int(priority)); }
void IOTask::SetIOTaskPriority(IO_TASK_PRIORITY priority) { ChangePriority(int(priority)); }
void IOTask::AddToPostProcessQueue()
{
    if (!DAT_01202d98)
        throw std::logic_error("postprocess before IOManager initialization");
    DAT_01202d98->Post(this);
}

// Native equivalents of QueuedChildren and QueuedParents. The matching
// array implementation allocates four bytes per element and uses raw copies.
using Files = std::vector<NiPointer<QueuedFile>>;
struct QueuedFile::Children { Files files; unsigned finished = 0; };
struct QueuedFile::Parents { Files files; };
namespace {
auto Find(Files& files, QueuedFile* task)
{
    return std::find_if(files.begin(), files.end(), [task](const auto& file) { return file.m_pObject == task; });
}
}
QueuedFile::QueuedFile(int priority) : IOTask(priority), eContext(static_cast<MEM_CONTEXT>(FnvMemory::Context())),
    spParent(nullptr), pChildren(nullptr), pAdditionalParents(nullptr) {}
QueuedFile::QueuedFile(IO_TASK_PRIORITY priority) : QueuedFile(int(priority)) {}
QueuedFile::~QueuedFile() { delete pAdditionalParents; delete pChildren; }
void QueuedFile::IncRefCount() { AcquireReference(); }
void QueuedFile::DecRefCount() { BSTask_int64_DecRefCount(); }
void QueuedFile::Run() {}
void QueuedFile::Finish() { OnChildCompletion(); }
void QueuedFile::DispatchToManager() {}
bool QueuedFile::GetDescription(char*, unsigned) { return false; }
void QueuedFile::ProcessLoadedAnimIdle() {}
void QueuedFile::GenerateKey() { IOTask::GenerateKey(); }
void QueuedFile::ChangePriority(IO_TASK_PRIORITY priority)
{
    IOTask::ChangePriority(priority);
    if (pChildren)
        for (auto& child : pChildren->files)
            if (child->GetPriority() > priority)
                child->ChangePriority(priority);
}
unsigned QueuedFile::GetChildCount()
{
    return pChildren ? static_cast<unsigned>(pChildren->files.size()) : 0;
}
unsigned QueuedFile::GetChildCountFinished() { return pChildren ? pChildren->finished : 0; }
bool QueuedFile::GetAllChildrenFinished() { return GetChildCount() == GetChildCountFinished(); }
bool QueuedFile::QueuedFile_GetAllChildrenFinished() { return GetAllChildrenFinished(); }
bool IOTask::QueuedFile_GetAllChildrenFinished() { return static_cast<QueuedFile*>(this)->GetAllChildrenFinished(); }
void IOTask::NotifyParents() { static_cast<QueuedFile*>(this)->QueuedFile::OnChildCompletion(); }
void QueuedFile::AddChild(QueuedFile* child)
{
    if (!child || child == this)
        throw std::invalid_argument("invalid queued file dependency");
    if (!pChildren)
        pChildren = new Children;
    if (Find(pChildren->files, child) == pChildren->files.end())
        pChildren->files.emplace_back(child);
}
void QueuedFile::SetParent(QueuedFile* parent)
{
    if (!parent || spParent.m_pObject == parent)
        return;
    if (spParent.m_pObject)
        return AddAdditionalParent(parent);
    parent->AddChild(this);
    spParent = parent;
}
void QueuedFile::AddAdditionalParent(QueuedFile* parent)
{
    if (!parent || spParent.m_pObject == parent)
        return;
    if (!pAdditionalParents)
        pAdditionalParents = new Parents;
    auto& parents = pAdditionalParents->files;
    if (Find(parents, parent) == parents.end())
    {
        parents.reserve(parents.size() + 1);
        parent->AddChild(this);
        parents.emplace_back(parent);
    }
}
void QueuedFile::HandleChildCompletion(QueuedFile* child)
{
    if (!pChildren || Find(pChildren->files, child) == pChildren->files.end())
        return;
    ++pChildren->finished;
    OnChildCompletion();
}
// Publish a new file only after both dependency links exist. An I/O
// rejection (e.g. shutdown) must not leave a parent waiting forever.
bool FnvStartup::SubmitNewFile(IOManager& io, QueuedFile* file, QueuedFile* parent)
{
    if (!file || file->eState != BS_TASK_STATE_PENDING || file->spParent.m_pObject ||
        file->pAdditionalParents || (parent && parent->BSTask_int64_GetTaskCanceled()))
        return false;
    if (!parent)
        return io.AddTask(file);
    if (parent->pChildren && Find(parent->pChildren->files, file) != parent->pChildren->files.end())
        return false;
    NiPointer<QueuedFile> keep(file);
    file->SetParent(parent);
    auto unlink = [&] {
        auto& children = parent->pChildren->files;
        const auto edge = Find(children, file);
        if (edge != children.end())
            children.erase(edge);
        file->spParent = nullptr;
    };
    try {
        if (io.AddTask(file))
            return true;
    } catch (...) {
        unlink();
        throw;
    }
    unlink();
    return false;
}
void QueuedFile::OnChildCompletion()
{
    // PC 0x00c3c930. Drop the back-links before a notification that may
    // release the last outside owner or synchronously complete a grandparent.
    if ((!spParent.m_pObject && !pAdditionalParents) || !BSTask_int64_GetTaskFinished() || !GetAllChildrenFinished())
        return;
    NiPointer<QueuedFile> hold(this);
    auto first = spParent;
    spParent = nullptr;
    std::unique_ptr<Parents> more(pAdditionalParents);
    pAdditionalParents = nullptr;
    if (first.m_pObject)
        first->HandleChildCompletion(this);
    if (more)
        for (auto& parent : more->files)
            parent->HandleChildCompletion(this);
}
void QueuedFile::Cancel(BS_TASK_STATE previous, void* owner)
{
    // 0x00c3cb70: a shared request belongs to its other parents too.
    if (!owner || owner == spParent.m_pObject)
        spParent = nullptr;
    if (pAdditionalParents)
    {
        auto& parents = pAdditionalParents->files;
        if (owner) {
            auto match = Find(parents, static_cast<QueuedFile*>(owner));
            if (match != parents.end())
                parents.erase(match);
        }
        if (!owner || parents.empty()) {
            delete pAdditionalParents;
            pAdditionalParents = nullptr;
        }
    }
    if (spParent.m_pObject || pAdditionalParents)
    {
        eState = previous;
        return;
    }
    eState = BS_TASK_STATE_CANCELED;
    if (pChildren)
        for (auto& child : pChildren->files)
            if (DAT_01202d98)
                DAT_01202d98->Cancel(child.m_pObject, this);
            else
                child->Cancel(child->eState, this);
}
void IOTask::QueuedFile_Cancel(int previous, RefObj* owner)
{
    static_cast<QueuedFile*>(this)->QueuedFile::Cancel(static_cast<BS_TASK_STATE>(previous), owner);
}
void IOTask::QueuedFile_AddAdditionalParent(RefObj* owner)
{
    static_cast<QueuedFile*>(this)->AddAdditionalParent(reinterpret_cast<QueuedFile*>(owner));
}

#if defined(_M_IX86)
// C3CE60: the next two words (+30/+34) belong to derived tasks.
// An archive snapshot only exists for an owned filename. Keep them
// together; a borrowed BSFileEntry need not have any filename at all.
static_assert(sizeof(QueuedFileEntry) == 0x30);
static_assert(offsetof(QueuedFileEntry, pFileName) == 0x28);
static_assert(offsetof(QueuedFileEntry, pFileEntry) == 0x2c);
namespace {
struct QueuedPath {
    BSFileEntry snapshot;
    unsigned char index;
};
QueuedPath& PathInfo(char* path)
{
    return *reinterpret_cast<QueuedPath*>(path - sizeof(QueuedPath));
}
void ReleasePath(char* path)
{
    if (!path)
        return;
    PathInfo(path).~QueuedPath();
    delete[] (path - sizeof(QueuedPath));
}
}
QueuedFileEntry::QueuedFileEntry(int priority) : QueuedFile(priority),
    pFileName(nullptr), pFileEntry(nullptr) {}
QueuedFileEntry::~QueuedFileEntry() { ReleasePath(pFileName); }
void QueuedFileEntry::SetFileEntry(BSFileEntry* entry)
{
    if (pFileEntry == entry)
        return;
    if (pFileName)
        PathInfo(pFileName).index = 0;
    pFileEntry = entry;
}
void QueuedFileEntry::SetFileName(const char* name)
{
    char* copy = nullptr;
    if (name) {
        const size_t length = std::strlen(name) + 1;
        if (length > SIZE_MAX - sizeof(QueuedPath))
            throw std::bad_alloc();
        auto* storage = new char[sizeof(QueuedPath) + length];
        ::new (storage) QueuedPath{};
        copy = storage + sizeof(QueuedPath);
        std::memcpy(copy, name, length);
    }
    ReleasePath(pFileName);
    pFileName = copy;
    pFileEntry = nullptr;
}
#else
QueuedFileEntry::QueuedFileEntry(int priority) : QueuedFile(priority),
    pFileName(nullptr), pFileEntry(nullptr), ownedEntry(nullptr), archiveIndex(0) {}
QueuedFileEntry::~QueuedFileEntry() { delete[] pFileName; delete ownedEntry; }
void QueuedFileEntry::SetFileEntry(BSFileEntry* entry)
{
    if (pFileEntry == entry)
        return;
    delete ownedEntry;
    ownedEntry = nullptr;
    pFileEntry = entry;
    archiveIndex = 0;
}
void QueuedFileEntry::SetFileName(const char* name)
{
    const auto length = name ? std::strlen(name) + 1 : 0;
    auto copy = length ? new char[length] : nullptr;
    if (length)
        std::memcpy(copy, name, length);
    delete[] pFileName;
    pFileName = copy;
    SetFileEntry(nullptr);
}
#endif
char* QueuedFileEntry::GetFileName() { return pFileName; }
BSFileEntry* QueuedFileEntry::GetFileEntry() { return pFileEntry; }
void QueuedFileEntry::SetFileName(char* name) { SetFileName(static_cast<const char*>(name)); }
void QueuedFileEntry::SetFileName_00c3cee0(const char* name) { SetFileName(name); }

void QueuedFileEntry::GetLookupFileName(int type, char* out)
{
    *out = 0;
    if (!pFileName || !*pFileName)
        return;
    std::string path(pFileName);
    if (type == 0)
    {
        path = FnvStartup::ModelKey(pFileName);
        if (path.empty())
            return;
        path.insert(0, "Data\\Meshes\\");
    }
    if (path.size() < 260)
        std::memcpy(out, path.c_str(), path.size() + 1);
}
void QueuedFileEntry::LookupFileEntry(int type)
{
    SetFileEntry(nullptr);
    if (type < 0 || type >= 9)
        return;
    char name[260];
    GetLookupFileName(type, name);
#if defined(_M_IX86)
    if (*name) {
        auto& info = PathInfo(pFileName);
        unsigned char index = 0;
        if (FnvStartup::CopyArchiveEntry(name, 1u << type, info.snapshot, index)) {
            pFileEntry = &info.snapshot;
            info.index = index;
        }
    }
#else
    BSFileEntry entry{};
    if (*name && FnvStartup::CopyArchiveEntry(name, 1u << type, entry, archiveIndex))
        pFileEntry = ownedEntry = new BSFileEntry(entry);
#endif
}
void QueuedFileEntry::LookupFileEntryByArchive(int type) { LookupFileEntry(type); }
unsigned char QueuedFileEntry::GetFileIndex()
{
#if defined(_M_IX86)
    return pFileName ? PathInfo(pFileName).index : 0;
#else
    return archiveIndex;
#endif
}
void QueuedFileEntry::GenerateKey()
{
    if (pFileEntry)
        SetKey(GetFileIndex(), pFileEntry->iOffset & FnvStartup::BsaDataOffsetMask, GetPriority(), IOTask_GetNextCounter());
    else
        IOTask::GenerateKey();
}
void IOTask::QueuedFileEntry_GenerateKey() { static_cast<QueuedFileEntry*>(this)->QueuedFileEntry::GenerateKey(); }

BSFile* QueuedFileEntry::GetFile(int type, int flags)
{
    // An owned entry describes the archive at queue time. Resolve named
    // requests again so a remount cannot return another file at that offset.
#if defined(_M_IX86)
    if (pFileEntry && (!pFileName || pFileEntry != &PathInfo(pFileName).snapshot))
#else
    if (pFileEntry && !ownedEntry)
#endif
        if (auto* file = FnvStartup::OpenQueuedArchiveFile(type, pFileEntry, 0xffffffffu))
            return file;
    char name[260];
    GetLookupFileName(type, name);
    return *name ? FnvStartup::OpenGameFile(name, NiFile::READ_ONLY, 0xffffffffu, flags) : nullptr;
}
bool QueuedFileEntry::GetDescription(char* out, unsigned capacity, char* label)
{
    if (!out || !capacity || !label)
        return false;
    const auto size = pFileEntry ?
        std::snprintf(out, capacity, "Queued %s %s with file entry offset %u and size %u", label,
                      pFileName ? pFileName : "", pFileEntry->iOffset & 0x7fffffff, pFileEntry->iSize & 0x3fffffff) :
        std::snprintf(out, capacity, "Queued %s %s", label, pFileName ? pFileName : "");
    return size >= 0 && static_cast<unsigned>(size) < capacity;
}
