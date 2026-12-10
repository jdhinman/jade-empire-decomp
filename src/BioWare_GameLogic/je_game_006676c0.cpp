// Function: je_game_006676c0
// Address:  0x006676c0 (261 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:26:29.931Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006676c0
/*
 * Notes:
 * CGamepadInputManager::ReadPlayerActions polls the active controller bound to a player slot and populates an array of 28-byte mapped input action states in the game input subsystem.
 * 
 * Parameters and struct layout:
 * - `this` (`CGamepadInputManager*`):
 *   - `+0x04d0` (`SControllerDevice m_aControllers[4]`): four per-controller device state structs, each 0x33a8 bytes wide, with `int32_t m_bConnected` at internal offset `+0x32f8` (`+0x37c8` from manager base for slot 0).
 *   - `+0xd370` (`int32_t m_aPlayerControllerMap[4]`): maps logical player index to hardware controller slot `[0..3]` (or negative when unbound).
 * - `pActions` (`SInputActionState*`, size `0x1c`): caller-provided output buffer of `nActionCount` action entries whose first dword is `m_nState`. Returned unchanged as the function result.
 * - `pButtonToActionMap` (`const int32_t*`): 44-entry table mapping physical controller button/axis indices (`0..43`) to destination indices in `pActions`, or `-1` if unmapped.
 * - `pButtonModifiers` (`const int32_t*`): parallel 44-entry table providing per-button modifier/flag values passed to `UpdateActionFromButton`.
 * - `nActionCount` (`int32_t`): number of entries in `pActions`.
 * - `nPlayerIndex` (`int32_t`): logical player slot index.
 * 
 * Algorithm and side effects:
 * A function-local static flag `s_bFirstPoll` (`0x769d74`, initialized to `1`) ensures the entire `pActions` array is zero-filled via `memset` on the very first call, then clears the flag to `0`. On all subsequent calls, only `pActions[i].m_nState` is reset to `0` across `[0..nActionCount)`. If `m_aPlayerControllerMap[nPlayerIndex]` is within `[0, 4)` and the corresponding controller's `m_bConnected` flag is nonzero, the method polls that controller via `PollDevice(slot, 0)` (`0x6678e0`) and iterates over all 44 hardware inputs; for each entry with `pButtonToActionMap[nBtn] != -1`, it calls `UpdateActionFromButton(&pActions[nAction], slot, nBtn, pButtonModifiers[nBtn])` (`0x666aa0`).
 * 
 * Compiler codegen notes:
 * Caching `int32_t nAction = pButtonToActionMap[nBtn]` inside the nested `if` block matches MSVC 7.1 `/O2` register allocation exactly: `ebp` is shrink-wrapped inside the connected-controller branch, `pButtonModifiers` is chosen as the primary loop pointer `esi` with `ebp = pButtonToActionMap - pButtonModifiers`, and `pActions` remains live in `edx` for the fast unconnected return path while `memset` preserves its byte count in `esi`.
 */

#include "je_common.h"
#include <string.h>

struct SInputActionState {
    int32_t m_nState;
    uint32_t m_aReserved[6];
};

struct SControllerDevice {
    uint8_t m_pad0000[0x32f8];
    int32_t m_bConnected;
    uint8_t m_pad32fc[0xac];

    void PollDevice(int32_t nControllerIndex, int32_t nFlags);
};

struct CGamepadInputManager {
    uint8_t m_pad0000[0x4d0];
    SControllerDevice m_aControllers[4];
    int32_t m_aPlayerControllerMap[4];

    void UpdateActionFromButton(SInputActionState* pAction, int32_t nControllerIndex, int32_t nButtonIndex, int32_t nModifier);
    SInputActionState* ReadPlayerActions(SInputActionState* pActions, const int32_t* pButtonToActionMap, const int32_t* pButtonModifiers, int32_t nActionCount, int32_t nPlayerIndex);
};

SInputActionState* CGamepadInputManager::ReadPlayerActions(
    SInputActionState* pActions,
    const int32_t* pButtonToActionMap,
    const int32_t* pButtonModifiers,
    int32_t nActionCount,
    int32_t nPlayerIndex)
{
    static int32_t s_bFirstPoll = 1;
    if (s_bFirstPoll) {
        memset(pActions, 0, nActionCount * sizeof(SInputActionState));
        s_bFirstPoll = 0;
    } else {
        for (int32_t i = 0; i < nActionCount; ++i) {
            pActions[i].m_nState = 0;
        }
    }

    if (m_aPlayerControllerMap[nPlayerIndex] >= 0 &&
        m_aPlayerControllerMap[nPlayerIndex] < 4 &&
        m_aControllers[m_aPlayerControllerMap[nPlayerIndex]].m_bConnected)
    {
        m_aControllers[m_aPlayerControllerMap[nPlayerIndex]].PollDevice(m_aPlayerControllerMap[nPlayerIndex], 0);
        for (int32_t nBtn = 0; nBtn < 44; ++nBtn) {
            int32_t nAction = pButtonToActionMap[nBtn];
            if (nAction != -1) {
                UpdateActionFromButton(
                    &pActions[nAction],
                    m_aPlayerControllerMap[nPlayerIndex],
                    nBtn,
                    pButtonModifiers[nBtn]);
            }
        }
    }

    return pActions;
}
