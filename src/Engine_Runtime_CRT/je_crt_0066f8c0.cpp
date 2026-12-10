// Function: je_crt_0066f8c0
// Address:  0x0066f8c0 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:25:59.268Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066f8c0
/*
 * Notes:
 * Subsystem: Session / Module State Transition Controller (Engine_Runtime_CRT.cpp).
 * Role: Checks whether the controller's current 16-bit state differs from its target state, dispatches a transition packet (`0x13ec` or `m_wAltState` when current state is `0xc1c`) if not already busy, and clears the transition timer while staging the pending state.
 * 
 * Parameters & Key Struct Offsets (`CSessionController*` in `ecx`):
 * - `+0x2a8`: `unsigned short m_wCurrentState` (active state code; checked against `0xc1c` / `3100`).
 * - `+0x2aa`: `unsigned short m_wPendingState` (updated with `m_wTargetState` when still mismatched after transition processing).
 * - `+0x2f0`: `unsigned short m_wTargetState` (desired state code).
 * - `+0x2f2`: `unsigned short m_wAltState` (alternate transition code sent when `bAllowAltOnly != 0 && m_wCurrentState == 0xc1c`).
 * - `+0x308`: `int m_nTimer` (cleared to `0` when `!m_bTransitionBusy`).
 * - `+0x30c`: `int m_bTransitionBusy` (guards both transition dispatch and timer/pending-state update).
 * - `bAllowAltOnly` (`[esp+0x4]`): when `0`, unconditionally sends `0x13ec` (`5100`); when non-zero, only dispatches if `m_wCurrentState == 0xc1c`.
 * 
 * Algorithm & Compiler Codegen Details:
 * Returns early if `m_wCurrentState == m_wTargetState`. If `m_bTransitionBusy == 0`, either sends `SendTransition(0, 0x13ec)` (`0x66cfa0`) when `bAllowAltOnly == 0` or `SendTransition(0, m_wAltState)` when `m_wCurrentState == 0xc1c`, sharing the tail call to `ProcessTransition()` (`0x66e720`). Re-checks `m_bTransitionBusy == 0` afterward; if still idle, resets `m_nTimer = 0` and copies `m_wTargetState` into `m_wPendingState` if it still differs from `m_wCurrentState`. Modders debugging area/session state transitions can log state codes `0x13ec` and `0xc1c` via `SendTransition`.
 */

class CSessionController {
public:
    unsigned char m_pad00[0x2a8];
    unsigned short m_wCurrentState;   // +0x2a8
    unsigned short m_wPendingState;   // +0x2aa
    unsigned char m_pad2ac[0x44];
    unsigned short m_wTargetState;    // +0x2f0
    unsigned short m_wAltState;       // +0x2f2
    unsigned char m_pad2f4[0x14];
    int m_nTimer;                     // +0x308
    int m_bTransitionBusy;            // +0x30c

    void SendTransition(int nFlags, unsigned short wCode);
    void ProcessTransition();
    void UpdateStateTransition(int bAllowAltOnly);
};

void CSessionController::UpdateStateTransition(int bAllowAltOnly) {
    if (m_wCurrentState != m_wTargetState) {
        if (m_bTransitionBusy == 0) {
            if (bAllowAltOnly == 0) {
                SendTransition(0, 0x13ec);
                ProcessTransition();
            } else if (m_wCurrentState == 0xc1c) {
                SendTransition(0, m_wAltState);
                ProcessTransition();
            }
        }
        unsigned short wTarget = m_wTargetState;
        if (m_bTransitionBusy == 0) {
            m_nTimer = 0;
            if (wTarget != m_wCurrentState) {
                m_wPendingState = wTarget;
            }
        }
    }
}
