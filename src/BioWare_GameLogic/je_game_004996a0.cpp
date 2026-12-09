// Function: je_game_004996a0
// Address:  0x004996a0 (192 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:00:54.463Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004996a0
/*
 * Notes:
 * Function: CNWVirtualMachineCommands::ExecuteCommandSetCameraBlendParam(int nCommandId, int nParameters)
 * Subsystem: NWScript Virtual Machine / Camera Control Commands
 * 
 * Role: Implements an NWScript VM camera parameter command that pops two floats, one mandatory integer flag, and an optional fourth integer flag (when nParameters == 4) from the script stack, then invokes the active camera controller's blend parameter setter with an extra constant 0 argument.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CNWVirtualMachineCommands.
 * - nCommandId (int): VM command identifier.
 * - nParameters (int): Number of script arguments passed (3 or 4).
 * - Global g_pGameApp (0x0076c924):
 *   - +0x9c: CVirtualMachine* m_pVirtualMachine (StackPopFloat at 0x00694970, StackPopInteger at 0x006948f0).
 *   - +0xa0: CClientExoApp* m_pClientApp (unsigned int m_nCameraCount at +0x1ec, GetActiveCamera() at 0x004248e0).
 * - CCameraController::SetCameraBlendParam(float, float, int, int, int) at 0x0041a9c0.
 * 
 * Algorithm & Side Effects:
 * 1. Leaves fValue and fDuration uninitialized, zeroes nFlagA and nFlagB, and caches pVM.
 * 2. Pops fValue, fDuration, and nFlagA; returns -100 (0xffffff9c) on any failure.
 * 3. If nParameters == 4, pops nFlagB; returns -100 on failure.
 * 4. If g_pGameApp->m_pClientApp->m_nCameraCount > 0, calls GetActiveCamera()->SetCameraBlendParam(fValue, fDuration, nFlagA != 0, 0, nFlagB != 0).
 * 5. Returns 0 on success.
 * 
 * Compiler Notes:
 * Passing nFlagA != 0 and nFlagB != 0 to int parameters emits xor/cmp/setne pairs without branch control flow, and the combined || pop check shares the single tail return -100 block.
 */

struct CCameraController {
    void SetCameraBlendParam(float fValue, float fDuration, int bFlagA, int nReserved, int bFlagB);
};

struct CClientExoApp {
    unsigned char m_pad000[0x1ec];
    unsigned int m_nCameraCount;

    CCameraController* GetActiveCamera();
};

struct CVirtualMachine {
    int StackPopInteger(int* pOut);
    int StackPopFloat(float* pOut);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientApp;
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetCameraBlendParam(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetCameraBlendParam(int nCommandId, int nParameters) {
    float fValue;
    float fDuration;
    int nFlagA = 0;
    int nFlagB = 0;
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;

    if (!pVM->StackPopFloat(&fValue) ||
        !pVM->StackPopFloat(&fDuration) ||
        !pVM->StackPopInteger(&nFlagA)) {
        return -100;
    }

    if (nParameters == 4 && !pVM->StackPopInteger(&nFlagB)) {
        return -100;
    }

    CClientExoApp* pClient = g_pGameApp->m_pClientApp;
    if (pClient->m_nCameraCount > 0) {
        pClient->GetActiveCamera()->SetCameraBlendParam(fValue, fDuration, nFlagA != 0, 0, nFlagB != 0);
    }

    return 0;
}
