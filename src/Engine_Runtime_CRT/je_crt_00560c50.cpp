// Function: je_crt_00560c50
// Address:  0x00560c50 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:15:21.088Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560c50
/*
 * Notes:
 * Subsystem & Role:
 * UI panel visibility override CPanelWorldMap::SetVisible in the world-map UI subsystem. Calls the base CUIPanelBase::SetVisible method (0x0051B8C0) to apply the visibility transition, then invokes RefreshMapMarkers (0x0055EFE0) to update location markers and map state.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelWorldMap* panel instance (derived from CUIPanelBase).
 * - bVisible ([esp+0x04]): int visibility flag passed to CUIPanelBase::SetVisible.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves this in ESI and calls CUIPanelBase::SetVisible(bVisible).
 * 2. Restores ECX from ESI and calls RefreshMapMarkers() to rebuild/reposition world-map pins, then returns (ret 0x4).
 * 
 * Compiler Codegen Notes:
 * Standard two-call __thiscall wrapper compiled by MSVC 7.1 /O2 with single callee-saved register ESI and ret 0x4 across all 9 instructions.
 */

class CUIPanelBase {
public:
    void SetVisible(int bVisible);
};

class CPanelWorldMap : public CUIPanelBase {
public:
    void RefreshMapMarkers();
    void SetVisible(int bVisible);
};

void CPanelWorldMap::SetVisible(int bVisible) {
    CUIPanelBase::SetVisible(bVisible);
    RefreshMapMarkers();
}
