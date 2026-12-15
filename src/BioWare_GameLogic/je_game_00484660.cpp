// Function: je_game_00484660
// Address:  0x00484660 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:13:17.517Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484660
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetActiveFollowerState(int nCommandId, int nParameters) is an NWScript virtual machine command handler in BioWare_GameLogic.cpp that queries the active slot's state byte from the follower/party subsystem and pushes it as a signed integer onto the script VM stack.
 * 
 * Parameters & Layout:
 * - this (ECX): CNWVirtualMachineCommands instance (unused in this handler).
 * - nCommandId ([esp+0x4]), nParameters ([esp+0x8]): Standard NWScript command handler arguments, cleaned via ret 0x8.
 * - Global g_pAppManager: Application manager singleton with CNWVirtualMachine* m_pVirtualMachine at +0x9C and CServerExoApp* m_pServerExoApp at +0xA0.
 * - CFollowerManager (returned by m_pServerExoApp->GetFollowerManager()):
 *   - +0xA88: Array of 0x8C-byte CFollowerSlot records, each beginning with unsigned char m_nState at +0x00.
 *   - +0x1144: unsigned char m_nActiveSlot (0xFF indicates no active slot).
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves the VM pointer and fetches the active CFollowerManager instance from CServerExoApp.
 * 2. Reads m_nActiveSlot; if it is not 0xFF, indexes m_aSlots[m_nActiveSlot].m_nState (offset +0xA88 + index * 0x8C); otherwise defaults the raw byte to 0.
 * 3. Zero-extends the byte to int and remaps sentinel 0xFF to -1.
 * 4. Pushes the resulting integer onto the VM stack via StackPushInteger(nResult) and returns 0 on success or -99 (0xFFFFFF9D, VM stack overflow error) on failure.
 * 
 * Edge Cases & Codegen:
 * Assumes g_pAppManager and GetFollowerManager() return non-null pointers. Under MSVC 7.1 /O2 /Oy, the 0x8C-byte element stride is strength-reduced to (((idx * 8) - idx) * 5) * 4, and the conditional return ternary is compiled branchlessly as neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xFFFFFF9D.
 */

class CNWVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

struct CFollowerSlot {
    unsigned char m_nState;
    unsigned char m_pad01[0x8B];
};

class CFollowerManager {
public:
    unsigned char m_pad00[0xA88];
    CFollowerSlot m_aSlots[12];
    unsigned char m_pad1118[0x2C];
    unsigned char m_nActiveSlot;
};

class CServerExoApp {
public:
    CFollowerManager* GetFollowerManager();
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CNWVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetActiveFollowerState(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetActiveFollowerState(int nCommandId, int nParameters)
{
    CNWVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CFollowerManager* pManager = g_pAppManager->m_pServerExoApp->GetFollowerManager();

    unsigned char nActiveSlot = pManager->m_nActiveSlot;
    unsigned char nRawState = (nActiveSlot != 0xFF) ? pManager->m_aSlots[nActiveSlot].m_nState : 0;

    int nResult = nRawState;
    if (nResult == 0xFF) {
        nResult = -1;
    }

    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
