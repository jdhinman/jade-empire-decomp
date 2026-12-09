// Function: je_crt_00553150
// Address:  0x00553150 (191 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:01:50.677Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00553150
/*
 * Notes:
 * Handles an action button click on the combat-style upgrade GUI panel, resolving the player's active style index (remapping style 10 to 7 or 8 based on its unlock flag), validating the upgrade parameters, and applying the selected style action.
 * 
 * Subsystem & Role:
 * Part of the Aurora in-game character style upgrade GUI (`CGuiStyleUpgradePanel::OnStyleActionButton`). Bridges player creature state from `g_pClientExoApp->m_pWorldManager` with panel validation and style-action execution.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGuiStyleUpgradePanel*` with `m_primaryButtonControl` at `+0x297c`.
 * - `pSender` (`void*`): GUI control pointer that triggered the callback (compared against `&m_primaryButtonControl` to distinguish primary vs. secondary action).
 * - `nActionId` (`int`): GUI event code (accepted when `1` or `(int)&g_kConfirmActionId`).
 * - Global `g_pClientExoApp` (`0x76c924`) -> `m_pWorldManager` (`+0xa0`) -> `GetPlayerCreature()` (`0x424700`). `CPlayerCreature` has `m_aStyleSlots` (stride `0x8c`) at `+0xa88` and `unsigned char m_nActiveStyleIndex` at `+0x1144`.
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves `pPlayer = GetPlayerCreature()`. Sets `nStyleIndex` to `pPlayer->m_nActiveStyleIndex` if non-NULL, else `0`.
 * 2. If `nStyleIndex == 10`, remaps it to `8` if `pPlayer->GetStyleFlag()` is non-zero, otherwise `7`.
 * 3. If `IsStyleSlotValid(nStyleIndex)` (`0x552cd0`) succeeds and `nActionId` matches `1` or `&g_kConfirmActionId`: queries `(nParamA, nParamB)` via `QueryStyleParameters` (`0x552c50`), checks `pPlayer->CanApplyStyleAction(nParamA, nParamB) == 1` (`0x4e6ad0`), calls `pPlayer->ApplyStyleAction(nStyleIndex, pSender != &m_primaryButtonControl)` (`0x4f4e80`), and calls `RefreshStylePanel(nStyleIndex)` (`0x552db0`).
 * 
 * Edge Cases & Invariants:
 * - When `pPlayer` is NULL, `nStyleIndex` becomes `0` and skips the style-10 flag lookup safely.
 * 
 * Compiler Codegen:
 * Placing `if (nStyleIndex == 10)` immediately after `if (pPlayer) ... else nStyleIndex = 0;` lets MSVC jump-thread the NULL branch directly to `push esi` while sharing the `setne dl; add edx, 7` fallthrough join block.
 */

extern int g_kConfirmActionId;

struct SStyleSlotRecord {
    unsigned char m_bUnlockedFlag;
    unsigned char m_pad01[0x8b];
};

class CPlayerCreature {
public:
    unsigned char m_pad00[0xa88];
    SStyleSlotRecord m_aStyleSlots[12];
    unsigned char m_pad1118[0x2c];
    unsigned char m_nActiveStyleIndex;

    unsigned char GetStyleFlag() {
        unsigned char bFlag;
        if (m_nActiveStyleIndex != 0xff) {
            bFlag = m_aStyleSlots[m_nActiveStyleIndex].m_bUnlockedFlag;
        } else {
            bFlag = 0;
        }
        return bFlag;
    }

    unsigned char CanApplyStyleAction(int nParamA, int nParamB);
    void ApplyStyleAction(int nStyleIndex, int bSecondaryAction);
};

class CClientWorldManager {
public:
    CPlayerCreature* GetPlayerCreature();
};

struct CClientExoAppStub {
    unsigned char m_pad00[0xa0];
    CClientWorldManager* m_pWorldManager;
};

extern CClientExoAppStub* g_pClientExoApp;

class CGuiStyleUpgradePanel {
public:
    unsigned char m_pad00[0x297c];
    int m_primaryButtonControl;

    int IsStyleSlotValid(int nStyleIndex);
    void QueryStyleParameters(int nStyleIndex, int* pParamA, int* pParamB);
    void RefreshStylePanel(int nStyleIndex);
    void OnStyleActionButton(void* pSender, int nActionId);
};

void CGuiStyleUpgradePanel::OnStyleActionButton(void* pSender, int nActionId) {
    CPlayerCreature* pPlayer = g_pClientExoApp->m_pWorldManager->GetPlayerCreature();
    int nStyleIndex;
    if (pPlayer) {
        nStyleIndex = pPlayer->m_nActiveStyleIndex;
    } else {
        nStyleIndex = 0;
    }
    if (nStyleIndex == 10) {
        nStyleIndex = pPlayer->GetStyleFlag() ? 8 : 7;
    }

    if (IsStyleSlotValid(nStyleIndex)) {
        if (nActionId == 1 || nActionId == (int)&g_kConfirmActionId) {
            int nParamA;
            int nParamB;
            QueryStyleParameters(nStyleIndex, &nParamA, &nParamB);
            if (pPlayer->CanApplyStyleAction(nParamA, nParamB) == 1) {
                pPlayer->ApplyStyleAction(nStyleIndex, (pSender != &m_primaryButtonControl) ? 1 : 0);
                RefreshStylePanel(nStyleIndex);
            }
        }
    }
}
