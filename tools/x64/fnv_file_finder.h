#pragma once

class BSFile;
class BSFileEntry;

namespace FnvStartup {

bool InitializeFileFinder(const char* baseDirectory, int logging, bool secondary);
#if defined(_M_IX86)
void DestroyFileFinder();
#endif
void RegisterSearchPath(const char* path);
bool ResolveLooseFile(const char* path, char (&resolved)[260], unsigned flags);
BSFile* OpenGameFile(const char* path, int mode, unsigned size, unsigned type = 0xffffu);
BSFile* OpenQueuedArchiveFile(int archiveTypeIndex, BSFileEntry* entry, unsigned size);
// The same names and token order used by ArchiveManager at 0x00af4550.
bool MountStartupArchives();
bool MountArchiveFile(const char* path);
void MountUpdateArchive();
void MountPluginArchives(const char* pluginName, bool hasMasters);

}
