// Function: je_game_004994b0
// Address:  0x004994b0 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:00:43.210Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004994b0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetPartyTarget implements a dual NWScript virtual machine command handler that queries either the primary or secondary party target object identifier when the active party is non-empty and pushes the resulting CObjectId onto the VM stack.
 * 
 * Parameters: int nCommandId (0x162 selects GetPrimaryTarget, any other value selects GetSecondaryTarget) and int nNumParams (standard 8-byte __thiscall script command signature returning with ret 8).
 * 
 * Key globals and fields: g_pAppManager->m_pVirtualMachine (+0x9C) provides StackPushObject(CObjectId), g_pAppManager->m_pClientExoApp (+0xA0) exposes m_nPartyCount (+0x1EC, unsigned int) and GetPartyController(), and g_oidInvalid holds the sentinel invalid object ID (0xFFFFFFFF).
 * 
 * Algorithm: Defaults oidResult to g_oidInvalid. If m_nPartyCount > 0 (unsigned jbe check), dispatches on nCommandId == 0x162 to call GetPartyController()->GetPrimaryTarget() or GetSecondaryTarget(). Pushes oidResult via StackPushObject and returns 0 on success or -99 (0xFFFFFF9D) on stack overflow.
 * 
 * Compiler codegen details: Giving CObjectId a user-defined copy constructor reproduces MSVC 7.1's hidden sret pointer return convention, reusing the dead nCommandId parameter slot ([esp+0x8]) for the temporary return object and lowering the push return check to branchless neg/sbb/and 0x63/add -99.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId() {}
};

extern unsigned int g_oidInvalid;

class CVirtualMachine {
public:
    int StackPushObject(unsigned int oid);
};

class CPartyController {
public:
    CObjectId GetPrimaryTarget();
    CObjectId GetSecondaryTarget();
};

class CClientExoApp {
public:
    int m_nPad0[123];
    unsigned int m_nPartyCount;

    bool HasParty() { return m_nPartyCount > 0; }
    CPartyController* GetPartyController();
};

class CAppManager {
public:
    int m_nPad0[39];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientExoApp;

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetPartyTarget(int nCommandId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandGetPartyTarget(int nCommandId, int nNumParams) {
    unsigned int oidResult = g_oidInvalid;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (g_pAppManager->GetClientExoApp()->HasParty()) {
        if (nCommandId == 0x162) {
            oidResult = g_pAppManager->GetClientExoApp()->GetPartyController()->GetPrimaryTarget().m_nId;
        } else {
            oidResult = g_pAppManager->GetClientExoApp()->GetPartyController()->GetSecondaryTarget().m_nId;
        }
    }
    return pVM->StackPushObject(oidResult) ? 0 : -99;
}
