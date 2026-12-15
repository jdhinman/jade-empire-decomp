// Function: je_game_00496990
// Address:  0x00496990 (315 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:04:20.047Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00496990
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandShowGuiPanel(int nCommandId, int nParameters) is an NWScript virtual machine command handler in BioWare_GameLogic.cpp that pops two integer arguments from the script stack and displays GUI panel 0x42 (66) with a 20-byte message payload.
 * 
 * Key structures and offsets:
 * - CServerExoAppInternal (global g_pServerExoApp): +0x9C CVirtualMachine* m_pVirtualMachine, +0xB4 CGuiManager* m_pGuiManager (accessed via inline getter GetGuiManager()).
 * - CGuiPanelMessage (20 bytes on stack): +0x00 CExoString m_sText (12 bytes), +0x0C int m_nEntryId (default -1), +0x10 int m_nActive (default 1).
 * 
 * Algorithm and side effects:
 * 1. Constructs a local CGuiPanelMessage under an MSVC SEH frame (guarding CExoString::~CExoString) and pops two integers (nEntryId and nCloseExisting) via CVirtualMachine::StackPopInteger. If either pop fails, destroys the local message string and returns -100 (VM stack underflow error).
 * 2. If nCloseExisting != 0, closes any existing panel 0x42 via CGuiManager::ClosePanel(0x42).
 * 3. Assigns msg.m_nEntryId = nEntryId and clears msg.m_sText = "" via CExoString::operator=(const char*).
 * 4. Queries CGuiManager::GetPanel(0x42). If no panel instance is currently open, opens panel 0x42 with flag 0 via CGuiManager::OpenPanel(0x42, 0) and passes the message struct to CGuiPanel::SetMessage(msg).
 * 5. Destroys the local CGuiPanelMessage and returns 0.
 * 
 * Codegen notes:
 * - Accessing m_pGuiManager through the inline getter GetGuiManager() causes MSVC 7.1 (/O2 /EHsc) to evaluate the receiver pointer into ecx before pushing call arguments, matching both the immediate push 0x0 on OpenPanel and the chained GetPanel(0x42)->SetMessage(msg) stack order.
 */

#include <stddef.h>

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nStringLength;

    CExoString();
    ~CExoString();
    CExoString& operator=(const char* sText);
};

struct CGuiPanelMessage {
    CExoString m_sText;
    int m_nEntryId;
    int m_nActive;

    CGuiPanelMessage() : m_nEntryId(-1), m_nActive(1) {}
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
};

class CGuiPanel {
public:
    void SetMessage(const CGuiPanelMessage& msg);
};

class CGuiManager {
public:
    void ClosePanel(int nPanelId);
    CGuiPanel* GetPanel(int nPanelId);
    void OpenPanel(int nPanelId, int nFlag);
};

class CServerExoAppInternal {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    unsigned char m_padA0[0x14];
    CGuiManager* m_pGuiManager;

    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CServerExoAppInternal* g_pServerExoApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandShowGuiPanel(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandShowGuiPanel(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pServerExoApp->m_pVirtualMachine;
    int nEntryId;
    int nCloseExisting = 0;
    CGuiPanelMessage msg;

    if (!pVM->StackPopInteger(&nEntryId) || !pVM->StackPopInteger(&nCloseExisting)) {
        return -100;
    }

    if (nCloseExisting != 0) {
        g_pServerExoApp->GetGuiManager()->ClosePanel(0x42);
    }

    msg.m_nEntryId = nEntryId;
    msg.m_sText = "";

    if (g_pServerExoApp->GetGuiManager()->GetPanel(0x42) == NULL) {
        g_pServerExoApp->GetGuiManager()->OpenPanel(0x42, 0);
        g_pServerExoApp->GetGuiManager()->GetPanel(0x42)->SetMessage(msg);
    }

    return 0;
}
