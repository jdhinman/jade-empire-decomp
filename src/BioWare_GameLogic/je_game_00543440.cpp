// Function: je_game_00543440
// Address:  0x00543440 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:47:53.962Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00543440
/*
 * Notes:
 * Subsystem / Role:
 * Dialog response callback (`CGameDialogHandler::OnDialogResponse`) in the BioWare game logic subsystem (`BioWare_GameLogic.cpp`). Handles a modal confirmation dialog result by triggering a GUI/menu event and resetting the active client application state.
 * 
 * Parameters & Key Struct Offsets:
 * - `nDialogId` (`[esp+0x4]`): unused dialog/context identifier passed by the dialog callback dispatcher.
 * - `nResponseCode` (`[esp+0x8]`): response/button result code; value `2` indicates the confirmed action.
 * - Global `g_pClientExoApp` (`0x0076c924`): singleton pointer to `CClientExoApp`:
 *   - `+0xb4`: `CGuiManager* m_pGuiManager` — GUI/panel manager subsystem handling screen/event IDs (`0x3f` / 63).
 * - Callee-cleaned stack (`ret 0x8`), compatible with either `__thiscall` (unused `this` in `ECX`) or `__stdcall`.
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether `nResponseCode == 2`. If not, returns immediately with no side effects.
 * 2. Loads `g_pClientExoApp->m_pGuiManager` (`[g_pClientExoApp + 0xb4]`) and invokes `HandleGuiEvent(0x3f)`.
 * 3. Reloads `g_pClientExoApp` into `ECX` and tail-calls `CClientExoApp::SetGameState(0, 0)`.
 * 
 * Edge Cases & Codegen Notes:
 * - Because both the caller and the final `__thiscall` callee take 8 bytes of stack arguments (`ret 0x8`), MSVC 7.1 `/O2` performs sibling tail-call optimization: it overwrites `[esp+0x8]` and `[esp+0x4]` in place with `0` and jumps directly to `SetGameState` (`jmp`) without allocating a stack frame.
 */

class CGuiManager {
public:
    void HandleGuiEvent(int nEventId);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager;

    void SetGameState(int nState, int nForce);
};

extern CClientExoApp* g_pClientExoApp;

class CGameDialogHandler {
public:
    void OnDialogResponse(int nDialogId, int nResponseCode);
};

void CGameDialogHandler::OnDialogResponse(int nDialogId, int nResponseCode) {
    if (nResponseCode == 2) {
        g_pClientExoApp->m_pGuiManager->HandleGuiEvent(0x3f);
        g_pClientExoApp->SetGameState(0, 0);
    }
}
