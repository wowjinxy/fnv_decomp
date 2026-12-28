#pragma once

class IOTask;
class QueuedFile;
class IOManager;
class BSFileEntry;

namespace FnvStartup {
// These services belong to TES, not individual levels. A reset cancels
// outstanding files but may continue to use the same workers.
void StartWorldLoadingServices(bool parallelTasks);
void StopWorldLoadingServices();
void LoadAllQueuedPriorities();
bool UpdateWorldLoading();
void CancelWorldFiles();
void PauseWorldLoading();
void ResumeWorldLoading();
#if defined(_M_IX86)
void RequestWorldLoadingExit();
#endif

using WorkItem = void (*)(void* data, unsigned index);
void ParallelFor(unsigned count, WorkItem, void* data);
void UpdateQueuedAnimation(void*);
using Clone = bool (*)(QueuedFile*);
void QueueBackgroundClone(QueuedFile*, Clone);
bool SubmitNewFile(IOManager&, QueuedFile*, QueuedFile* parent);
bool CopyArchiveEntry(const char* path, unsigned type, BSFileEntry& entry, unsigned char& fileIndex);
}
