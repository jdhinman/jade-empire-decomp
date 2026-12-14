// Function: je_crt_00560e10
// Address:  0x00560e10 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:15:22.293Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560e10
/*
 * Notes:
 * Subsystem & Role:
 * UI panel visibility override CPanelMiniMap::SetVisible in the minimap/area-map UI subsystem. Forwards visibility changes to CUIPanelBase::SetVisible (0x0051B8C0) and triggers RefreshOverlay (0x0055F8C0) to keep overlay icons synchronized.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelMiniMap* panel instance (derived from CUIPanelBase).
 * - bVisible ([esp+0x04]): int visibility flag forwarded to the base class.
 * 
 * Algorithm & Side Effects:
 * 1. Saves this in ESI and invokes CUIPanelBase::SetVisible(bVisible).
 * 2. Reloads this into ECX and invokes RefreshOverlay(), then cleans the 4-byte stack argument via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * Matches the exact 9-instruction MSVC 7.1 /O2 __thiscall sequence with ESI preservation and zero stack delta.
 */

class CUIPanelBase {
public:
    void SetVisible(int bVisible);
};

class CPanelMiniMap : public CUIPanelBase {
public:
    void RefreshOverlay();
    void SetVisible(int bVisible);
};

void CPanelMiniMap::SetVisible(int bVisible) {
    CUIPanelBase::SetVisible(bVisible);
    RefreshOverlay();
}
