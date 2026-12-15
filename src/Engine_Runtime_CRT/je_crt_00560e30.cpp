// Function: je_crt_00560e30
// Address:  0x00560e30 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:57:36.447Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560e30
/*
 * Notes:
 * Role & Subsystem:
 * CGuiLevelUpPanel::OnIncrementStat (VA 0x00560e30, 56 bytes) is a GUI button/event handler for incrementing a selected attribute or skill point on the level-up allocation screen. It checks whether unspent points remain, applies a +1 increment via AdjustSelectedStat, and updates the confirm button's opacity based on whether all points have been allocated.
 * 
 * Parameters & Layout:
 * - `__thiscall` GUI event callback taking two unused 32-bit parameters (`CGuiControl* pSource`, `int nEventParam`; callee cleans 8 bytes via `ret 0x8`).
 * - `CGuiLevelUpPanel::m_fConfirmButtonAlpha` at offset `+0x460c` (`float`): alpha/opacity value for the confirm/accept control (`1.0f` when ready, `0.3f` when dimmed).
 * - `CGuiLevelUpPanel::m_nAvailablePoints` at offset `+0x4d70` (`int`): count of remaining unspent attribute/skill points.
 * - Callee `CGuiLevelUpPanel::AdjustSelectedStat(int nDelta)` (VA 0x0055f7d0): adds `nDelta` to the active stat field (`+0x4d64`) and decrements `m_nAvailablePoints` (`+0x4d70`).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_nAvailablePoints <= 0`, returns immediately without modifying state.
 * 2. Calls `AdjustSelectedStat(1)` to spend one point on the currently selected stat.
 * 3. Re-checks `m_nAvailablePoints`: if `<= 0` (all points spent), sets `m_fConfirmButtonAlpha = 1.0f` (`0x3f800000`); otherwise sets `m_fConfirmButtonAlpha = 0.3f` (`0x3e99999a`).
 * 
 * Codegen Notes:
 * MSVC 7.1 (`/O2`) saves `this` in `ESI`, uses signed `cmp / jle` and `cmp / jg` on `[esi+0x4d70]`, emits immediate IEEE-754 float bit-pattern stores (`0x3f800000` and `0x3e99999a`) directly to `[esi+0x460c]`, and duplicates the short `pop esi; ret 0x8` epilogue for the `1.0f` branch.
 */

#include "je_common.h"

class CGuiControl;

class CGuiLevelUpPanel {
public:
    unsigned char m_pad0000[0x460c];
    float m_fConfirmButtonAlpha;
    unsigned char m_pad4610[0x760];
    int m_nAvailablePoints;

    void AdjustSelectedStat(int nDelta);
    void OnIncrementStat(CGuiControl* pSource, int nEventParam);
};

void CGuiLevelUpPanel::OnIncrementStat(CGuiControl* pSource, int nEventParam) {
    if (m_nAvailablePoints > 0) {
        AdjustSelectedStat(1);
        if (m_nAvailablePoints <= 0) {
            m_fConfirmButtonAlpha = 1.0f;
        } else {
            m_fConfirmButtonAlpha = 0.3f;
        }
    }
}
