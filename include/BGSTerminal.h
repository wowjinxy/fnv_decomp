#pragma once

#include <stddef.h>
#include "TESObjectACTI.h"
#include "TESDescription.h"
#include "MagicTarget.h"
#include "TerminalCompareData.h"

class BGSNote;
class TerminalMenuItem;

// pdb: class BGSTerminal, size 0xa8, bases: TESObjectACTI, TESDescription, 3 members
class BGSTerminal : public TESObjectACTI, public TESDescription
{
public:
    BGSTerminal();
    virtual ~BGSTerminal();

    virtual void InitializeComponent();
    virtual void ClearData();
    virtual bool LoadForm(TESFile* modInfo);
    virtual void SaveForm(void);
    virtual void InitItem(void);
    virtual void CopyFrom(const TESForm* apCopy);
    virtual bool Compare(TESForm* apCompare);

    void ResetFormData();
    bool Load(TESFile* apFile);
    void BGSTerminal_SetPassword(BGSNote* note);
    void AddMenuItem(TerminalMenuItem* apItem);
    BSSimpleList<TerminalMenuItem*>* FUN_00461150();

    BSSimpleList<TerminalMenuItem*> m_kMenuItems;
    BGSNote* pPassword;
    TerminalCompareData Data;
};

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 38
typedef char BGSTerminal_size_check[(sizeof(BGSTerminal) == 0xA8) ? 1 : -1];
#endif
#line 39
typedef char BGSTerminal_menu_items_offset_check[(offsetof(BGSTerminal, m_kMenuItems) == 0x98) ? 1 : -1];
typedef char BGSTerminal_password_offset_check[(offsetof(BGSTerminal, pPassword) == 0xA0) ? 1 : -1];
typedef char BGSTerminal_data_offset_check[(offsetof(BGSTerminal, Data) == 0xA4) ? 1 : -1];
