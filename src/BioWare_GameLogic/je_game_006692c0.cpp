// Function: je_game_006692c0
// Address:  0x006692c0 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:05:20.502Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006692c0
/*
 * Notes:
 * CAnimationStateController::SetDesiredAnimation(uint16_t nAnimId) records a requested animation ID and, if the controller is not locked, dead, or waiting on active transition/hold timers, queues it as the next animation when it differs from the currently playing animation.
 * 
 * Parameters and object layout (this in ECX, __thiscall, 1 stack argument, ret 0x4):
 * - nAnimId (uint16_t, [esp + 0x4]): 16-bit animation state/ID to request.
 * - [this + 0x2a8]: m_nCurrentAnimation (uint16_t), currently active animation ID.
 * - [this + 0x2aa]: m_nNextAnimation (uint16_t), queued next animation ID written on transition.
 * - [this + 0x2f0]: m_nDesiredAnimation (uint16_t), unconditionally updated to nAnimId on entry.
 * - [this + 0x2f2]: m_nLockedAnimation (uint16_t), animation ID that blocks automatic transitions while active.
 * - [this + 0x308]: m_nTransitionTimer (int), must be 0 to allow immediate transition; explicitly reset to 0 on the transition path.
 * - [this + 0x30c]: m_nHoldTimer (int), must be 0 to allow immediate transition.
 * 
 * Algorithm and side effects:
 * 1. Stores nAnimId into m_nDesiredAnimation ([this + 0x2f0]).
 * 2. Checks four guard conditions: m_nCurrentAnimation != 0x24b8 (9400, special non-interruptible/dead animation state), m_nCurrentAnimation != m_nLockedAnimation, m_nTransitionTimer == 0, and m_nHoldTimer == 0.
 * 3. If all guards pass, writes 0 to m_nTransitionTimer and, if nAnimId != m_nCurrentAnimation, writes nAnimId to m_nNextAnimation ([this + 0x2aa]).
 * 
 * Edge cases and codegen notes:
 * - Leaf function using only caller-saved registers (AX, DX, ECX) with no stack frame.
 * - Under MSVC 7.1 (/O2 /Oy), the load and compare of m_nCurrentAnimation against 0x24b8 are scheduled ahead of storing nAnimId into m_nDesiredAnimation, and the explicit store of 0 to m_nTransitionTimer is preserved right before the final je branch.
 */

#include "je_common.h"

class CAnimationStateController {
public:
    uint8_t m_pad00[0x2a8];
    uint16_t m_nCurrentAnimation;
    uint16_t m_nNextAnimation;
    uint8_t m_pad2ac[0x44];
    uint16_t m_nDesiredAnimation;
    uint16_t m_nLockedAnimation;
    uint8_t m_pad2f4[0x14];
    int m_nTransitionTimer;
    int m_nHoldTimer;

    void SetDesiredAnimation(uint16_t nAnimId);
};

void CAnimationStateController::SetDesiredAnimation(uint16_t nAnimId) {
    m_nDesiredAnimation = nAnimId;
    if (m_nCurrentAnimation != 0x24b8 &&
        m_nCurrentAnimation != m_nLockedAnimation &&
        m_nTransitionTimer == 0 &&
        m_nHoldTimer == 0) {
        m_nTransitionTimer = 0;
        if (nAnimId != m_nCurrentAnimation) {
            m_nNextAnimation = nAnimId;
        }
    }
}
