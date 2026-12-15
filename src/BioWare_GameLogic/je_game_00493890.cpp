// Function: je_game_00493890
// Address:  0x00493890 (344 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:54:57.072Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00493890
/*
 * Notes:
 * CSWVirtualMachineCommands::ExecuteCommandSetGuiPanelState is an NWScript virtual machine command handler that enables or disables GUI panel 0x27 (39) and assigns its associated resource reference.
 * 
 * Parameters & Key Offsets:
 * - nCommandId ([esp+4]): NWScript command ID (unused inside the body).
 * - nParameters ([esp+8]): number of script arguments pushed on the VM stack (1 or 2).
 * - g_pAppManager->m_pVirtualMachine (+0x9c): CVirtualMachine instance used to pop script parameters.
 * - g_pAppManager->m_pGuiManager (+0xb4): CGuiManager used to look up panel 0x27 via GetPanel(0x27).
 * - CGuiPanel::m_nState (+0x1908): panel state integer (set to 3 when enabled, 1 when disabled).
 * - CGuiPanel::m_cResRef (+0x1928): 16-byte CResRef target resource name.
 * 
 * Behavior & Side Effects:
 * 1. Pops an integer flag nEnable via StackPopInteger(&nEnable); returns -100 (0xffffff9c) on failure.
 * 2. If nParameters > 1, pops an optional string sResRef via StackPopString(&sResRef); returns -100 on failure.
 * 3. Checks whether GetPanel(0x27) is non-null. If present and nEnable is non-zero, sets m_nState = 3 and assigns m_cResRef = sResRef via an inline setter. Otherwise resets sResRef = "", sets m_nState = 1, and assigns m_cResRef = sResRef.
 * 4. Destroys sResRef and returns 0.
 * 
 * Compiler Codegen Notes:
 * - CExoString is 12 bytes in Jade Empire (m_sString, m_nBufferLength, m_nExtra), making the local frame 4 + 12 + 16 (by-value CResRef sret temporary) = 0x20 bytes with an SEH unwind state for ~CExoString().
 * - Calling an inline CGuiPanel::SetResRef(sResRef) forces GetPanel(0x27) to evaluate before pushing the arguments to CResRef::operator=(const CExoString&), and MSVC tail-merges the final operator= call across both branches.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nExtra;

    CExoString();
    ~CExoString();
    CExoString& operator=(const char* sText);
};

class CResRef {
public:
    char m_resRef[16];

    CResRef operator=(const CExoString& sResRef);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pInteger);
    int StackPopString(CExoString* pString);
};

class CGuiPanel {
public:
    unsigned char m_pad00[0x1908];
    int m_nState;
    unsigned char m_pad190C[0x1c];
    CResRef m_cResRef;

    void SetResRef(const CExoString& sResRef) {
        m_cResRef = sResRef;
    }
};

class CGuiManager {
public:
    CGuiPanel* GetPanel(int nPanelId);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    unsigned char m_padA0[0x14];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

class CSWVirtualMachineCommands {
public:
    int ExecuteCommandSetGuiPanelState(int nCommandId, int nParameters);
};

int CSWVirtualMachineCommands::ExecuteCommandSetGuiPanelState(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nEnable;
    CExoString sResRef;

    if (!pVM->StackPopInteger(&nEnable)) {
        return -100;
    }

    if (nParameters > 1 && !pVM->StackPopString(&sResRef)) {
        return -100;
    }

    if (g_pAppManager->m_pGuiManager->GetPanel(0x27) != 0) {
        if (nEnable) {
            g_pAppManager->m_pGuiManager->GetPanel(0x27)->m_nState = 3;
            g_pAppManager->m_pGuiManager->GetPanel(0x27)->SetResRef(sResRef);
        } else {
            sResRef = "";
            g_pAppManager->m_pGuiManager->GetPanel(0x27)->m_nState = 1;
            g_pAppManager->m_pGuiManager->GetPanel(0x27)->SetResRef(sResRef);
        }
    }

    return 0;
}
