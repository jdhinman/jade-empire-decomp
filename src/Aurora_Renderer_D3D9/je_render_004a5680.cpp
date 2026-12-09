// Function: je_render_004a5680
// Address:  0x004a5680 (200 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:06:29.301Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5680
/*
 * Notes:
 * CGameClock::Update (0x004a5680, 200 bytes) advances the engine's 64-bit microsecond game clock each frame, supporting both variable real-time stepping (with optional floating-point time scaling) and fixed-framerate deterministic stepping.
 * 
 * Parameters & Key Offsets:
 * - Takes float fTimeScale (time dilation multiplier, where 1.0f takes the unscaled fast path).
 * - CGameClock layout: int m_bFixedTimeStep (+0x00), int m_nFixedFrameRate (+0x04), uint64_t m_uCurrentTime (+0x08), uint64_t m_uLastRealTime (+0x10), uint64_t m_uPreviousTime (+0x18).
 * - Queries g_pExoBase->m_pTimers (+0x04)->GetHighResolutionTimer() (0x00653190) for a 64-bit microsecond timestamp in edx:eax.
 * 
 * Algorithm & Side Effects:
 * 1. Snapshots m_uPreviousTime = m_uCurrentTime.
 * 2. If m_bFixedTimeStep == 0, reads uNow from the high-resolution timer. When fTimeScale == 1.0f, adds (uNow - m_uLastRealTime) directly to m_uCurrentTime; otherwise scales the 64-bit delta by (uint64_t)(int64_t)(fTimeScale * 1000000.0f) and divides by 1000000ULL via __ftol2 (0x006b32a0), __allmul (0x006b2950), and __aulldiv (0x006b28e0). Updates m_uLastRealTime = uNow.
 * 3. Otherwise (fixed-step mode), advances m_uCurrentTime by (int64_t)(1000000 / m_nFixedFrameRate).
 * 
 * Codegen Notes:
 * Writing `if (m_bFixedTimeStep == 0) { ... } else { ... }` places the fixed-step `idiv` branch at the tail while keeping the real-time fast path inline, and MSVC 7.1 tail-duplicates the `m_uLastRealTime = uNow` store across the `fTimeScale == 1.0f` branches.
 */

#include "je_common.h"

struct CExoTimers {
    uint64_t GetHighResolutionTimer();
};

struct CExoBase {
    uint8_t m_pad00[0x04];
    CExoTimers* m_pTimers; // +0x04
};

extern CExoBase* g_pExoBase;

class CGameClock {
public:
    int m_bFixedTimeStep;       // +0x00
    int m_nFixedFrameRate;      // +0x04
    uint64_t m_uCurrentTime;    // +0x08
    uint64_t m_uLastRealTime;   // +0x10
    uint64_t m_uPreviousTime;   // +0x18

    void Update(float fTimeScale);
};

void CGameClock::Update(float fTimeScale) {
    m_uPreviousTime = m_uCurrentTime;
    if (m_bFixedTimeStep == 0) {
        uint64_t uNow = g_pExoBase->m_pTimers->GetHighResolutionTimer();
        if (fTimeScale == 1.0f) {
            m_uCurrentTime += (uNow - m_uLastRealTime);
        } else {
            uint64_t uDelta = uNow - m_uLastRealTime;
            uint64_t uScale = (uint64_t)(int64_t)(fTimeScale * 1000000.0f);
            m_uCurrentTime += (uDelta * uScale) / 1000000ULL;
        }
        m_uLastRealTime = uNow;
    } else {
        m_uCurrentTime += (int64_t)(1000000 / m_nFixedFrameRate);
    }
}
