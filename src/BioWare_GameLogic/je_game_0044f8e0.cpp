// Function: je_game_0044f8e0
// Address:  0x0044f8e0 (278 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:42:42.898Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044f8e0
/*
 * Notes:
 * CConversation::ShowConversationPanels (VA 0x0044f8e0, 278 bytes) prepares and displays the GUI conversation panels (`0x16` and `0x17`, from `.\cconversation.cpp`) during dialogue playback (__thiscall, `ret 0x10`), resetting input/camera state, asserting panel availability, hiding/marking panel `0x16`, and initiating dialogue on panel `0x17`.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, preserved in `esi`): `CConversation*`:
 *   - `+0x34`: `uint32_t m_nParam34` (7th argument forwarded to `BeginDialogue`)
 *   - `+0x38`: `uint32_t m_nParam38` (6th argument forwarded to `BeginDialogue`)
 *   - `+0x44`: `uint32_t m_nParam44` (5th argument forwarded to `BeginDialogue`)
 * - `nArg1..nArg4` (`[esp+0x4]..[esp+0x10]`): four dialogue presentation arguments forwarded as args 1..4 of `BeginDialogue` (0x00561750).
 * - Globals: `g_pAppManager` (0x0076c924, `+0xb4` `CGuiManager*` with `GetPanel` 0x0055d9f0 and `OpenPanel` 0x005653b0), `g_InputManager` (0x0075b528, `ClearState` 0x0051c2e0), `g_pExoBase` (0x0076c588, `+0x08` `CExoDebug*` with `Assert` 0x006531f0).
 * 
 * Algorithm & Side Effects:
 * 1. Ensures panels `0x16` and `0x17` are loaded via `GetPanel` / `OpenPanel(id, 0)`.
 * 2. Resets input state (`g_InputManager.ClearState()`) and conversation camera (`SetConversationCameraMode(0)` at 0x0044f070).
 * 3. Verifies both panels exist, asserting at `.\cconversation.cpp` line `0x529` if either is missing.
 * 4. Sets flag bit `0x2` at `+0x10c` on panel `0x16` and calls `SetActive(0)` (0x0055e260).
 * 5. Calls `BeginDialogue(nArg1, nArg2, nArg3, nArg4, m_nParam44, m_nParam38, m_nParam34)` on panel `0x17`.
 * 
 * Compiler Codegen Notes:
 * - Caching `GetPanel(0x16)` and `GetPanel(0x17)` in local `CGuiPanel*` variables before calling `SetActive` and `BeginDialogue` preserves exact argument push order and matches all 77 instructions on the first pass.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CGuiPanel {
    uint8_t m_pad00[0x10c];
    uint32_t m_nFlags;

    void SetActive(int32_t bActive);
    void BeginDialogue(uint32_t nArg1, uint32_t nArg2, uint32_t nArg3, uint32_t nArg4, uint32_t nParam44, uint32_t nParam38, uint32_t nParam34);
};

struct CGuiManager {
    CGuiPanel* GetPanel(int32_t nPanelId);
    void OpenPanel(int32_t nPanelId, int32_t nFlags);
};

struct CAppManager {
    uint8_t m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

struct CInputManager {
    void ClearState();
};

extern CInputManager g_InputManager;

extern "C" void SetConversationCameraMode(int32_t nMode);

struct CConversation {
    uint8_t m_pad00[0x34];
    uint32_t m_nParam34;
    uint32_t m_nParam38;
    uint8_t m_pad3C[0x08];
    uint32_t m_nParam44;

    void ShowConversationPanels(uint32_t nArg1, uint32_t nArg2, uint32_t nArg3, uint32_t nArg4);
};

void CConversation::ShowConversationPanels(uint32_t nArg1, uint32_t nArg2, uint32_t nArg3, uint32_t nArg4) {
    if (!g_pAppManager->m_pGuiManager->GetPanel(0x16)) {
        g_pAppManager->m_pGuiManager->OpenPanel(0x16, 0);
    }
    if (!g_pAppManager->m_pGuiManager->GetPanel(0x17)) {
        g_pAppManager->m_pGuiManager->OpenPanel(0x17, 0);
    }

    g_InputManager.ClearState();
    SetConversationCameraMode(0);

    if (!g_pAppManager->m_pGuiManager->GetPanel(0x16) || !g_pAppManager->m_pGuiManager->GetPanel(0x17)) {
        g_pExoBase->m_pExoDebug->Assert(0x529, ".\\cconversation.cpp", "Conversation Panels were not found! You probably forgot to load them.");
    }

    CGuiPanel* pSubtitlePanel = g_pAppManager->m_pGuiManager->GetPanel(0x16);
    pSubtitlePanel->m_nFlags |= 2;
    pSubtitlePanel->SetActive(0);

    CGuiPanel* pDialogPanel = g_pAppManager->m_pGuiManager->GetPanel(0x17);
    pDialogPanel->BeginDialogue(nArg1, nArg2, nArg3, nArg4, m_nParam44, m_nParam38, m_nParam34);
}
