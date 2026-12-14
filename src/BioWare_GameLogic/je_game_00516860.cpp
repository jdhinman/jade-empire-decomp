// Function: je_game_00516860
// Address:  0x00516860 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:54.468Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00516860
/*
 * Notes:
 * Subsystem & Role:
 * UI tab event handler CPanelTab::OnActivate in BioWare_GameLogic.cpp. Activates the tab via ActivateTab(1) (0x005161A0) when the incoming delta/event value is strictly positive and the panel's locked flag at offset +0x128C is zero.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelTab* with int m_bLocked at +0x128C.
 * - pSender ([esp+0x04]): void* unused UI event source.
 * - nDelta ([esp+0x08]): int activation delta; must be > 0.
 * 
 * Algorithm & Side Effects:
 * 1. Returns early if nDelta <= 0 (jle) or m_bLocked != 0 (jne).
 * 2. Pushes 1 and calls ActivateTab(1) on this, then returns via ret 0x8.
 * 
 * Compiler Codegen Notes:
 * Matches all 7 instructions of the MSVC 7.1 /O2 zero-frame __thiscall guard cleanly.
 */

class CPanelTab {
public:
    unsigned char m_pad00[0x128c];
    int m_bLocked;

    void ActivateTab(int bForce);
    void OnActivate(void* pSender, int nDelta);
};

void CPanelTab::OnActivate(void* pSender, int nDelta) {
    if (nDelta > 0 && m_bLocked == 0) {
        ActivateTab(1);
    }
}
