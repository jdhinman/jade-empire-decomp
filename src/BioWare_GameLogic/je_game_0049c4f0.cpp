// Function: je_game_0049c4f0
// Address:  0x0049c4f0 (325 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:14:16.268Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049c4f0
/*
 * Notes:
 * Implements CNWVirtualMachineCommands::ExecuteCommandShowGuiNotice (NWScript command handler that configures and displays GUI panel 0x2C with a notice icon/state and message string).
 * 
 * Parameters & Layout:
 * - __thiscall on CNWVirtualMachineCommands taking (int nCommandId, int nParameters) with callee stack cleanup (ret 0x8); neither parameter is read directly.
 * - Reads CVirtualMachine* from g_pExoBase at +0x9C and CGuiManager* from g_pExoBase at +0xB4.
 * - Uses a 12-byte CExoStringEx local (m_sString +0x00, m_nBufferLength +0x04, m_nMemoryPool +0x08) with EH unwind state (sub esp, 0x14; 4-byte nNoticeType, 4-byte copy-arg temp, 12-byte sMessage).
 * 
 * Algorithm & Side Effects:
 * - Pops int nNoticeType (StackPopInteger) and CExoStringEx sMessage (StackPopString) from the VM stack; if either pop fails, destroys sMessage and returns -100 (stack underflow).
 * - Ensures GUI panel 0x2C exists via CGuiManager::GetPanel(0x2C) / CreatePanel(0x2C, 0), then fetches the panel pointer.
 * - Maps nNoticeType 0..8 via a dense 9-entry jump table to panel state IDs (0x23, 0x13, 0x1B, 0x53, 0x37, 0x31, 0x04, 0x03, 0x08) passed to CGuiPanel::SetPanelState; out-of-range values skip SetPanelState.
 * - Passes sMessage by value (copy-constructed on stack) to CGuiPanel::SetPanelText, calls SetPanelVisible(1), destroys sMessage, and returns 0.
 * 
 * Compiler Notes:
 * - Separate early-return if statements keep the -100 error epilogue inline right after StackPopString instead of sinking it to the tail.
 */

#include "je_common.h"

class CExoStringEx : public CExoString {
public:
    int m_nMemoryPool;

    CExoStringEx();
    CExoStringEx(const CExoStringEx& other);
    ~CExoStringEx();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pnValue);
    int StackPopString(CExoStringEx* psValue);
};

class CGuiPanel {
public:
    void SetPanelState(int nState);
    void SetPanelText(CExoStringEx sText);
    void SetPanelVisible(int bVisible);
};

class CGuiManager {
public:
    CGuiPanel* GetPanel(int nPanelId);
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
    int ExecuteCommandShowGuiNotice(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandShowGuiNotice(int nCommandId, int nParameters) {
    int nNoticeType = 0;
    CExoStringEx sMessage;

    CVirtualMachine* pVM = g_pExoBase->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nNoticeType)) {
        return -100;
    }
    if (!pVM->StackPopString(&sMessage)) {
        return -100;
    }

    if (!g_pExoBase->m_pGuiManager->GetPanel(0x2C)) {
        g_pExoBase->m_pGuiManager->CreatePanel(0x2C, 0);
    }

    CGuiPanel* pPanel = g_pExoBase->m_pGuiManager->GetPanel(0x2C);
    switch (nNoticeType) {
    case 0:
        pPanel->SetPanelState(0x23);
        break;
    case 1:
        pPanel->SetPanelState(0x13);
        break;
    case 2:
        pPanel->SetPanelState(0x1B);
        break;
    case 3:
        pPanel->SetPanelState(0x53);
        break;
    case 4:
        pPanel->SetPanelState(0x37);
        break;
    case 5:
        pPanel->SetPanelState(0x31);
        break;
    case 6:
        pPanel->SetPanelState(0x04);
        break;
    case 7:
        pPanel->SetPanelState(0x03);
        break;
    case 8:
        pPanel->SetPanelState(0x08);
        break;
    }

    pPanel->SetPanelText(sMessage);
    pPanel->SetPanelVisible(1);
    return 0;
}
