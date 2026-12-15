// Function: je_crt_0055d270
// Address:  0x0055d270 (338 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:41:06.059Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055d270
/*
 * Notes:
 * CGuiLevelUpPanel::UpdateStatDisplay refreshes a character attribute row on the level-up GUI panel, updating label colors, formatted stat and derived-stat values, row highlight alpha, and increment/decrement arrow visibility.
 * 
 * Parameters & Layout:
 * - `__thiscall` method taking 0 stack arguments (`ret`).
 * - `CGuiLevelUpPanel` fields:
 *   - +0x002C: `void* m_pFocusedControl`
 *   - +0x0EC0: `CGuiRowControl m_statRowControl` (`float m_fHighlightAlpha` at +0xFC -> panel +0xFBC)
 *   - +0x1078: `CGuiTextLabel m_statValueLabel`
 *   - +0x1C18: `CGuiTextLabel m_derivedValueLabel`
 *   - +0x3998: `CGuiArrowControl m_decArrowControl` (size 0x1F0, bitfield bit 1 = `m_bVisible`)
 *   - +0x3B88: `CGuiArrowControl m_incArrowControl` (size 0x1F0, bitfield bit 1 = `m_bVisible`)
 *   - +0x4D54: `int m_nBaseStat`
 *   - +0x4D60: `int m_nBaseDerived`
 *   - +0x4D6C: `int m_nAddedPoints`
 *   - +0x4D70: `int m_nRemainingPoints`
 *   - +0x4D84: `SGuiColor m_highlightColor`
 * 
 * Algorithm & Side Effects:
 * - Sets both `m_statValueLabel` and `m_derivedValueLabel` colors to `m_highlightColor` if `m_nAddedPoints > 0`, otherwise to `g_defaultStatColor`.
 * - Formats `m_nBaseStat + m_nAddedPoints` and `m_nBaseDerived - (int)(m_nAddedPoints * -10.0f)` into temporary 12-byte `CExoString` values (EH states 0 and 1) and applies them via `SetText`.
 * - If `m_pFocusedControl == &m_statRowControl`, sets `m_fHighlightAlpha = 1.0f`, `bCanInc = (m_nRemainingPoints > 0)`, and `bCanDec = (m_nAddedPoints > 0)`; otherwise sets `m_fHighlightAlpha = 0.0f` with both arrows hidden.
 * - Writes `bCanDec` and `bCanInc` to bit 1 (`m_bVisible`) of the two arrow controls via `SetVisible`.
 * 
 * Compiler Codegen Notes:
 * - Compiled with `/G7`, which inlines the x87 `fnstcw`/`fldcw`/`fistp` float-to-int truncation sequence for `(int)(m_nAddedPoints * -10.0f)`.
 * - Storing `nDerived` in a local and setting `m_bVisible` through inline `SetVisible(int)` reproduces exact register assignment (`eax` vs `edx`) and bitfield `xor` scheduling.
 */

struct SGuiColor {
    float r, g, b, a;
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nMemoryTag;

    CExoString(int nValue);
    ~CExoString();
};

class CGuiTextLabel {
public:
    unsigned char m_pad00[0x100];

    void SetColor(const SGuiColor& color);
    void SetText(const CExoString& sText);
};

class CGuiRowControl {
public:
    unsigned char m_pad00[0xfc];
    float m_fHighlightAlpha;
};

class CGuiArrowControl {
public:
    unsigned int m_bEnabled : 1;
    unsigned int m_bVisible : 1;
    unsigned char m_pad04[0x1f0 - 0x4];

    void SetVisible(int bVis) { m_bVisible = bVis; }
};

extern SGuiColor g_defaultStatColor;

class CGuiLevelUpPanel {
public:
    unsigned char m_pad00[0x2c];
    void* m_pFocusedControl;
    unsigned char m_pad30[0xec0 - 0x30];
    CGuiRowControl m_statRowControl;
    unsigned char m_padfc0[0x1078 - 0xfc0];
    CGuiTextLabel m_statValueLabel;
    unsigned char m_pad1178[0x1c18 - 0x1178];
    CGuiTextLabel m_derivedValueLabel;
    unsigned char m_pad1d18[0x3998 - 0x1d18];
    CGuiArrowControl m_decArrowControl;
    CGuiArrowControl m_incArrowControl;
    unsigned char m_pad3d78[0x4d54 - 0x3d78];
    int m_nBaseStat;
    unsigned char m_pad4d58[0x4d60 - 0x4d58];
    int m_nBaseDerived;
    unsigned char m_pad4d64[0x4d6c - 0x4d64];
    int m_nAddedPoints;
    int m_nRemainingPoints;
    unsigned char m_pad4d74[0x4d84 - 0x4d74];
    SGuiColor m_highlightColor;

    void UpdateStatDisplay();
};

void CGuiLevelUpPanel::UpdateStatDisplay() {
    if (m_nAddedPoints > 0) {
        m_statValueLabel.SetColor(m_highlightColor);
        m_derivedValueLabel.SetColor(m_highlightColor);
    } else {
        m_statValueLabel.SetColor(g_defaultStatColor);
        m_derivedValueLabel.SetColor(g_defaultStatColor);
    }

    m_statValueLabel.SetText(CExoString(m_nBaseStat + m_nAddedPoints));
    int nDerived = m_nBaseDerived - (int)(m_nAddedPoints * -10.0f);
    m_derivedValueLabel.SetText(CExoString(nDerived));

    int bCanDec = 0;
    int bCanInc = 0;
    if (m_pFocusedControl == &m_statRowControl) {
        m_statRowControl.m_fHighlightAlpha = 1.0f;
        bCanInc = (m_nRemainingPoints > 0);
        bCanDec = (m_nAddedPoints > 0);
    } else {
        m_statRowControl.m_fHighlightAlpha = 0.0f;
    }

    m_decArrowControl.SetVisible(bCanDec);
    m_incArrowControl.SetVisible(bCanInc);
}
