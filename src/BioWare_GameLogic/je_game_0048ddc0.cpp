// Function: je_game_0048ddc0
// Address:  0x0048ddc0 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:55:17.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048ddc0
/*
 * Notes:
 * Subsystem & Role:
 * Aurora NWScript virtual machine command handler (`CNWVirtualMachineCommands::ExecuteCommandAwardExperience`). Pops a required integer amount and an optional integer flags parameter (when `nParameters > 1`) from the VM stack; if the amount is strictly positive and the player party object is available, forwards `(nAmount, nFlags)` to the party experience award method.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, unused): `CNWVirtualMachineCommands` instance.
 * - `nCommandId` (`[esp+0x10]`, unused).
 * - `nParameters` (`[esp+0x14]` after `sub esp, 0x8; push esi`): number of parameters passed by the script (`ret 0x8`).
 * - `g_pAppManager` (`0x76C924`):
 *   - `+0x9C`: `CVirtualMachine* m_pVirtualMachine` (`StackPopInteger` at `0x6948F0`).
 *   - `+0xA0`: `CGameObjectArray* m_pObjectArray` (`GetPlayerParty` at `0x424700`).
 * - `CPlayerParty`: `AwardExperience(int nAmount, int nFlags)` at `0x4E68A0`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nFlags = 0` and pops `nAmount` from `pVM`. Returns `-100` (`0xFFFFFF9C`) on stack pop failure.
 * 2. If `nParameters > 1`, pops `nFlags` from `pVM`, returning `-100` on failure.
 * 3. If `nAmount > 0`, queries `g_pAppManager->m_pObjectArray->GetPlayerParty()`; if non-null, calls `pParty->AwardExperience(nAmount, nFlags)`.
 * 4. Returns `0` (success).
 * 
 * Compiler Codegen Details:
 * - Declaring `int nAmount; int nFlags = 0;` places `nAmount` at `[esp+0x8]` and `nFlags` at `[esp+0x4]`, matching the exact `sub esp, 0x8` layout and shared `-100` error return block.
 */

class CPlayerParty {
public:
    void AwardExperience(int nAmount, int nFlags);
};

class CGameObjectArray {
public:
    CPlayerParty* GetPlayerParty();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pOutValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandAwardExperience(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandAwardExperience(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nAmount;
    int nFlags = 0;
    if (!pVM->StackPopInteger(&nAmount)) {
        return -100;
    }
    if (nParameters > 1 && !pVM->StackPopInteger(&nFlags)) {
        return -100;
    }
    if (nAmount > 0) {
        CPlayerParty* pParty = g_pAppManager->m_pObjectArray->GetPlayerParty();
        if (pParty != 0) {
            pParty->AwardExperience(nAmount, nFlags);
        }
    }
    return 0;
}
