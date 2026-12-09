// Function: je_crt_00538a10
// Address:  0x00538a10 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:33:11.234Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00538a10
/*
 * Notes:
 * CCharGenTabPanel::OnScrollDown (0x00538a10, 165 bytes, __thiscall, 2 stack args, ret 0x8) handles downward/next tab-cycling input on a three-tab Aurora GUI panel, playing a UI navigation sound and transitioning cyclically forward through the three embedded tab controls (0 -> 1 -> 2 -> 0).
 * 
 * Parameters & object layout:
 * - nUnused (int, [esp+4]): unused event parameter.
 * - nDirection (int, [esp+8]): input direction; handler runs only when nDirection == -1 (0xFFFFFFFF).
 * - CCharGenTabPanel: m_bTransitionLocked (+0xD4), m_aTabs[3] (three 0x22C-byte CGuiTabControl subobjects at +0x37C0, +0x39EC, and +0x3C18), m_nActiveTab (+0x5C04).
 * - g_pGameApp: CGuiSoundPlayer* m_pSoundPlayer at +0xB4 (accessed via inline GetSoundPlayer()).
 * 
 * Algorithm & side effects:
 * 1. Returns immediately unless nDirection == -1 and m_bTransitionLocked == 0.
 * 2. Plays GUI sound ID 4 via g_pGameApp->GetSoundPlayer()->PlayGuiSound(4) (0x0051bf00).
 * 3. Switches on m_nActiveTab:
 *    - case 0: sets m_nActiveTab = 1 and calls SelectTab(&m_aTabs[1], -1.0f).
 *    - case 1: sets m_nActiveTab = 2 and calls SelectTab(&m_aTabs[2], -1.0f).
 *    - case 2: sets m_nActiveTab = 0 and calls SelectTab(&m_aTabs[0], -1.0f).
 *    - Any other value leaves state unchanged.
 * 
 * Compiler codegen:
 * - MSVC 7.1 lowers the 3-case switch into cascading `sub eax, 0 / sub eax, 1 / sub eax, 1` tests, pushes `-1.0f` as immediate `0xbf800000`, and tail-duplicates `pop esi; ret 0x8` across all three cases.
 * - Paired with backward-cycling twin OnScrollUp at 0x00538960.
 */

#include "je_common.h"

struct CGuiSoundPlayer {
    void PlayGuiSound(int nSoundID);
};

struct CGameApp {
    uint8_t m_pad00[0xB4];
    CGuiSoundPlayer* m_pSoundPlayer; // +0xB4

    CGuiSoundPlayer* GetSoundPlayer() { return m_pSoundPlayer; }
};

extern CGameApp* g_pGameApp;

struct CGuiTabControl {
    uint8_t m_data[0x22C];
};

struct CCharGenTabPanel {
    uint8_t m_pad00[0xD4];
    int m_bTransitionLocked;      // +0xD4
    uint8_t m_padD8[0x36E8];
    CGuiTabControl m_aTabs[3];    // +0x37C0, +0x39EC, +0x3C18
    uint8_t m_pad3E44[0x1DC0];
    int m_nActiveTab;             // +0x5C04

    void SelectTab(CGuiTabControl* pTab, float fFadeDuration);
    void OnScrollDown(int nUnused, int nDirection);
};

void CCharGenTabPanel::OnScrollDown(int nUnused, int nDirection) {
    (void)nUnused;
    if (nDirection == -1 && m_bTransitionLocked == 0) {
        g_pGameApp->GetSoundPlayer()->PlayGuiSound(4);
        switch (m_nActiveTab) {
            case 0:
                m_nActiveTab = 1;
                SelectTab(&m_aTabs[1], -1.0f);
                break;
            case 1:
                m_nActiveTab = 2;
                SelectTab(&m_aTabs[2], -1.0f);
                break;
            case 2:
                m_nActiveTab = 0;
                SelectTab(&m_aTabs[0], -1.0f);
                break;
        }
    }
}
