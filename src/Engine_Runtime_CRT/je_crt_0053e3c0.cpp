// Function: je_crt_0053e3c0
// Address:  0x0053e3c0 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:25:18.816Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053e3c0
/*
 * Notes:
 * Subsystem: GUI Menu Carousel Navigation (Engine_Runtime_CRT.cpp).
 * Role: Advances or steps backward through a circular menu carousel by `nDelta` items (wrapping negative modulo results to `m_nItemCount - 1`), updates an auxiliary Xbox/special tab screen (`0x5f`) when enabled, and commits the new selection via `SelectIndex`.
 * 
 * Parameters & Key Struct Offsets (`CMenuCarousel*` in `ecx`):
 * - `+0x28`: `CGuiOwner* m_pOwner` (virtual `+0x00` = `GetGuiManager()` returning `CGuiManager*`).
 * - `+0xd8`: `int m_nSelectedIndex` (current carousel index).
 * - `+0x40e4`: `int m_nItemCount` (total item count; divisor for modulo wraparound).
 * - `nDelta` (`[esp+0x4]`): signed step offset (e.g. `+1` or `-1`).
 * - Global `g_bEnableSpecialTabMode` (`0x76c590`): enables auxiliary screen `0x5f` synchronization.
 * 
 * Algorithm & Side Effects:
 * Computes `nNext = (m_nSelectedIndex + nDelta) % m_nItemCount`; if `nNext < 0`, wraps to `m_nItemCount - 1`. When `g_bEnableSpecialTabMode != 0`, sets screen `0x5f` state to `0` via `SetScreenState(0x5f, 0)` (`0x5653b0`), fetches screen `0x5f` via `GetScreen(0x5f)` (`0x55d9f0`), and if non-null calls `SetTabMode((nNext < 0 || nNext > 2) ? 1 : 0)` (`0x56dd30`). Always finishes by calling `SelectIndex(nNext)` (`0x53e030`). Modders adding extra tabs or customizing carousel menus can inspect screen `0x5f` and the `0..2` tab-mode threshold.
 */

class CGuiSubScreen {
public:
    void SetTabMode(int nMode);
};

class CGuiManager {
public:
    void SetScreenState(int nScreenId, int nState);
    CGuiSubScreen* GetScreen(int nScreenId);
};

class CGuiOwner {
public:
    virtual CGuiManager* GetGuiManager(); // +0x0
};

extern int g_bEnableSpecialTabMode;

class CMenuCarousel {
public:
    unsigned char m_pad00[0x28];
    CGuiOwner* m_pOwner;              // +0x28
    unsigned char m_pad2c[0xac];
    int m_nSelectedIndex;             // +0xd8
    unsigned char m_pad0dc[0x4008];
    int m_nItemCount;                 // +0x40e4

    void SelectIndex(int nIndex);
    void StepSelection(int nDelta);
};

void CMenuCarousel::StepSelection(int nDelta) {
    int nCount = m_nItemCount;
    int nNext = (m_nSelectedIndex + nDelta) % nCount;
    if (nNext < 0) {
        nNext = nCount - 1;
    }
    if (g_bEnableSpecialTabMode != 0) {
        m_pOwner->GetGuiManager()->SetScreenState(0x5f, 0);
        CGuiManager* pGuiMgr = m_pOwner->GetGuiManager();
        CGuiSubScreen* pScreen = pGuiMgr->GetScreen(0x5f);
        if (pScreen != 0) {
            pScreen->SetTabMode((nNext < 0 || nNext > 2) ? 1 : 0);
        }
    }
    SelectIndex(nNext);
}
