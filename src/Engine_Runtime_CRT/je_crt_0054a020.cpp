// Function: je_crt_0054a020
// Address:  0x0054a020 (214 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:30:57.858Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054a020
/*
 * Notes:
 * Handles the confirm/continue button event on the character-creation attribute allocation screen (`CGuiCharGenPanel::OnButtonConfirm`, `Engine_Runtime_CRT.cpp`, `__thiscall`, `ret 0x8`).
 * 
 * Parameters (`__thiscall`):
 * - `this` (`ECX`): `CGuiCharGenPanel` holding `CGuiOwner* m_pOwner` at `+0x28`, allocated stat values `m_nBodyStat` (`+0x3278`), `m_nSpiritStat` (`+0x34a4`), and `m_nMindStat` (`+0x36d0`), unspent point counter `m_nRemainingPoints` (`+0x41c8`), and output struct `CCharGenStats* m_pCharGenStats` (`+0x41d8`).
 * - `nControlId`: Unused control identifier.
 * - `pEvent`: Event identifier; only responds when `pEvent == (void*)1` (click) or `pEvent == &g_nConfirmEventTag` (`0x0075b528`).
 * 
 * Algorithm & side effects:
 * 1. Returns immediately for unrecognized events.
 * 2. When `m_nRemainingPoints <= 0`:
 *    - If `m_pCharGenStats` is non-null, writes `m_nBodyStat`, `m_nSpiritStat`, and `m_nMindStat` to offsets `+0x00`, `+0x04`, and `+0x08` of `m_pCharGenStats`.
 *    - Closes screen `0x60` (`0x005613a0`), opens screen `0x61` with flag `0` (`0x005653b0`), fetches screen `0x61` (`0x0055d9f0`), and passes `m_pCharGenStats` to it via `SetCharGenStats` (`0x0054c420`).
 * 3. When `m_nRemainingPoints > 0`:
 *    - Opens modal message dialog screen `7` with flag `0`, fetches screen `7`, configures dialog mode `1` (`0x00533c00`), and sets warning StrRef `0x10545` (`0x00533b10`).
 * 
 * Compiler codegen notes:
 * - Chained `m_pOwner->GetGuiManager()->CloseScreen(0x60)` / `OpenScreen(..., 0)` pushes constant arguments before the virtual `GetGuiManager()` call, whereas separating `CGuiManager* pGuiMgr = m_pOwner->GetGuiManager();` before `GetScreen(...)` emits `call [eax]` prior to `push 0x61` / `push 0x7`, matching all 67 instructions verbatim.
 */

struct CCharGenStats {
    int m_nBody;
    int m_nSpirit;
    int m_nMind;
};

struct CGuiScreen {
    void SetCharGenStats(CCharGenStats* pStats);
    void SetDialogMode(int nMode);
    void SetMessageStrRef(int nStrRef);
};

struct CGuiManager {
    void CloseScreen(int nScreenId);
    void OpenScreen(int nScreenId, int nFlag);
    CGuiScreen* GetScreen(int nScreenId);
};

struct CGuiOwner {
    virtual CGuiManager* GetGuiManager(); // +0x00
};

extern int g_nConfirmEventTag;

struct CGuiCharGenPanel {
    uint8_t m_aPad00[0x28];
    CGuiOwner* m_pOwner;             // +0x28
    uint8_t m_aPad2C[0x324c];
    int m_nBodyStat;                 // +0x3278
    uint8_t m_aPad327C[0x228];
    int m_nSpiritStat;               // +0x34a4
    uint8_t m_aPad34A8[0x228];
    int m_nMindStat;                 // +0x36d0
    uint8_t m_aPad36D4[0xaf4];
    int m_nRemainingPoints;          // +0x41c8
    uint8_t m_aPad41CC[0x0c];
    CCharGenStats* m_pCharGenStats;  // +0x41d8

    void OnButtonConfirm(int nControlId, void* pEvent);
};

void CGuiCharGenPanel::OnButtonConfirm(int nControlId, void* pEvent)
{
    if (pEvent != (void*)1 && pEvent != &g_nConfirmEventTag) {
        return;
    }

    if (m_nRemainingPoints <= 0) {
        if (m_pCharGenStats != 0) {
            m_pCharGenStats->m_nBody = m_nBodyStat;
            m_pCharGenStats->m_nSpirit = m_nSpiritStat;
            m_pCharGenStats->m_nMind = m_nMindStat;
        }
        m_pOwner->GetGuiManager()->CloseScreen(0x60);
        m_pOwner->GetGuiManager()->OpenScreen(0x61, 0);
        CGuiManager* pGuiMgr = m_pOwner->GetGuiManager();
        CGuiScreen* pNextScreen = pGuiMgr->GetScreen(0x61);
        pNextScreen->SetCharGenStats(m_pCharGenStats);
    } else {
        m_pOwner->GetGuiManager()->OpenScreen(7, 0);
        CGuiManager* pGuiMgr = m_pOwner->GetGuiManager();
        CGuiScreen* pMsgBox = pGuiMgr->GetScreen(7);
        pMsgBox->SetDialogMode(1);
        pMsgBox->SetMessageStrRef(0x10545);
    }
}
