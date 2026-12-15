// Function: je_ui_00585dc0
// Address:  0x00585dc0 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:30:30.685Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00585dc0
/*
 * Notes:
 * CGuiMenuScreen::HandleMenuEvent (0x00585dc0) coordinates the initial fade-in transition and subsequent positive-parameter notifications for a GUI menu screen.
 * 
 * Subsystem & Layout:
 * Part of the Aurora GUI menu subsystem (UI_GUI_Menus.cpp). Key offsets on CGuiMenuScreen:
 * - +0x0BE8 m_bTransitionStarted (int32_t): boolean flag tracking whether the screen's initial fade transition has been triggered
 * - +0x3FF0 m_pPanelController (CGuiPanelController*): attached sub-controller notified once the transition has already started
 * 
 * Parameters & Callees:
 * - this (ECX): CGuiMenuScreen* instance
 * - nEventId ([esp+0x4], __thiscall, ret 0x8): unused event identifier slot (overwritten during sibling tail-call)
 * - nEventParam ([esp+0x8]): signed 32-bit event parameter
 * - Sibling tail-call 0x00585910: BeginFadeTransition(1, 0.25f) (IEEE-754 0x3e800000 = 0.25f)
 * - Callee 0x004f9df0: CGuiPanelController::OnTransitionReady() (0 stack args)
 * 
 * Algorithm & Side Effects:
 * If m_bTransitionStarted is 0, sets it to 1 and begins a 0.25-second fade transition via BeginFadeTransition(1, 0.25f). Otherwise, if nEventParam > 0, invokes m_pPanelController->OnTransitionReady(). Assumes m_pPanelController is non-NULL when the second branch executes.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) performs sibling tail-call optimization on BeginFadeTransition(1, 0.25f) because both methods are __thiscall with 8 bytes of stack arguments: it overwrites [esp+0x8] with 0x3e800000 and [esp+0x4] with 1, then jumps directly to 0x00585910 without pushing a new frame.
 */

#include "je_common.h"

class CGuiPanelController {
public:
    void OnTransitionReady();
};

class CGuiMenuScreen {
public:
    uint8_t m_pad0000[0xbe8];
    int32_t m_bTransitionStarted;
    uint8_t m_pad0bec[0x3404];
    CGuiPanelController* m_pPanelController;

    void BeginFadeTransition(int32_t bFadeIn, float fDuration);
    void HandleMenuEvent(int32_t nEventId, int32_t nEventParam);
};

void CGuiMenuScreen::HandleMenuEvent(int32_t nEventId, int32_t nEventParam) {
    if (m_bTransitionStarted == 0) {
        m_bTransitionStarted = 1;
        BeginFadeTransition(1, 0.25f);
    } else if (nEventParam > 0) {
        m_pPanelController->OnTransitionReady();
    }
}
