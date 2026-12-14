// Function: je_game_00482db0
// Address:  0x00482db0 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:02:01.429Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482db0
/*
 * Notes:
 * NWScript virtual machine command handler (CNWVirtualMachineCommands::ExecuteCommandGetActiveState) in the BioWare Aurora Engine game logic subsystem (BioWare_GameLogic). Pushes a boolean integer (1 if the signed counter at CGameState+0x1f4 is positive, 0 otherwise) onto the NWScript VM stack and returns the standard VM status code.
 * 
 * Parameters & Layout:
 * Uses __thiscall (this in ECX unused; 2 stack arguments nCommandId and nParameters cleaned via ret 0x8; returns int32_t VM status code in EAX):
 * - g_pClientExoApp (0x0076c924): global client application pointer.
 *   - +0x9c: CVirtualMachine* m_pVirtualMachine.
 *   - +0xa0: CGameState* m_pGameState, containing int32_t m_nActiveCount at +0x1f4.
 * - Callee 0x00694940: CVirtualMachine::StackPushInteger(int nValue), returning non-zero on success and 0 on stack overflow/failure.
 * 
 * Algorithm & Codegen:
 * Caches m_pVirtualMachine into ECX first, then reads m_pGameState into EAX and evaluates (m_nActiveCount > 0) into EDX via xor edx, edx / cmp [eax+0x1f4], edx / setg dl. Copies EDX into EAX for the local int argument, pushes it to StackPushInteger, and converts the boolean return into 0 (VM_NO_ERROR) or -99 (0xffffff9d, VM stack error) branchlessly via neg eax / sbb eax, eax / and eax, 0x63 / add eax, -99.
 */

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

struct CGameState {
    uint8_t m_pad00[0x1f4];
    int32_t m_nActiveCount; // 0x1f4
};

struct CClientExoApp {
    uint8_t          m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // 0x9c
    CGameState*      m_pGameState;      // 0xa0
};

extern CClientExoApp* g_pClientExoApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetActiveState(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetActiveState(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;
    CVirtualMachine* pVM = g_pClientExoApp->m_pVirtualMachine;
    int bActive = g_pClientExoApp->m_pGameState->m_nActiveCount > 0;
    return pVM->StackPushInteger(bActive) ? 0 : -99;
}
