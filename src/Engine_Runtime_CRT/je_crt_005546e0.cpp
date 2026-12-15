// Function: je_crt_005546e0
// Address:  0x005546e0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:47:41.907Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005546e0
/*
 * Notes:
 * Role & Subsystem:
 * CGuiStatusMeter::InitializeMeter configures a composite HUD/GUI meter widget consisting of an icon/portrait texture control and a paired progress bar (e.g., health, focus, chi, or boss status meter). It binds the icon texture resource and initializes the bar to full capacity.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CGuiStatusMeter* containing:
 *   - m_icon (CGuiIcon, offset 0x1c4, size 0x100): embedded icon/texture control storing a 16-byte CResRef at internal offset 0x40.
 *   - m_progressBar (CGuiProgressBar, offset 0x2c4): embedded progress bar control storing m_nMaxValue at +0x98 and m_nCurrentValue at +0x9c.
 * - resRef (CResRef, 16 bytes passed by value at [esp+0x4]..[esp+0x13]): texture resource reference for the icon.
 * - nReserved (int, 4 bytes at [esp+0x14]): unused parameter (or trailing field of an extended resource-ref wrapper).
 * - nMaxValue (int, 4 bytes at [esp+0x18]): initial maximum and current fill value for the progress bar. Total stack args = 0x18 bytes (callee-cleaned via ret 0x18).
 * 
 * Algorithm & Side Effects:
 * 1. Calls m_icon.SetResRef(resRef, 0) (at 0x526b70) passing the address of the by-value CResRef on the stack and bForce = 0 so unchanged textures are skipped.
 * 2. Calls m_progressBar.SetMaxValue(nMaxValue) (at 0x51f8f0) to update the bar's upper bound (if non-negative and changed) and trigger its layout/redraw callback.
 * 3. Calls m_progressBar.SetCurrentValue(nMaxValue, 0) (at 0x51f920) to set the bar's current fill level to full (clamped to [0, m_nMaxValue]) with immediate/non-animated flag 0.
 * 
 * Edge Cases & Invariants:
 * Negative nMaxValue values are ignored by SetMaxValue and clamped to 0 by SetCurrentValue.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy), __thiscall preserves this in ESI and caches nMaxValue in EDI, computes &m_icon via lea ecx, [esi+0x1c4], then advances ESI in-place via add esi, 0x2c4 to reuse it as the this pointer for both consecutive m_progressBar calls before pop edi; pop esi; ret 0x18.
 */

#include "je_common.h"

class CGuiIcon {
public:
    uint8_t m_data[0x100];
    void SetResRef(const CResRef& resRef, int bForce);
};

class CGuiProgressBar {
public:
    void SetMaxValue(int nMaxValue);
    void SetCurrentValue(int nValue, int bImmediate);
};

class CGuiStatusMeter {
public:
    uint8_t m_pad00[0x1c4];
    CGuiIcon m_icon;
    CGuiProgressBar m_progressBar;

    void InitializeMeter(CResRef resRef, int nReserved, int nMaxValue);
};

void CGuiStatusMeter::InitializeMeter(CResRef resRef, int nReserved, int nMaxValue) {
    m_icon.SetResRef(resRef, 0);
    m_progressBar.SetMaxValue(nMaxValue);
    m_progressBar.SetCurrentValue(nMaxValue, 0);
}
