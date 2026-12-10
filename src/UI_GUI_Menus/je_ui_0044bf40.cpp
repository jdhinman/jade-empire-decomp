// Function: je_ui_0044bf40
// Address:  0x0044bf40 (265 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:06:45.739Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0044bf40
/*
 * Notes:
 * CCombatController::ProcessCombatInput (VA 0x0044bf40, 265 bytes) evaluates a player or AI combat input packet (__thiscall), selects the resulting combat move, dispatches execution, and emits follow-up combat events when an active combat state is configured.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, preserved in `ebx`): `CCombatController*`:
 *   - `+0x48`: `CCombatState* m_pCombatState` (`+0x28`: `int32_t m_nMode`, `+0x2c`: `int32_t m_bIsActive`)
 * - `pInput` (`[esp+0x4]`, stored in `esi`): `SCombatInput*`:
 *   - `+0x00`: `uint32_t m_nFlags` (input button/action bitmask; masked with `0x1111` to classify `0x10` vs `0x1000` special cases)
 *   - `+0x04`: `uint32_t m_nSubType` (secondary move selector saved to stack across `CheckState`)
 *   - `+0x08`: `uint32_t m_nExtra` (additional move parameter forwarded to `SelectCombatMove`)
 * - `pCreature` (`[esp+0x8]`, stored in `edi`): `CNWSCreature*`:
 *   - `+0x384`: `uint16_t m_wSpecialMove` (default special move ID used when state `0x11` is active with flag `0x10`, or when `(m_nFlags & 0x1111) == 0x10`)
 * 
 * Algorithm & Side Effects:
 * 1. If `pInput->m_nFlags == 0`, returns `0xc8` (200, no-input status).
 * 2. Otherwise resolves the combat action into `(nResult, nAnimId)`:
 *    - If `pCreature->CheckState(0x11)` (0x004b81f0) and `(m_nFlags & 0x10)`, or `(m_nFlags & 0x1111) == 0x10`, selects `m_wSpecialMove` with `nResult = 0`.
 *    - If `(m_nFlags & 0x1111) == 0x1000`, sets `nResult = 1`.
 *    - Otherwise calls `SelectCombatMove(nFlags, nSubType, m_nExtra, 1, &nOutMoveId, pCreature)` (0x0044ae80) and copies `nOutMoveId` when `nResult == 0`.
 * 3. When `nResult == 0`, calls `ExecuteCombatMove(nAnimId, pCreature, 0)` (0x0044b790), and if `m_pCombatState->m_bIsActive && m_pCombatState->m_nMode != -1`, calls `SendCombatEvent` (0x0044b7e0) with `0x41b` (mode 2) or `0x429` (other modes).
 * 4. When `nResult == 1`, calls `pCreature->ClearCombatFlag()` (0x004c2a60). Returns `nResult`.
 * 
 * Compiler Codegen Notes:
 * - Declaring `nSubType` before `nOutMoveId` makes MSVC 7.1 overlay `nSubType` onto the dead `pInput` stack parameter slot (`+0x8`) while allocating `nOutMoveId` at `-0x4` (`push ecx`).
 * - Separating `nAnimId` from address-taken `nOutMoveId` and loading `nAnimId = nOutMoveId` under `if (nResult == 0)` avoids dead stores in the special-move branches and matches jump-threading across all 107 instructions.
 */

#include "je_common.h"

struct SCombatInput {
    uint32_t m_nFlags;
    uint32_t m_nSubType;
    uint32_t m_nExtra;
};

struct CNWSCreature {
    uint8_t m_pad00[0x384];
    uint16_t m_wSpecialMove;

    int32_t CheckState(int32_t nStateId);
    void ClearCombatFlag();
};

struct CCombatState {
    uint8_t m_pad00[0x28];
    int32_t m_nMode;
    int32_t m_bIsActive;
};

struct CCombatController {
    uint8_t m_pad00[0x48];
    CCombatState* m_pCombatState;

    int32_t SelectCombatMove(uint32_t nFlags, uint32_t nSubType, uint32_t nExtra, int32_t bFlag, int32_t* pOutMoveId, CNWSCreature* pCreature);
    void ExecuteCombatMove(int32_t nMoveId, CNWSCreature* pCreature, int32_t nParam);
    void SendCombatEvent(int32_t nEventId);
    int32_t ProcessCombatInput(SCombatInput* pInput, CNWSCreature* pCreature);
};

int32_t CCombatController::ProcessCombatInput(SCombatInput* pInput, CNWSCreature* pCreature) {
    uint32_t nSubType;
    int32_t nOutMoveId = 0;
    uint32_t nFlags = pInput->m_nFlags;
    if (nFlags) {
        nSubType = pInput->m_nSubType;
        int32_t nResult;
        int32_t nAnimId;

        if (pCreature->CheckState(0x11) && (pInput->m_nFlags & 0x10)) {
            nAnimId = pCreature->m_wSpecialMove;
            nResult = 0;
        } else if ((pInput->m_nFlags & 0x1111) == 0x10) {
            nAnimId = pCreature->m_wSpecialMove;
            nResult = 0;
        } else if ((pInput->m_nFlags & 0x1111) == 0x1000) {
            nResult = 1;
        } else {
            nResult = SelectCombatMove(nFlags, nSubType, pInput->m_nExtra, 1, &nOutMoveId, pCreature);
            if (nResult == 0) {
                nAnimId = nOutMoveId;
            }
        }

        if (nResult == 0) {
            ExecuteCombatMove(nAnimId, pCreature, 0);
            if (m_pCombatState->m_bIsActive) {
                if (m_pCombatState->m_nMode != -1) {
                    if (m_pCombatState->m_nMode == 2) {
                        SendCombatEvent(0x41b);
                    } else {
                        SendCombatEvent(0x429);
                    }
                }
            }
        } else if (nResult == 1) {
            pCreature->ClearCombatFlag();
        }
        return nResult;
    }
    return 0xc8;
}
