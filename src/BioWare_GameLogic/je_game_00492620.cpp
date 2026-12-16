// Function: je_game_00492620
// Address:  0x00492620 (189 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:53:54.428Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00492620
/*
 * Notes:
 * Executes the NWScript virtual machine dice-roll commands (`d2`, `d3`, `d4`, `d6`, `d8`, `d10`, `d12`, `d20`, `d100`) on `CVirtualMachineCommands`.
 * 
 * Parameters:
 * - `nCommandId` (`int`): NWScript command ID selecting the die face count:
 *   - `95` -> `d2`, `96` -> `d3`, `97` -> `d4`, `98` -> `d6`, `99` -> `d8`, `100` -> `d10`, `101` -> `d12`, `102` -> `d20`, `103` -> `d100`; any other value defaults to `1` side.
 * - `nNumParams` (`int`): Script parameter count (unused directly; always pops one integer).
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves the active `CVirtualMachine*` from `g_pAppManager->m_pVirtualMachine` (`+0x9c`).
 * 2. Maps `nCommandId` via a dense 9-entry jump table (`[95..103]`) to `nSides`.
 * 3. Pops the dice count `nNumDice` from the VM stack via `StackPopInteger(&nNumDice)`; returns `-100` (`VM_ERROR_STACK_UNDERFLOW`) on failure.
 * 4. Clamps `nNumDice` to at least `1` (`if (nNumDice <= 1) nNumDice = 1;`).
 * 5. Calls `g_pRules->RollDice(nNumDice, nSides)` and pushes the resulting sum back onto the VM stack via `StackPushInteger(nRoll)`.
 * 6. Returns `0` (`VM_SUCCESS`) if the push succeeded, or `-99` (`VM_ERROR_STACK_OVERFLOW`) if it failed, compiled branchlessly via `neg; sbb; and 0x63; add -99`.
 */

struct CVirtualMachine {
    int StackPopInteger(int* pValue);
    int StackPushInteger(int nValue);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

struct CRules {
    int RollDice(int nNumDice, int nNumSides);
};

extern CAppManager* g_pAppManager;
extern CRules* g_pRules;

struct CVirtualMachineCommands {
    int ExecuteCommandRollDice(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteCommandRollDice(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nNumDice = 1;
    int nSides = 1;

    switch (nCommandId) {
    case 95:
        nSides = 2;
        break;
    case 96:
        nSides = 3;
        break;
    case 97:
        nSides = 4;
        break;
    case 98:
        nSides = 6;
        break;
    case 99:
        nSides = 8;
        break;
    case 100:
        nSides = 10;
        break;
    case 101:
        nSides = 12;
        break;
    case 102:
        nSides = 20;
        break;
    case 103:
        nSides = 100;
        break;
    }

    if (!pVM->StackPopInteger(&nNumDice)) {
        return -100;
    }

    if (nNumDice <= 1) {
        nNumDice = 1;
    }

    int nRoll = g_pRules->RollDice(nNumDice, nSides);
    return pVM->StackPushInteger(nRoll) ? 0 : -99;
}
