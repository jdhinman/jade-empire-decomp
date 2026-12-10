// Function: je_ui_0054ad40
// Address:  0x0054ad40 (279 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:10:31.964Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054ad40
/*
 * Notes:
 * `CStatAllocPanel::HandleIncrementEvent` (at `0x0054ad40`, 279 bytes) handles the increment-stat UI event on Jade Empire's character-creation / level-up attribute allocation panel (Body, Spirit, and Mind stat controls).
 * 
 * ### Parameters & Key Fields
 * - `this` (`CStatAllocPanel*`):
 *   - `+0x28`: `CGuiOwner* m_pOwner` — owner interface whose virtual slot 0 (`GetGuiManager`) returns the active `CGuiManager*`.
 *   - `+0x2c`: `CStatControl* m_pFocusedCtrl` — pointer to the currently focused stat button/control inside the panel.
 *   - `+0x2990`, `+0x2c54`, `+0x2f18`: Three embedded `CStatControl` widgets (`sizeof = 0x2c4`) corresponding to Body (`0`), Spirit (`1`), and Mind (`2`).
 *   - `+0x31dc`, `+0x3408`, `+0x3634`: Three embedded `CStatProgressBar` widgets (`sizeof = 0x22c`), each storing `m_nMaxValue` at `+0x98` and current `m_nValue` at `+0x9c`.
 *   - `+0x41c8`: `int32_t m_nPointsLeft` — remaining unallocated stat points.
 * - `nUnused` (`int32_t`): First callback parameter (unused).
 * - `nEvent` (`int32_t`): UI event code; only `1` (increment) is processed.
 * 
 * ### Algorithm & Side Effects
 * 1. Returns immediately if `nEvent != 1` or `m_nPointsLeft < 1`.
 * 2. Matches `m_pFocusedCtrl` against `&m_ctrlBody`, `&m_ctrlSpirit`, and `&m_ctrlMind`. For the matching bar, computes `nNew = m_nValue + 1`, aborts if `nNew > m_nMaxValue` or `nNew < 2`, and calls `CStatProgressBar::SetValue(nNew, 0.15f)` (`0x0051f920`, `0x3e19999a` = `0.15f`).
 * 3. Refreshes the panel UI via `UpdateUI(-1)` (`0x0054a470`) and triggers `RefreshStatDisplay()` (`0x0054a250`).
 * 4. Queries `m_pOwner->GetGuiManager()->GetPanel(0x5f)` (`0x0055d9f0`); if the companion description panel (`0x5f`) is open, calls `SetStatIndex(0|1|2)` (`0x0056d950`) matching `m_pFocusedCtrl`.
 * 
 * ### Compiler Codegen Notes
 * MSVC 7.1 `/O2` tail-merges the three `m_barX.SetValue(nNew, 0.15f)` calls into a single shared `push 0x3e19999a; push eax; call 0x51f920` sequence and keeps `CGuiManager* pMgr` separate from `GetPanel(0x5f)` so `push 0x5f` follows `call DWORD PTR [eax]`.
 */

#include "je_common.h"

class CStatControl {
public:
    uint8_t m_pad00[0x2C4];
};

class CStatProgressBar {
public:
    uint8_t m_pad00[0x98];
    int32_t m_nMaxValue;
    int32_t m_nValue;
    uint8_t m_padA0[0x18C];

    void SetValue(int32_t nValue, float fDuration);
};

class CStatDescPanel {
public:
    void SetStatIndex(int32_t nIndex);
};

class CGuiManager {
public:
    CStatDescPanel* GetPanel(int32_t nPanelId);
};

class CGuiOwner {
public:
    virtual CGuiManager* GetGuiManager() { return 0; }
};

extern void __cdecl RefreshStatDisplay();

class CStatAllocPanel {
public:
    uint8_t m_pad00[0x28];
    CGuiOwner* m_pOwner;
    CStatControl* m_pFocusedCtrl;
    uint8_t m_pad30[0x2960];
    CStatControl m_ctrlBody;
    CStatControl m_ctrlSpirit;
    CStatControl m_ctrlMind;
    CStatProgressBar m_barBody;
    CStatProgressBar m_barSpirit;
    CStatProgressBar m_barMind;
    uint8_t m_pad3860[0x968];
    int32_t m_nPointsLeft;

    void UpdateUI(int32_t nSelection);
    void HandleIncrementEvent(int32_t nUnused, int32_t nEvent);
};

void CStatAllocPanel::HandleIncrementEvent(int32_t nUnused, int32_t nEvent) {
    (void)nUnused;
    if (nEvent != 1 || m_nPointsLeft < 1) {
        return;
    }

    if (m_pFocusedCtrl == &m_ctrlBody) {
        int32_t nNew = m_barBody.m_nValue + 1;
        if (nNew > m_barBody.m_nMaxValue || nNew < 2) {
            return;
        }
        m_barBody.SetValue(nNew, 0.15f);
    } else if (m_pFocusedCtrl == &m_ctrlSpirit) {
        int32_t nNew = m_barSpirit.m_nValue + 1;
        if (nNew > m_barSpirit.m_nMaxValue || nNew < 2) {
            return;
        }
        m_barSpirit.SetValue(nNew, 0.15f);
    } else if (m_pFocusedCtrl == &m_ctrlMind) {
        int32_t nNew = m_barMind.m_nValue + 1;
        if (nNew > m_barMind.m_nMaxValue || nNew < 2) {
            return;
        }
        m_barMind.SetValue(nNew, 0.15f);
    } else {
        return;
    }

    UpdateUI(-1);
    RefreshStatDisplay();

    CGuiManager* pMgr = m_pOwner->GetGuiManager();
    CStatDescPanel* pDescPanel = pMgr->GetPanel(0x5f);
    if (pDescPanel) {
        if (m_pFocusedCtrl == &m_ctrlBody) {
            pDescPanel->SetStatIndex(0);
        } else if (m_pFocusedCtrl == &m_ctrlSpirit) {
            pDescPanel->SetStatIndex(1);
        } else if (m_pFocusedCtrl == &m_ctrlMind) {
            pDescPanel->SetStatIndex(2);
        }
    }
}
