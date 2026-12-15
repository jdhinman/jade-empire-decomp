// Function: je_game_005918a0
// Address:  0x005918a0 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:49:06.879Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005918a0
/*
 * Notes:
 * CGuiScreen::OnValueChanged(int nControlId, int nDelta) is a __thiscall member function in BioWare_GameLogic.cpp (VA 0x005918a0, 70 B) within the GUI/menu subsystem. When the screen is active and a positive change/increment occurs, it stops one UI sound event and triggers another.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGuiScreen* instance.
 * - nControlId (stack arg +0x4): unused first parameter (reused as the first stack argument slot for the tail call).
 * - nDelta (stack arg +0x8, ret 0x8): signed 32-bit integer checked via nDelta > 0.
 * - this +0x2AF8: uint8_t m_bVisible (active/visible flag).
 * - g_pGuiManager (0x0076c924) +0xB4: CGuiAudio* m_pAudio, providing StopEvent(int) at 0x005613a0 and PlayEvent(int, int) at 0x005653b0.
 * 
 * Behavior & Edge Cases:
 * 1. If m_bVisible == 0 or nDelta <= 0, returns immediately with ret 0x8.
 * 2. Otherwise calls g_pGuiManager->m_pAudio->StopEvent(0x57) and then invokes g_pGuiManager->m_pAudio->PlayEvent(0x3A, 0).
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /Oy) performs sibling tail-call optimization on PlayEvent(0x3A, 0) because both functions are __thiscall with two 4-byte stack arguments (ret 0x8): it reloads g_pGuiManager->m_pAudio into ECX, overwrites [esp+0x8] with 0 and [esp+0x4] with 0x3A, and jumps directly to PlayEvent.
 */

#include "je_common.h"

class CGuiAudio {
public:
    void StopEvent(int nEventId);
    void PlayEvent(int nEventId, int nFlags);
};

class CGuiManager {
public:
    uint8_t m_pad00[0xB4];
    CGuiAudio* m_pAudio;
};

extern CGuiManager* g_pGuiManager;

class CGuiScreen {
public:
    uint8_t m_pad00[0x2AF8];
    uint8_t m_bVisible;

    void OnValueChanged(int nControlId, int nDelta);
};

void CGuiScreen::OnValueChanged(int nControlId, int nDelta) {
    if (m_bVisible != 0 && nDelta > 0) {
        g_pGuiManager->m_pAudio->StopEvent(0x57);
        g_pGuiManager->m_pAudio->PlayEvent(0x3A, 0);
    }
}
