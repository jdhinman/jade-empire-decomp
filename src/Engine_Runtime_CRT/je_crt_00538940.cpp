// Function: je_crt_00538940
// Address:  0x00538940 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:03:21.607Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00538940
/*
 * Notes:
 * CGuiManagedControl::SetExtent (VA 0x00538940, 24 bytes) is a derived GUI control setter in the Jade Empire UI hierarchy that updates a control's 16-byte screen extent rectangle and immediately synchronizes its associated bounds/overlay helper.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the derived GUI control instance (`CGuiManagedControl`), which inherits from `CGuiControl`. The base control stores its 16-byte extent rectangle (`m_nLeft`, `m_nTop`, `m_nWidth`, `m_nHeight`) at offsets +0x04..+0x13 and holds a parent/manager reference at +0x28 plus an inner renderable/node pointer at +0x60.
 * - `pExtent` (`[esp+4]`, `const CGuiExtent*`): Pointer to the new 16-byte extent rectangle (`left, top, width, height`) to apply.
 * 
 * Algorithm and Side Effects:
 * 1. Calls `CGuiControl::SetExtent(pExtent)` (0x0051b8c0), which copies the four 32-bit extent fields into `this+0x04..+0x10` and propagates the updated dimensions into the control's inner geometry/renderable at `this+0x60`.
 * 2. Calls `CGuiManagedControl::UpdateBoundsOverlay()` (0x00538730), which queries the parent UI manager at `this+0x28` for the shared overlay/focus helper (slot/tag 0x5F), lazily registers it if absent, and if this control is the currently bound target, synchronizes the overlay geometry to match the updated extent at `this+0x04..+0x10`.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy`, `this` is preserved in `esi` across the first `__thiscall`, `pExtent` is loaded into `eax` and pushed before saving `esi`, and the function exits via `pop esi; ret 0x4`.
 */

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiControl {
public:
    void SetExtent(const CGuiExtent* pExtent);
};

class CGuiManagedControl : public CGuiControl {
public:
    void UpdateBoundsOverlay();
    void SetExtent(const CGuiExtent* pExtent);
};

void CGuiManagedControl::SetExtent(const CGuiExtent* pExtent) {
    CGuiControl::SetExtent(pExtent);
    UpdateBoundsOverlay();
}
