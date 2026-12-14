// Function: je_ui_00520380
// Address:  0x00520380 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:41:56.785Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00520380
/*
 * Notes:
 * Role & Subsystem:
 * Animation snap/completion helper (CGuiAnimatedPanel::SnapToTarget) in the BioWare Aurora GUI menu subsystem (UI_GUI_Menus.cpp). Immediately completes an in-progress 2D transition by setting the animation timer to the inactive sentinel -1.0f and snapping both current coordinates to their target values.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the owning CGuiAnimatedPanel instance.
 *   - Offset +0x534 (m_fAnimTimer): Float transition timer; -1.0f (IEEE-754 0xbf800000) marks the transition inactive.
 *   - Offset +0x538 (m_fCurrentX): Current interpolated X position/value.
 *   - Offset +0x53c (m_fTargetX): Target X position/value.
 *   - Offset +0x540 (m_fCurrentY): Current interpolated Y position/value.
 *   - Offset +0x544 (m_fTargetY): Target Y position/value.
 * 
 * Algorithm & Side Effects:
 * Writes -1.0f to m_fAnimTimer, copies m_fTargetX into m_fCurrentX, and copies m_fTargetY into m_fCurrentY. Pure leaf method with no external calls or side effects beyond updating the five float fields.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) treats the float copies as 32-bit integer register transfers to avoid x87 FPU overhead: preloads [ecx+0x53c] into EAX and [ecx+0x544] into EDX, stores immediate 0xbf800000 into [ecx+0x534], then stores EAX into [ecx+0x538] and EDX into [ecx+0x540] before ret.
 */

class CGuiAnimatedPanel {
public:
    unsigned char m_pad00[0x534];
    float m_fAnimTimer;
    float m_fCurrentX;
    float m_fTargetX;
    float m_fCurrentY;
    float m_fTargetY;

    void SnapToTarget();
};

void CGuiAnimatedPanel::SnapToTarget() {
    m_fAnimTimer = -1.0f;
    m_fCurrentX = m_fTargetX;
    m_fCurrentY = m_fTargetY;
}
