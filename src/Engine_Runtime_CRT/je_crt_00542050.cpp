// Function: je_crt_00542050
// Address:  0x00542050 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:22:54.534Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00542050
/*
 * Notes:
 * CGuiStyleUpgradeScreen::HandleCategoryChange updates the style upgrade screen when the active category or confirmation action changes, optionally auto-confirming an upgrade or playing an error sound.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiStyleUpgradeScreen` (`m_pScreenManager` at `+0x28`, `m_nActiveSelection` at `+0x1840`, virtual `OnConfirmUpgrade(int, int)` at vtable `+0x74`, slot 29).
 * - Stack arguments (`__thiscall`, `ret 0xc`): `void* pControl` (unused), `int nCategory`, `int nParam`.
 * - Global `g_pClientApp` exposes `CClientWorldManager*` at `+0xa0` (`GetActivePlayer()`) and `CClientGameState*` at `+0xb4` (`m_bIsLocked` at `+0x78`).
 * - `CPlayerCharacter` stores `m_nAvailablePoints` at `+0x588` and `m_nSelectedStyleId` at `+0x810`.
 * 
 * Algorithm & Side Effects:
 * - Calls `RefreshHeaderState(1)` and sets `bSkipAutoConfirm = 0`.
 * - If `nCategory != -2`: when `nCategory == -1`, clears `m_nActiveSelection = 0` and, if the active player exists with `m_nAvailablePoints == 0`, calls `SelectTabIndex(0)`; then sets `bSkipAutoConfirm = 1`.
 * - Calls `ApplyCategoryFilter(nCategory)`.
 * - When `!bSkipAutoConfirm` (i.e., `nCategory == -2`), checks that `m_pGameState->m_bIsLocked == 0` and the active player exists with `m_nAvailablePoints != 0`. If `m_nSelectedStyleId == -1`, plays GUI sound `6` via `m_pScreenManager->PlayGuiSound(6)` and returns; otherwise dispatches virtual `OnConfirmUpgrade(0, nParam)`.
 * 
 * Compiler Codegen:
 * - Zero-frame function using `ebx/esi/edi`; `edi` holds `bSkipAutoConfirm` (initially `0`, reused as zero operand for comparisons/stores).
 */

#include "je_common.h"

class CPlayerCharacter {
public:
    unsigned char m_padA[0x588];
    int m_nAvailablePoints;
    unsigned char m_padB[0x284];
    int m_nSelectedStyleId;
};

class CClientWorldManager {
public:
    CPlayerCharacter* GetActivePlayer();
};

class CClientGameState {
public:
    unsigned char m_pad[0x78];
    int m_bIsLocked;
};

class CClientApp {
public:
    unsigned char m_padA[0xa0];
    CClientWorldManager* m_pWorldManager;
    unsigned char m_padB[0x10];
    CClientGameState* m_pGameState;
};

extern CClientApp* g_pClientApp;

class CGuiScreenManager {
public:
    void PlayGuiSound(int nSoundId);
};

class CGuiStyleUpgradeScreen {
public:
    virtual ~CGuiStyleUpgradeScreen();
    virtual void OnInit();
    virtual void OnDestroy();
    virtual void OnShow();
    virtual void OnHide();
    virtual void OnUpdate();
    virtual void OnRender();
    virtual void OnResize();
    virtual void OnFocus();
    virtual void OnBlur();
    virtual void OnKeyDown();
    virtual void OnKeyUp();
    virtual void OnMouseMove();
    virtual void OnMouseDown();
    virtual void OnMouseUp();
    virtual void OnButtonPress();
    virtual void OnButtonRelease();
    virtual void OnScrollUp();
    virtual void OnScrollDown();
    virtual void OnTabNext();
    virtual void OnTabPrev();
    virtual void OnSelect();
    virtual void OnCancel();
    virtual void OnReset();
    virtual void OnRefresh();
    virtual void OnSave();
    virtual void OnLoad();
    virtual void OnClose();
    virtual void OnOpen();
    virtual void OnConfirmUpgrade(int nMode, int nParam);

    void RefreshHeaderState(int bActive);
    void SelectTabIndex(int nTab);
    void ApplyCategoryFilter(int nCategory);
    void HandleCategoryChange(void* pControl, int nCategory, int nParam);

    unsigned char m_padA[0x24];
    CGuiScreenManager* m_pScreenManager;
    unsigned char m_padB[0x1814];
    int m_nActiveSelection;
};

void CGuiStyleUpgradeScreen::HandleCategoryChange(void* pControl, int nCategory, int nParam) {
    RefreshHeaderState(1);
    int bSkipAutoConfirm = 0;
    if (nCategory != -2) {
        if (nCategory == -1) {
            m_nActiveSelection = 0;
            CPlayerCharacter* pPlayer = g_pClientApp->m_pWorldManager->GetActivePlayer();
            if (pPlayer != 0 && pPlayer->m_nAvailablePoints == 0) {
                SelectTabIndex(0);
            }
        }
        bSkipAutoConfirm = 1;
    }

    ApplyCategoryFilter(nCategory);

    if (!bSkipAutoConfirm) {
        if (g_pClientApp->m_pGameState->m_bIsLocked == 0) {
            CPlayerCharacter* pPlayer = g_pClientApp->m_pWorldManager->GetActivePlayer();
            if (pPlayer != 0 && pPlayer->m_nAvailablePoints != 0) {
                if (pPlayer->m_nSelectedStyleId == -1) {
                    m_pScreenManager->PlayGuiSound(6);
                    return;
                }
                OnConfirmUpgrade(0, nParam);
            }
        }
    }
}
