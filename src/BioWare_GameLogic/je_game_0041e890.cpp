// Function: je_game_0041e890
// Address:  0x0041e890 (251 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:14:18.138Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041e890
/*
 * Notes:
 * Subsystem & Role:
 * Aurora camera shake timer & offset updater (`CCameraShake::UpdateShake`). Converts the frame delta time from seconds to milliseconds, drains any pending start delay, clears the shake state when the remaining duration expires, and otherwise computes randomized vertical and horizontal shake offsets modulated by trigonometric envelope factors.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `esi`): `CCameraShake` controller.
 *   - `+0x14`: `int m_nActive` (cleared to `0` on expiration).
 *   - `+0x18`: `int m_nDelayMs` (startup delay countdown in ms).
 *   - `+0x1C`: `int m_nRemainingMs` (remaining shake duration in ms).
 *   - `+0x20`: `float m_fOffsetX` (horizontal offset output).
 *   - `+0x24`: `float m_fOffsetY` (vertical offset output).
 * - `fDeltaSec` (`[esp+0x8]` after `push ecx; push esi`): frame delta in seconds (`ret 0x4`).
 * 
 * Algorithm & Side Effects:
 * 1. Converts `nDeltaMs = (int)(fDeltaSec * 1000.0f)`.
 * 2. If `m_nRemainingMs > 0`:
 *    - Drains `m_nDelayMs` by `nDeltaMs` first (carrying any surplus into `nDeltaMs` once `m_nDelayMs` hits `0`).
 *    - Once `m_nDelayMs == 0`, if `m_nRemainingMs <= nDeltaMs`, zeros `m_nRemainingMs`, `m_nActive`, `m_fOffsetY`, and `m_fOffsetX` and returns.
 *    - Otherwise computes `fAmp = (cos(2*PI * m_nRemainingMs / m_nRemainingMs) + 1.0f) * sin(m_nRemainingMs * 0.20943952f) * 0.34906584f` (note: original engine divides `m_nRemainingMs` by itself in the cosine term), sets `m_fOffsetY` and `m_fOffsetX` to `((rand() + 1) % 2 - 1) * fAmp`, and subtracts `nDeltaMs` from `m_nRemainingMs`.
 * 
 * Compiler Codegen Details:
 * - Casting `(float)m_nRemainingMs` directly inline (rather than caching in a local `fRem`) produces `fld 6.2831855f; fmul st, st(1); fdiv st, st(1)` along with MSVC's inline `fnstcw/fldcw/fistp` float-to-int truncation and signed `% 2` bit-trick.
 */

#include <math.h>
#include <stdlib.h>

class CCameraShake {
public:
    unsigned char m_pad00[0x14];
    int m_nActive;
    int m_nDelayMs;
    int m_nRemainingMs;
    float m_fOffsetX;
    float m_fOffsetY;

    void UpdateShake(float fDeltaSec);
};

void CCameraShake::UpdateShake(float fDeltaSec) {
    int nDeltaMs = (int)(fDeltaSec * 1000.0f);
    if (m_nRemainingMs > 0) {
        if (m_nDelayMs > 0) {
            if (m_nDelayMs <= nDeltaMs) {
                nDeltaMs -= m_nDelayMs;
                m_nDelayMs = 0;
            } else {
                m_nDelayMs -= nDeltaMs;
            }
        }
        if (m_nDelayMs == 0) {
            if (m_nRemainingMs <= nDeltaMs) {
                m_nRemainingMs = 0;
                m_nActive = 0;
                m_fOffsetY = 0.0f;
                m_fOffsetX = 0.0f;
                return;
            }
            float fAmp = ((float)cos(6.2831855f * (float)m_nRemainingMs / (float)m_nRemainingMs) + 1.0f) * (float)sin((float)m_nRemainingMs * 0.20943952f) * 0.34906584f;
            m_fOffsetY = (float)((rand() + 1) % 2 - 1) * fAmp;
            int nSignX = (rand() + 1) % 2 - 1;
            m_nRemainingMs -= nDeltaMs;
            m_fOffsetX = (float)nSignX * fAmp;
        }
    }
}
