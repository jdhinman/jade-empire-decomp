// Function: je_game_0048f4a0
// Address:  0x0048f4a0 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:46:09.131Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048f4a0
/*
 * Notes:
 * BioWare Aurora Engine NWScript command handler `CScriptCommandHandler::ExecuteResetMinigameCmd(int nCommandId, int nNumParams)` (20 bytes, `__thiscall`, `ret 0x8`).
 * 
 * Role & Subsystem:
 * Zero-parameter NWScript virtual machine command handler that forwards directly to the minigame/subsystem manager stored at `g_pAppManager+0xB0` (`0x006800F0`).
 * 
 * Parameters & Key Struct Offsets:
 * - `nCommandId`, `nNumParams`: Standard NWScript command dispatch arguments (unused by the handler body).
 * - `g_pAppManager` (`0x0076C924`): Global application manager singleton.
 *   - `+0xB0`: `CMinigameManager* m_pMinigameManager` — subsystem manager pointer; invokes member function at `0x006800F0`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `g_pAppManager->m_pMinigameManager` into `ecx`.
 * 2. Calls `CMinigameManager::ResetMinigameState()` (`0x006800F0`).
 * 3. Clears `eax` to return `0` (`VM_SUCCESS`) and cleans 8 bytes of stack arguments (`ret 0x8`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits a frameless 5-instruction wrapper (`mov eax, [g_pAppManager]; mov ecx, [eax+0xb0]; call; xor eax, eax; ret 8`).
 */

class CMinigameManager { public: void ResetMinigameState(); };
class CAppManager { public: unsigned char m_pad00[0xB0]; CMinigameManager* m_pMinigameManager; };
extern CAppManager* g_pAppManager;
class CScriptCommandHandler { public: int ExecuteResetMinigameCmd(int nCommandId, int nNumParams); };
int CScriptCommandHandler::ExecuteResetMinigameCmd(int nCommandId, int nNumParams)
{
    g_pAppManager->m_pMinigameManager->ResetMinigameState();
    return 0;
}
