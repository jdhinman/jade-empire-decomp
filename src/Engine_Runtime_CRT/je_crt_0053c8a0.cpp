// Function: je_crt_0053c8a0
// Address:  0x0053c8a0 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:15:19.871Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053c8a0
/*
 * Notes:
 * Subsystem & Role:
 * UI panel visibility override CPanelSkills::SetVisible in UI_GUI_Menus.cpp. Delegates visibility state changes to the base CUIPanelBase::SetVisible implementation (0x0051B8C0) and immediately refreshes the skills panel layout and displayed entries via RefreshSkillDisplay (0x0053C7D0).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelSkills* panel instance (derived from CUIPanelBase).
 * - bVisible ([esp+0x04]): int visibility flag forwarded directly to CUIPanelBase::SetVisible.
 * 
 * Algorithm & Side Effects:
 * 1. Saves this in ESI and forwards bVisible to CUIPanelBase::SetVisible(bVisible).
 * 2. Reloads ECX from ESI and invokes RefreshSkillDisplay() to synchronize child widget states with the new visibility state, then returns (ret 0x4).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 preserves this across the two __thiscall invocations using ESI, matching all 9 instructions identically with zero stack delta.
 */

class CUIPanelBase {
public:
    void SetVisible(int bVisible);
};

class CPanelSkills : public CUIPanelBase {
public:
    void RefreshSkillDisplay();
    void SetVisible(int bVisible);
};

void CPanelSkills::SetVisible(int bVisible) {
    CUIPanelBase::SetVisible(bVisible);
    RefreshSkillDisplay();
}
