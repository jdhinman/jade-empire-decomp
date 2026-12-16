// Function: je_render_00417770
// Address:  0x00417770 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:11:45.186Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00417770
/*
 * Notes:
 * CCombatCamera::ActivatePreserveAngles (VA 0x00417770, 8 bytes, Aurora_Renderer_D3D9.cpp) is a zero-argument convenience/virtual wrapper in Jade Empire's combat camera controller that activates the combat camera mode while preserving the camera's current yaw/pitch/distance angles by forwarding directly to CCombatCamera::Activate(int32_t bKeepAngles) at 0x00417420 with bKeepAngles = 1.
 * 
 * Calling Convention & Registers: Standard x86 __thiscall member method (this in ECX, 0 stack arguments, 0-byte local stack frame, void return). Preserves ECX across entry directly into the callee, which takes one 32-bit stack parameter and cleans its own stack via ret 0x4.
 * 
 * Callee & Subsystem Context:
 * - Callee: je_render_00417420 (CCombatCamera::Activate(int32_t bKeepAngles), 503 bytes): clears m_pStateData->m_nState (+0xC4->+0x0C), marks m_bActive (+0x78) = 1, sets m_fTransitionTime (+0x80) = 0.35f, calls InitCamera(1), snapshots yaw/pitch/distance (+0x98..+0xA0 -> +0xA8..+0xB0), skips ResetAngles(2, 1, 0) because bKeepAngles == 1, resets target offset/last position, queries base FOV, and snapshots area creature occlusion alpha values into CCreature::m_fSavedAlpha (+0x59C).
 * - No direct static callers appear in the binary, consistent with a vtable-dispatched camera-mode entry point.
 * 
 * Edge Cases & Invariants: Passes constant 1 so the camera transitions smoothly into combat mode without snapping yaw/pitch or clamping m_fZoomRate on negative pitch; assumes a valid CCombatCamera* in ECX.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale:
 * Calling a 1-argument __thiscall member function Activate(1) from a 0-argument void __thiscall wrapper avoids any ECX reload (this is already in ECX) and avoids any caller-side add esp, 4 (callee cleans the 4-byte argument via ret 0x4), producing push 0x1; call <rel>; ret — an exact 3-instruction, 8-byte match.
 */

#include "je_common.h"

class CCombatCamera {
public:
    void Activate(int32_t bKeepAngles);
    void ActivatePreserveAngles();
};

void CCombatCamera::ActivatePreserveAngles() {
    Activate(1);
}
