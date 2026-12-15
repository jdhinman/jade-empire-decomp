// Function: je_crt_00577ce0
// Address:  0x00577ce0 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:44:39.981Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00577ce0
/*
 * Notes:
 * CGuiScreenController::OnOpenConfirmDialog (0x00577ce0, Engine_Runtime_CRT.cpp) is a 63-byte __thiscall GUI event handler that displays and focuses a confirmation dialog panel and populates its prompt text from the dialog string table.
 * 
 * Parameters & Layout:
 * - Implicit `this` in ECX points to `CGuiScreenController` with `m_pGuiManager` (`CGuiManager*`) at offset +0x28 and `m_pConfirmPanel` (`CGuiMessagePanel*`) at offset +0x4f94.
 * - Accepts two unused stack arguments (`void* pControl`, `int nEvent`), cleaned by the callee via `ret 0x8`, matching the standard Aurora GUI control callback signature.
 * - `CGuiMessagePanel` embeds a `CGuiTextWidget` member `m_PromptText` at offset +0x28c.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `m_pGuiManager->ShowPanel(m_pConfirmPanel, 1, 1)` (0x0051d6e0) to make the confirmation dialog visible and modal/topmost.
 * 2. Calls `m_pGuiManager->SetFocusPanel(m_pConfirmPanel)` (0x0051d7a0) to transfer input focus to the dialog panel.
 * 3. Calls `m_pConfirmPanel->m_PromptText.SetStrRef(0xdf71)` (0x005292f0) to load localized dialog.tlk string reference 57201 (0xdf71) into the prompt label.
 * 
 * Codegen Notes:
 * - Saves `this` in ESI (`push esi; mov esi, ecx`), reloads `m_pConfirmPanel` and `m_pGuiManager` across each call without spilling to stack (`stack_delta == 0`), computes `&m_pConfirmPanel->m_PromptText` via `add ecx, 0x28c`, and returns via `pop esi; ret 0x8`.
 */

#include "je_common.h"

class CGuiTextWidget {
public:
    void SetStrRef(uint32_t nStrRef);
};

class CGuiMessagePanel {
public:
    unsigned char m_pad00[0x28c];
    CGuiTextWidget m_PromptText; // +0x28c
};

class CGuiManager {
public:
    void ShowPanel(CGuiMessagePanel* pPanel, int bModal, int bBringToFront);
    void SetFocusPanel(CGuiMessagePanel* pPanel);
};

class CGuiScreenController {
public:
    unsigned char m_pad00[0x28];
    CGuiManager* m_pGuiManager; // +0x28
    unsigned char m_pad2c[0x4f94 - 0x2c];
    CGuiMessagePanel* m_pConfirmPanel; // +0x4f94

    void OnOpenConfirmDialog(void* pControl, int nEvent);
};

void CGuiScreenController::OnOpenConfirmDialog(void* pControl, int nEvent)
{
    (void)pControl;
    (void)nEvent;
    m_pGuiManager->ShowPanel(m_pConfirmPanel, 1, 1);
    m_pGuiManager->SetFocusPanel(m_pConfirmPanel);
    m_pConfirmPanel->m_PromptText.SetStrRef(0xdf71);
}
