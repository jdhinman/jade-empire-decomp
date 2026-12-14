// Function: je_crt_0054ff40
// Address:  0x0054ff40 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:26:13.588Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054ff40
/*
 * Notes:
 * Subsystem & Role:
 * HUD panel visibility override CPanelHud::SetVisible. Invokes the panel-specific pre-visibility hook OnVisibilityChanging(bVisible) (0x0054FED0) and then forwards bVisible to the base CUIDialogBase::SetVisible implementation (0x0051C9C0).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelHud* panel instance (derived from CUIDialogBase).
 * - bVisible ([esp+0x0C] after saves): int visibility flag forwarded to both callees.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves this in ESI and bVisible in EDI.
 * 2. Calls OnVisibilityChanging(bVisible) on this, restores ECX from ESI, and calls CUIDialogBase::SetVisible(bVisible).
 * 3. Restores EDI/ESI and returns via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * Matches all 12 instructions of the MSVC 7.1 /O2 two-call __thiscall wrapper with ESI/EDI preservation and zero stack delta.
 */

class CUIDialogBase {
public:
    void SetVisible(int bVisible);
};

class CPanelHud : public CUIDialogBase {
public:
    void OnVisibilityChanging(int bVisible);
    void SetVisible(int bVisible);
};

void CPanelHud::SetVisible(int bVisible) {
    OnVisibilityChanging(bVisible);
    CUIDialogBase::SetVisible(bVisible);
}
