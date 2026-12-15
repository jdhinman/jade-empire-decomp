// Function: je_crt_0053e4d0
// Address:  0x0053e4d0 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:52:36.913Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053e4d0
/*
 * Notes:
 * Handles mouse click hit-testing for the left and right cycle arrows on a Jade Empire GUI selection panel (CGuiPanel::OnMouseClick, __thiscall, 2 stack parameters, ret 0x8).
 * 
 * Parameters & Data Structures:
 * - this (ECX): CGuiPanel* pointer to the owning GUI panel/control instance.
 * - nButton (arg1, [esp+0xc]): Unused mouse button or control event parameter preserved by the virtual/callback signature.
 * - pPoint (arg2, [esp+0x10]): CGuiPoint* containing screen-space integer coordinates m_nX (offset 0x0) and m_nY (offset 0x4).
 * - g_pGuiManager: Global pointer to CGuiManager; offset 0xb4 holds m_pSoundPlayer (CGuiSoundPlayer*), whose PlayGuiSound(char) method dispatches indexed GUI audio cues.
 * 
 * Algorithm & Side Effects:
 * 1. Copies pPoint->m_nX and pPoint->m_nY into local integers nX and nY and invokes pPoint->ScreenToLocal(this, &nX, &nY) to recursively subtract ancestor GUI control offsets and translate screen coordinates into panel-local space.
 * 2. Tests whether local nX falls within the left-arrow hit region [14, 40] (0x0e..0x28). If so, plays GUI click sound ID 4 via g_pGuiManager->m_pSoundPlayer->PlayGuiSound(4), calls this->CycleSelection(-1) to wrap the panel selection backward, and returns immediately.
 * 3. Otherwise, tests whether local nX falls within the right-arrow hit region [308, 334] (0x134..0x14e). If so, plays GUI click sound ID 4 and calls this->CycleSelection(1) to advance the selection forward.
 * 4. Clicks outside both horizontal intervals (notice only X is checked; Y is converted but not range-tested here) are ignored with no state change.
 * 
 * Compiler Codegen Notes:
 * Because ScreenToLocal is invoked as a __thiscall member on pPoint, MSVC 7.1 saves this into ESI before loading pPoint into ECX, reuses the pPoint stack parameter slot ([esp+0x10]) for nX while allocating 4 bytes (push ecx) for nY, and emits an inline early-return epilogue for the left-arrow branch.
 */

#include "je_common.h"

struct CGuiSoundPlayer {
    void PlayGuiSound(char nSoundId);
};

struct CGuiManager {
    unsigned char m_pad00[0xb4];
    CGuiSoundPlayer* m_pSoundPlayer;
};

extern CGuiManager* g_pGuiManager;

class CGuiPanel;

struct CGuiPoint {
    int m_nX;
    int m_nY;

    void ScreenToLocal(CGuiPanel* pPanel, int* pX, int* pY);
};

class CGuiPanel {
public:
    void CycleSelection(int nDelta);
    void OnMouseClick(int nButton, CGuiPoint* pPoint);
};

void CGuiPanel::OnMouseClick(int nButton, CGuiPoint* pPoint) {
    int nX = pPoint->m_nX;
    int nY = pPoint->m_nY;
    pPoint->ScreenToLocal(this, &nX, &nY);

    if (nX >= 14 && nX <= 40) {
        g_pGuiManager->m_pSoundPlayer->PlayGuiSound(4);
        CycleSelection(-1);
        return;
    }

    if (nX >= 308 && nX <= 334) {
        g_pGuiManager->m_pSoundPlayer->PlayGuiSound(4);
        CycleSelection(1);
    }
}
