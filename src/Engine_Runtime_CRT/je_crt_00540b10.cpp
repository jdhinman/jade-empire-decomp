// Function: je_crt_00540b10
// Address:  0x00540b10 (200 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:52:33.087Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00540b10
/*
 * Notes:
 * Member function CGuiStatusBarsPanel::UpdateStatBars() in the GUI subsystem (0x00540b10, 200 bytes, __thiscall, 0x0c-byte local frame).
 * 
 * Role and Algorithm:
 * Refreshes the three character attribute progress bars (Health/Body at offset 0x30C0, Chi/Spirit at 0x32EC, Focus/Mind at 0x3518, each a 0x22C-byte CGuiProgressBar). If the global flag g_bUseCompactStatBars (0x0076c590) is non-zero, it tail-calls UpdateCompactStatBars() (0x0053ff80) and returns immediately.
 * Otherwise, it caches the three current integer stat values from offsets 0xAD0 (m_nHealthValue), 0xCC0 (m_nChiValue), and 0xEB0 (m_nFocusValue) in local variables, computes the total allocated attribute pool above the base minimum of 2 per stat as nPool = (nFocus - 2) + (nChi - 2) + (nHealth - 2), and sets each bar's maximum to nPool + 2 via SetMaxValue (0x0051f8f0). It then resets all three bars to 0 with 0.0f transition time via SetCurrentValue (0x0051f920) before animating them to their cached values (nHealth, nChi, nFocus) over 1.0f seconds.
 * 
 * Compiler Codegen Notes:
 * Passing nPool + 2 separately to all three SetMaxValue calls causes MSVC 7.1 to lower nPool first via lea edi, [edx+eax-6] and then CSE the repeated +2 via add edi, 2, rather than folding -6+2 into -4. Caching the three stat members into locals produces the 0x0c-byte stack spill frame across the nine progress-bar calls.
 */

extern int g_bUseCompactStatBars;

class CGuiProgressBar {
public:
    unsigned char m_pad00[0x22c];

    void SetMaxValue(int nMax);
    void SetCurrentValue(int nValue, float fLerpTime);
};

class CGuiStatusBarsPanel {
public:
    unsigned char m_pad00[0xad0];
    int m_nHealthValue;
    unsigned char m_padAD4[0x1ec];
    int m_nChiValue;
    unsigned char m_padCC4[0x1ec];
    int m_nFocusValue;
    unsigned char m_padEB4[0x220c];
    CGuiProgressBar m_HealthBar;
    CGuiProgressBar m_ChiBar;
    CGuiProgressBar m_FocusBar;

    void UpdateCompactStatBars();
    void UpdateStatBars();
};

void CGuiStatusBarsPanel::UpdateStatBars() {
    if (g_bUseCompactStatBars) {
        UpdateCompactStatBars();
        return;
    }

    int nHealth = m_nHealthValue;
    int nChi = m_nChiValue;
    int nFocus = m_nFocusValue;
    int nPool = (nFocus - 2) + (nChi - 2) + (nHealth - 2);

    m_HealthBar.SetMaxValue(nPool + 2);
    m_ChiBar.SetMaxValue(nPool + 2);
    m_FocusBar.SetMaxValue(nPool + 2);

    m_HealthBar.SetCurrentValue(0, 0.0f);
    m_ChiBar.SetCurrentValue(0, 0.0f);
    m_FocusBar.SetCurrentValue(0, 0.0f);

    m_HealthBar.SetCurrentValue(nHealth, 1.0f);
    m_ChiBar.SetCurrentValue(nChi, 1.0f);
    m_FocusBar.SetCurrentValue(nFocus, 1.0f);
}
