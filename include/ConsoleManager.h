#pragma once
#include <stddef.h>
#include <stdarg.h>
#include "BSStringT.h"
#include "NiTListBase.h"
#include "NiTListItem.h"

class ScriptCompiler;

// PC 0071AF10. Output and command history have distinct 12-byte list heads.
class DFALL_NiTListItem_BSStringT_char_____;
class ConsoleManager;
class NiTList_BSStringT_char___;
typedef NiTListBase<DFALL_NiTListItem_BSStringT_char_____, BSStringT<char> > NiTListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___;
class NiTListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char_____AntiBloatAllocator;
class NiTListItem_BSStringT_char___;
class NiTPointerListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___;

#pragma pack(push, 4)
class DFALL_NiTListItem_BSStringT_char_____
{
  public:
    NiTListItem<BSStringT<char>>* Allocate();
    void Deallocate(NiTListItem<BSStringT<char>>*);
};
#pragma pack(pop)
static_assert(sizeof(void*) != 4 || sizeof(DFALL_NiTListItem_BSStringT_char_____) == 1);
#pragma pack(push, 4)
class NiTListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char_____AntiBloatAllocator
    : public DFALL_NiTListItem_BSStringT_char_____
{
  public:
    unsigned int m_uiCount;  // +0x0, 4 bytes
};
#pragma pack(pop)
static_assert(sizeof(void*) != 4 || sizeof(NiTListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char_____AntiBloatAllocator) == 4);
static_assert(sizeof(void*) != 4 || offsetof(NiTListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char_____AntiBloatAllocator,
                           m_uiCount) == 0);
static_assert(sizeof(void*) != 4 || sizeof(NiTListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___) == 12);
static_assert(sizeof(void*) != 4 || offsetof(NiTListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___, m_pkHead) == 0);
static_assert(sizeof(void*) != 4 || offsetof(NiTListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___, m_pkTail) == 4);
static_assert(sizeof(void*) != 4 || offsetof(NiTListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___, m_kItemCount) == 8);
#pragma pack(push, 4)
class NiTPointerListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___
    : public NiTListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___
{
  public:
    NiTPointerListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___();
    ~NiTPointerListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___();
};
#pragma pack(pop)
static_assert(sizeof(void*) != 4 || sizeof(NiTPointerListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___) == 12);
#pragma pack(push, 4)
class NiTList_BSStringT_char___ : public NiTPointerListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___
{
  public:
    NiTList_BSStringT_char___();
    ~NiTList_BSStringT_char___();
    void AppendOutput(const BSStringT<char>& line);
    int LineCount() const;
};
#pragma pack(pop)
static_assert(sizeof(void*) != 4 || sizeof(NiTList_BSStringT_char___) == 12);
#pragma pack(push, 4)
class ConsoleManager
{
  public:
    ScriptCompiler* m_pScriptCompiler;            // +0x0, 4 bytes
    NiTList_BSStringT_char___ m_kOutputLines;     // +0x4, 12 bytes
    NiTList_BSStringT_char___ m_kCommandHistory;  // +0x10, 12 bytes
    int m_iCommandHistoryPosition;                // +0x1C, 4 bytes
    int m_iScrollPosition;                        // +0x20, 4 bytes
    int m_iOutputLineCount;                       // +0x24, 4 bytes
    bool m_bVisible;                              // +0x28, 1 bytes
    unsigned char layoutPadding29[3];
    int iConsoleLineSpacing;  // +0x2C, 4 bytes
    int m_iConsoleX;          // +0x30, 4 bytes
    int m_iConsoleY;          // +0x34, 4 bytes
    signed char cVisible;            // +0x38, 1 bytes
    bool bIsActive;           // +0x39, 1 bytes
    bool m_bRecordingBatch;   // +0x3A, 1 bytes
    unsigned char layoutPadding3B[1];
    int m_iBatchCommandCount;           // +0x3C, 4 bytes
    char m_aacCommandHistory[20][100];  // +0x40, 2000 bytes
    char m_acOutputFilename[260];       // +0x810, 260 bytes

    bool Idle(int);
    bool IsConsoleActive();
    void VPrintLine(const char* format, va_list arguments);
    void WriteLine(const char* text);
    void DrawConsoleLines();
    void DumpTextureList();
    static ConsoleManager* Instance(bool bCreate);

  private:
    friend void DestroyMenuConsoleSingleton();
    ConsoleManager();
    ~ConsoleManager();
    void Init();
    static ConsoleManager* pInstance;
};
#pragma pack(pop)
static_assert(sizeof(void*) != 4 || sizeof(ConsoleManager) == 2324);
static_assert(sizeof(void*) != 4 || offsetof(ConsoleManager, m_pScriptCompiler) == 0);
static_assert(sizeof(void*) != 4 || offsetof(ConsoleManager, m_kOutputLines) == 4);
static_assert(sizeof(void*) != 4 || offsetof(ConsoleManager, m_kCommandHistory) == 16);
static_assert(sizeof(void*) != 4 || offsetof(ConsoleManager, m_iCommandHistoryPosition) == 28);
static_assert(sizeof(void*) != 4 || offsetof(ConsoleManager, m_iScrollPosition) == 32);
static_assert(sizeof(void*) != 4 || offsetof(ConsoleManager, m_iOutputLineCount) == 36);
static_assert(sizeof(void*) != 4 || offsetof(ConsoleManager, m_bVisible) == 40);
static_assert(sizeof(void*) != 4 || offsetof(ConsoleManager, iConsoleLineSpacing) == 44);
static_assert(sizeof(void*) != 4 || offsetof(ConsoleManager, m_iConsoleX) == 48);
static_assert(sizeof(void*) != 4 || offsetof(ConsoleManager, m_iConsoleY) == 52);
static_assert(sizeof(void*) != 4 || offsetof(ConsoleManager, cVisible) == 56);
static_assert(sizeof(void*) != 4 || offsetof(ConsoleManager, bIsActive) == 57);
static_assert(sizeof(void*) != 4 || offsetof(ConsoleManager, m_bRecordingBatch) == 58);
static_assert(sizeof(void*) != 4 || offsetof(ConsoleManager, m_iBatchCommandCount) == 60);
static_assert(sizeof(void*) != 4 || offsetof(ConsoleManager, m_aacCommandHistory) == 64);
static_assert(sizeof(void*) != 4 || offsetof(ConsoleManager, m_acOutputFilename) == 2064);

using ConsoleStringList = NiTListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___;
using ConsoleStringNode = NiTListItem<BSStringT<char>>;
template<> void ConsoleStringList::RemoveAll();
template<> void ConsoleStringList::DeleteItem(ConsoleStringNode* node);
void __cdecl _MenuConsole_PrintLine(ConsoleManager* console, const char* format, ...);
