// Function: je_ui_00571340
// Address:  0x00571340 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T02:56:29.321Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00571340
/*
 * Notes:
 * CHudPanel::Refresh refreshes a spinner-style HUD control. The panel keeps a raw integer value at +0xe04 and the CGuiSpinner sub-object at +0xd5c; the routine converts the raw value to float, halves it, truncates it back to int and hands it to the spinner setter through its thiscall entry, then publishes the interface scale of 1.0f through the global scale setter. It takes two integer arguments that are never read, which is why the epilogue is ret 8. The x87 sequence is the whole difficulty of the function: the truncating cast forces the compiler to install a modified FPU control word, so it stores the current word with fnstcw into a scratch slot, widens it with movzx, sets the round-toward-zero bits with or ah,0xc, loads it with fldcw, converts with fistp and finally restores the saved word; the restore reads the same slot shifted by the already pushed setter argument, so it appears as fldcw [esp+6] after push eax. Keeping that sequence between fild and fmul requires the multiply to be a compound assignment over a named float: a single expression lets the scheduler fill the slot right after fild with fmul instead. For mod work, the practical notes are the layout (+0xd5c spinner, +0xe04 raw value), the 0.5 display scale, and that the spinner setter is thiscall while the global scale setter is cdecl whose argument is cleaned together with the 8-byte scratch frame by add esp,0xc.
 */

#include "je_common.h"

struct CGuiSpinner
{
    char m_aData[4];
    void SetValue(int nValue);
};

void SetInterfaceScale(float fScale);

struct CHudPanel
{
    char        m_aData0[0xd5c];
    CGuiSpinner m_Spinner;
    char        m_aData1[0xe04 - 0xd60];
    int         m_nRawValue;

    void Refresh(int nUnused0, int nUnused1);
};

void CHudPanel::Refresh(int nUnused0, int nUnused1)
{
    float v = (float)m_nRawValue;
    v *= 0.5f;
    m_Spinner.SetValue((int)v);
    SetInterfaceScale(1.0f);
}
