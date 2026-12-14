// Function: je_game_0049bc00
// Address:  0x0049bc00 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:00:49.270Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049bc00
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandResetHudChannels (BioWare_GameLogic.cpp, 0x0049BC00, 43B) is an NWScript virtual machine command handler that clears all 14 channel/flag slots on the global HUD/GUI subsystem manager and returns `0` (success).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CNWVirtualMachineCommands` instance (unused inside the body; `__thiscall` with 2 unused stack parameters `nCommandId`, `nParameters`, `ret 8`).
 * - `g_pAppManager` (`0x0076C924`): global `CAppManager*` singleton.
 *   - `+0xAC`: `CGuiManager* m_pGuiManager`.
 *   - `m_pGuiManager + 0x08`: `CGuiHudManager* m_pHudManager`.
 * 
 * Algorithm & Side Effects:
 * 1. Dereferences `g_pAppManager->m_pGuiManager->m_pHudManager` once before the loop and caches it in `edi`.
 * 2. Loops `i` from `0` to `13` (`0x0E` iterations), invoking `pHudManager->SetChannelEnabled(i, 0)` (0x00448A00, `__thiscall`, `ret 8`) on each slot.
 * 3. Returns `0` (`xor eax, eax`) to signal successful script command completion.
 * 
 * Edge Cases & Codegen:
 * Assumes `g_pAppManager`, `m_pGuiManager`, and `m_pHudManager` are all valid non-null pointers. Compiled with `/O2 /G7` (emitting `add esi, 0x1` instead of `inc esi`), hoisting the pointer chain outside the loop into `edi` and keeping the loop counter in `esi`.
 */

#include "je_common.h"

class CGuiHudManager {
public:
    void SetChannelEnabled(int32_t nChannel, int32_t bEnabled);
};

class CGuiManager {
public:
    uint8_t m_pad00[0x8];
    CGuiHudManager* m_pHudManager;
};

class CAppManager {
public:
    uint8_t m_pad00[0xAC];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandResetHudChannels(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandResetHudChannels(int32_t nCommandId, int32_t nParameters) {
    CGuiHudManager* pHudManager = g_pAppManager->m_pGuiManager->m_pHudManager;
    for (int32_t i = 0; i < 14; ++i) {
        pHudManager->SetChannelEnabled(i, 0);
    }
    return 0;
}
