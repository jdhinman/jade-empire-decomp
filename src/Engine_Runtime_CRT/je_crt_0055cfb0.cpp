// Function: je_crt_0055cfb0
// Address:  0x0055cfb0 (338 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:40:32.513Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055cfb0
/*
 * Notes:
 * CPanelLevelUp::UpdateStatDisplay (__thiscall, this in ECX, 0 stack args) refreshes one attribute row on the level-up UI panel, updating text color, numeric stat labels, selection highlight alpha, and increase/decrease arrow button enabled bits.
 * 
 * Key struct offsets on this (CPanelLevelUp):
 * - +0x2c: void* m_pFocusedControl (compared against &m_controlStatRow at +0xae0)
 * - +0xbdc: float m_fHighlightAlpha (1.0f when focused, else 0.0f)
 * - +0xc98 / +0x1838: CGuiText m_labelStatValue / m_labelDerivedValue
 * - +0x31d8 / +0x33c8: button flag bitfields (bit 1 = enabled state for decrease/increase)
 * - +0x4d4c/+0x4d58/+0x4d64/+0x4d70: int m_nBaseStat, m_nBaseDerived, m_nAddedPoints, m_nAvailablePoints
 * - +0x4d84: ColorRGB m_colHighlight (12-byte float RGB vs global default color at 0x0075b8b8)
 * 
 * Behavior and codegen:
 * If m_nAddedPoints > 0, both labels receive m_colHighlight via CGuiText::SetColor (0x005276a0), else g_colDefaultStatText. Both labels use explicit CExoString(int) temporaries (0x00653650 / ~0x005a1a50, SEH states 0-1); storing m_nBaseDerived - (int)(m_nAddedPoints * -10.0f) in a local int matches the exact x87 fldcw/fistp/eax scheduling.
 */

struct ColorRGB
{
    float r;
    float g;
    float b;
};

class CExoString
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nMemPoolId;

    CExoString(int nValue);
    ~CExoString();
};

class CGuiText
{
public:
    void SetColor(const ColorRGB& col);
    void SetText(const CExoString& sText);
};

struct GuiControlFlags
{
    unsigned int m_bFlag0 : 1;
    unsigned int m_bEnabled : 1;

    inline void SetEnabled(int bEnabled) { m_bEnabled = bEnabled; }
};

extern ColorRGB g_colDefaultStatText;

class CPanelLevelUp
{
public:
    unsigned char m_pad00[0x2c];
    void* m_pFocusedControl;
    unsigned char m_pad30[0xae0 - 0x30];
    unsigned char m_controlStatRow[0xbdc - 0xae0];
    float m_fHighlightAlpha;
    unsigned char m_padbe0[0xc98 - 0xbe0];
    CGuiText m_labelStatValue;
    unsigned char m_padc99[0x1838 - 0xc99];
    CGuiText m_labelDerivedValue;
    unsigned char m_pad1839[0x31d8 - 0x1839];
    GuiControlFlags m_btnDecreaseFlags;
    unsigned char m_pad31dc[0x33c8 - 0x31dc];
    GuiControlFlags m_btnIncreaseFlags;
    unsigned char m_pad33cc[0x4d4c - 0x33cc];
    int m_nBaseStat;
    unsigned char m_pad4d50[0x4d58 - 0x4d50];
    int m_nBaseDerived;
    unsigned char m_pad4d5c[0x4d64 - 0x4d5c];
    int m_nAddedPoints;
    unsigned char m_pad4d68[0x4d70 - 0x4d68];
    int m_nAvailablePoints;
    unsigned char m_pad4d74[0x4d84 - 0x4d74];
    ColorRGB m_colHighlight;

    void UpdateStatDisplay();
};

void CPanelLevelUp::UpdateStatDisplay()
{
    if (m_nAddedPoints > 0)
    {
        m_labelStatValue.SetColor(m_colHighlight);
        m_labelDerivedValue.SetColor(m_colHighlight);
    }
    else
    {
        m_labelStatValue.SetColor(g_colDefaultStatText);
        m_labelDerivedValue.SetColor(g_colDefaultStatText);
    }

    m_labelStatValue.SetText(CExoString(m_nBaseStat + m_nAddedPoints));
    int nDerivedValue = m_nBaseDerived - (int)(m_nAddedPoints * -10.0f);
    m_labelDerivedValue.SetText(CExoString(nDerivedValue));

    int bCanDecrease = 0;
    int bCanIncrease = 0;
    if (m_pFocusedControl == &m_controlStatRow)
    {
        m_fHighlightAlpha = 1.0f;
        bCanIncrease = (m_nAvailablePoints > 0);
        bCanDecrease = (m_nAddedPoints > 0);
    }
    else
    {
        m_fHighlightAlpha = 0.0f;
    }

    m_btnDecreaseFlags.SetEnabled(bCanDecrease);
    m_btnIncreaseFlags.SetEnabled(bCanIncrease);
}
