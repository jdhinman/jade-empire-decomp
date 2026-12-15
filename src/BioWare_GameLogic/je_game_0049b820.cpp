// Function: je_game_0049b820
// Address:  0x0049b820 (424 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:28:04.663Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049b820
/*
 * Notes:
 * Implements CNWVirtualMachineCommands::ExecuteCommandShowTutorialPanel, an NWScript command handler that creates and configures GUI panel 0x43 with up to three positive integer parameters and an optional title string.
 * 
 * Parameters & Layout:
 * - __thiscall on CNWVirtualMachineCommands taking (int nCommandId, int nParameters) with callee stack cleanup (ret 0x8); neither parameter is read directly.
 * - Accesses CVirtualMachine* from g_pExoBase at +0x9C and CGuiManager* from g_pExoBase at +0xB4.
 * - Stack frame (sub esp, 0x1C) holds nParam2 (+0x04), nParam3 (+0x08), nParam1 (+0x0C), a 4-byte EH copy-arg temp (+0x10), and a 12-byte CExoStringEx sTitle (+0x14..+0x1F).
 * 
 * Algorithm & Side Effects:
 * - Pops three integers (nParam1, nParam2, nParam3) via StackPopInteger and sTitle via StackPopString; any pop failure destroys sTitle and returns -100 (stack underflow).
 * - Calls CGuiManager::CreatePanel(0x43, 0) to instantiate/open panel 0x43.
 * - Conditionally configures panel 0x43 when each parameter is positive:
 *   - nParam2 > 0 -> GetPanel(0x43)->SetNumericParamA(nParam2)
 *   - nParam3 > 0 -> GetPanel(0x43)->SetNumericParamB(nParam3)
 *   - nParam1 > 0 -> GetTutorial()->SetStringParam(nParam1, CExoStringEx(""))
 *   - sTitle.GetLength() > 0 -> GetTutorial()->SetTitle(sTitle)
 * - Destroys sTitle and returns 0.
 * 
 * Compiler Notes:
 * - Inline CGuiManager::GetTutorial() wrapper around GetPanel(0x43) reproduces the exact MSVC 7.1 EH state 1 and state 2 transitions guarding the by-value CExoStringEx arguments during GetPanel(0x43).
 */

#include "je_common.h"

class CExoStringEx : public CExoString {
public:
    int m_nMemoryPool;

    CExoStringEx();
    CExoStringEx(const char* sText);
    CExoStringEx(const CExoStringEx& other);
    ~CExoStringEx();
    int GetLength();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pnValue);
    int StackPopString(CExoStringEx* psValue);
};

class CGuiTutorialPanel {
public:
    void SetNumericParamA(int nValue);
    void SetNumericParamB(int nValue);
    void SetStringParam(int nValue, CExoStringEx sText);
    void SetTitle(CExoStringEx sTitle);
};

class CGuiManager {
public:
    CGuiTutorialPanel* GetPanel(int nPanelId);
    CGuiTutorialPanel* GetTutorial() { return GetPanel(0x43); }
    void CreatePanel(int nPanelId, int nFlags);
};

struct CExoBase {
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    unsigned char m_padA0[0x14];
    CGuiManager* m_pGuiManager;
};

extern CExoBase* g_pExoBase;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandShowTutorialPanel(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandShowTutorialPanel(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pExoBase->m_pVirtualMachine;
    CExoStringEx sTitle;
    int nParam2;
    int nParam3;
    int nParam1;

    if (!pVM->StackPopInteger(&nParam1)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nParam2)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nParam3)) {
        return -100;
    }
    if (!pVM->StackPopString(&sTitle)) {
        return -100;
    }

    g_pExoBase->m_pGuiManager->CreatePanel(0x43, 0);

    if (nParam2 > 0) {
        CGuiTutorialPanel* pPanel = g_pExoBase->m_pGuiManager->GetPanel(0x43);
        pPanel->SetNumericParamA(nParam2);
    }
    if (nParam3 > 0) {
        CGuiTutorialPanel* pPanel = g_pExoBase->m_pGuiManager->GetPanel(0x43);
        pPanel->SetNumericParamB(nParam3);
    }
    if (nParam1 > 0) {
        g_pExoBase->m_pGuiManager->GetTutorial()->SetStringParam(nParam1, CExoStringEx(""));
    }
    if (sTitle.GetLength() > 0) {
        g_pExoBase->m_pGuiManager->GetTutorial()->SetTitle(sTitle);
    }

    return 0;
}
