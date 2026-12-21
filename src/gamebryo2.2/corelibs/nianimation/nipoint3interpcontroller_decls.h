extern unsigned int DAT_011f404c;
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile*);

inline void* operator new(size_t, NiBoolInterpController& p)
{
    return &p;
}
