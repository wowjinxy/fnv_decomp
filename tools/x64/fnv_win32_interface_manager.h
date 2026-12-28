#pragma once
// Shared by BSMain and the reconstructed container methods. The Win32
// manager at +14 stores an array of (thread ID, per-thread interface).
template <class T> class ThreadInterfaceManager
{
  public:
    struct ThreadInterfaceEntry
    {
        ThreadInterfaceEntry();
        unsigned int uiThreadID;
        T* pInterface;
    };
    unsigned int uiMaxThreads;
    unsigned int uiTLSIndex;
    ThreadInterfaceEntry* m_pThreadInterfaceEntries;
    unsigned int uiThreadCount;
    ThreadInterfaceManager(unsigned int maxThreads);
};
