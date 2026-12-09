// Function: je_ui_0054aba0
// Address:  0x0054aba0 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:29:54.817Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054aba0
/*
 * Notes:
 * CGuiLevelUpScreen::AdjustSelectedStat increments or decrements the currently focused attribute bar (Body, Spirit, or Mind) by `nDelta` within valid point and range bounds, updates remaining level-up points, and refreshes the character summary display.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 1 stack arg `ret 0x4`, saved in `esi`): `CGuiLevelUpScreen*` containing `CGuiButton* m_pFocusedButton` at `+0x2C`, three `0x2C4`-byte buttons (`m_btnBody` at `+0x2990`, `m_btnSpirit` at `+0x2C54`, `m_btnMind` at `+0x2F18`), three `0x22C`-byte `CGuiStatBar` widgets (`m_barBody` at `+0x31DC`, `m_barSpirit` at `+0x3408`, `m_barMind` at `+0x3634`, each holding `int m_nMaxVal` at `+0x98` and `int m_nCurVal` at `+0x9C`), and `int m_nAvailablePoints` at `+0x41C8`.
 * - `nDelta` (`[esp+0x4]`, saved in `edi`): signed adjustment delta to apply to the focused stat.
 * 
 * Algorithm and Side Effects:
 * 1. If `nDelta > 0` and `m_nAvailablePoints < nDelta`, returns `0`.
 * 2. Matches `m_pFocusedButton` against `&m_btnBody`, `&m_btnSpirit`, or `&m_btnMind` (returning `0` if none match).
 * 3. Computes `nNew = bar.m_nCurVal + nDelta`. If `nNew > bar.m_nMaxVal` or `nNew < 2`, returns `0`.
 * 4. Animates the selected bar via `SetValueAnimated(nNew, 0.15f)` (`0x51f920`, `0x3e19999a`), deducts points via `AdjustAvailablePoints(-nDelta)` (`0x54a470`), invokes `RefreshCharacterSummary()` (`0x54a250`), and returns `1`.
 * 
 * Edge Cases and Compiler Details:
 * - MSVC 7.1 merges the identical `SetValueAnimated(nNew, 0.15f)` call across all three `else if` arms into a single shared block (`L41..L43`) fed by `lea ecx, [esi+barOffset]` and `eax = nNew`.
 */

struct CGuiButton {
    unsigned char m_pad00[0x2c4];
};

struct CGuiStatBar {
    unsigned char m_pad00[0x98];
    int m_nMaxVal;
    int m_nCurVal;
    unsigned char m_padA0[0x18c];

    void SetValueAnimated(int nValue, float fDuration);
};

void __cdecl RefreshCharacterSummary();

class CGuiLevelUpScreen {
public:
    unsigned char m_pad00[0x2c];
    CGuiButton* m_pFocusedButton;
    unsigned char m_pad30[0x2960];
    CGuiButton m_btnBody;
    CGuiButton m_btnSpirit;
    CGuiButton m_btnMind;
    CGuiStatBar m_barBody;
    CGuiStatBar m_barSpirit;
    CGuiStatBar m_barMind;
    unsigned char m_pad3860[0x968];
    int m_nAvailablePoints;

    void AdjustAvailablePoints(int nDelta);
    int AdjustSelectedStat(int nDelta);
};

int CGuiLevelUpScreen::AdjustSelectedStat(int nDelta) {
    if (nDelta > 0 && m_nAvailablePoints < nDelta) {
        return 0;
    }

    if (m_pFocusedButton == &m_btnBody) {
        int nNew = m_barBody.m_nCurVal + nDelta;
        if (nNew > m_barBody.m_nMaxVal || nNew < 2) {
            return 0;
        }
        m_barBody.SetValueAnimated(nNew, 0.15f);
    } else if (m_pFocusedButton == &m_btnSpirit) {
        int nNew = m_barSpirit.m_nCurVal + nDelta;
        if (nNew > m_barSpirit.m_nMaxVal || nNew < 2) {
            return 0;
        }
        m_barSpirit.SetValueAnimated(nNew, 0.15f);
    } else if (m_pFocusedButton == &m_btnMind) {
        int nNew = m_barMind.m_nCurVal + nDelta;
        if (nNew > m_barMind.m_nMaxVal || nNew < 2) {
            return 0;
        }
        m_barMind.SetValueAnimated(nNew, 0.15f);
    } else {
        return 0;
    }

    AdjustAvailablePoints(-nDelta);
    RefreshCharacterSummary();
    return 1;
}
