// Function: je_game_00489230
// Address:  0x00489230 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:30:30.370Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00489230
/*
 * Notes:
 * Subsystem & Role:
 * BioWare_GameLogic.cpp — NWScript virtual machine command handler (`CNWVirtualMachineCommands::ExecuteCommandGetGameValue`) that retrieves one of two integer fields from the active game object depending on the dispatched script command ID and pushes the value onto the NWScript VM stack.
 * 
 * Parameters & Layout:
 * - `this` (ECX, unused): `CNWVirtualMachineCommands` dispatcher instance (`__thiscall`, cleans 8 bytes via `ret 0x8`).
 * - `nCommandId` (`[esp+0x8]`): NWScript command opcode; compared against `0x419` (1049) to select between the two object fields.
 * - `nParameters` (`[esp+0xc]`): Unused parameter count passed by the VM command dispatcher.
 * - `g_pAppManager` (`CAppManager*`): Global application manager containing `m_pVirtualMachine` at `+0x9c` and `m_pServerExoApp` at `+0xa0`.
 * - `CGameObject`: Returned by `CServerExoApp::GetActiveObject()`; exposes `m_nDefaultValue` at `+0x83c` and `m_nAlternateValue` at `+0x958`.
 * 
 * Algorithm & Side Effects:
 * 1. Caches `g_pAppManager->m_pVirtualMachine` in ESI and queries `g_pAppManager->m_pServerExoApp->GetActiveObject()`.
 * 2. Selects `pObj->m_nAlternateValue` (`+0x958`) if `nCommandId == 0x419`, otherwise `pObj->m_nDefaultValue` (`+0x83c`).
 * 3. Pushes the selected integer via `CVirtualMachine::StackPushInteger(nValue)`.
 * 4. Returns `0` on success or `-99` (`0xffffff9d`, VM stack overflow error code) on failure.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 converts the `if (!StackPushInteger(nValue)) return -99; return 0;` branch into a branchless `neg eax / sbb eax, eax / and eax, 0x63 / add eax, 0xffffff9d` sequence, avoiding a second conditional jump.
 */

struct CGameObject {
    unsigned char m_pad00[0x83c];
    int m_nDefaultValue;
    unsigned char m_pad840[0x118];
    int m_nAlternateValue;
};

struct CVirtualMachine {
    int StackPushInteger(int nValue);
};

struct CServerExoApp {
    CGameObject* GetActiveObject();
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetGameValue(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetGameValue(int nCommandId, int nParameters)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CGameObject* pObj = g_pAppManager->m_pServerExoApp->GetActiveObject();
    int nValue;
    if (nCommandId == 0x419) {
        nValue = pObj->m_nAlternateValue;
    } else {
        nValue = pObj->m_nDefaultValue;
    }
    if (!pVM->StackPushInteger(nValue)) {
        return -99;
    }
    return 0;
}
