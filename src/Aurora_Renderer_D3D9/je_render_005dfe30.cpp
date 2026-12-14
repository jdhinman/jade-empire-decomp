// Function: je_render_005dfe30
// Address:  0x005dfe30 (217 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:11:53.363Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dfe30
/*
 * Notes:
 * Subsystem & Role:
 * Aurora renderer alpha-fade animation updater (`CAurFadeNode::UpdateFade`). Advances an active `SFadeTransition` timer by `fDeltaTime`, frees and clears the transition once its duration elapses, otherwise interpolates `m_fAlpha` between `m_fStartValue` and `m_fEndValue` using one of four easing curves (linear, cosine S-curve, cosine ease-in, or sine ease-out), and always delegates to `CAurNodeBase::UpdateAnimation(fDeltaTime)`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `esi`): `CAurFadeNode` (derived from `CAurNodeBase`).
 *   - `+0x29C`: `float m_fAlpha` (interpolated output alpha).
 *   - `+0x2A0`: `SFadeTransition* m_pFade`.
 * - `SFadeTransition`: `m_fDuration` (`+0x00`), `m_fElapsed` (`+0x04`), `m_fStartValue` (`+0x08`), `m_fEndValue` (`+0x0C`), `m_nEaseMode` (`+0x10`).
 * - `fDeltaTime` (`[esp+0x8]` after `push esi`): elapsed frame time in seconds (`ret 0x4`).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_pFade != NULL`, increments `m_pFade->m_fElapsed += fDeltaTime`.
 * 2. If `m_fElapsed > m_fDuration`, deletes `m_pFade` (`0x6B2306`) and sets `m_pFade = NULL`.
 * 3. Otherwise computes normalized progress `fT = m_fElapsed / m_fDuration` and remaps it by `m_nEaseMode`:
 *    - `0`: linear (`fT`).
 *    - `1`: cosine S-curve (`1.0f - (cos(fT * PI) + 1.0f) * 0.5f`).
 *    - `2`: ease-in (`1.0f - cos(fT * PI/2)`).
 *    - `3`: ease-out (`sin(fT * PI/2)`).
 *    Then sets `m_fAlpha = (1.0f - fT) * m_fStartValue + fT * m_fEndValue`.
 * 4. Always calls `CAurNodeBase::UpdateAnimation(fDeltaTime)` (`0x610BD0`).
 * 
 * Compiler Codegen Details:
 * - Using an `if / else if` chain avoids a switch jump table, while placing a single `CAurNodeBase::UpdateAnimation(fDeltaTime)` at the bottom lets MSVC tail-duplicate it into all three exits with identical `eax` register allocation and `/Oi` x87 `fcos`/`fsin` intrinsics.
 */

#include <math.h>

struct SFadeTransition {
    float m_fDuration;
    float m_fElapsed;
    float m_fStartValue;
    float m_fEndValue;
    int m_nEaseMode;
};

class CAurNodeBase {
public:
    void UpdateAnimation(float fDeltaTime);
};

class CAurFadeNode : public CAurNodeBase {
public:
    unsigned char m_pad00[0x29C];
    float m_fAlpha;
    SFadeTransition* m_pFade;

    void UpdateFade(float fDeltaTime);
};

void CAurFadeNode::UpdateFade(float fDeltaTime) {
    if (m_pFade != 0) {
        m_pFade->m_fElapsed += fDeltaTime;
        if (m_pFade->m_fElapsed > m_pFade->m_fDuration) {
            delete m_pFade;
            m_pFade = 0;
        } else {
            int nMode = m_pFade->m_nEaseMode;
            float fT = m_pFade->m_fElapsed / m_pFade->m_fDuration;
            if (nMode == 0) {
                m_fAlpha = (1.0f - fT) * m_pFade->m_fStartValue + fT * m_pFade->m_fEndValue;
            } else if (nMode == 1) {
                fT = 1.0f - ((float)cos(fT * 3.1415927f) + 1.0f) * 0.5f;
                m_fAlpha = (1.0f - fT) * m_pFade->m_fStartValue + fT * m_pFade->m_fEndValue;
            } else if (nMode == 2) {
                fT = 1.0f - (float)cos(fT * 1.5707964f);
                m_fAlpha = (1.0f - fT) * m_pFade->m_fStartValue + fT * m_pFade->m_fEndValue;
            } else if (nMode == 3) {
                fT = (float)sin(fT * 1.5707964f);
                m_fAlpha = (1.0f - fT) * m_pFade->m_fStartValue + fT * m_pFade->m_fEndValue;
            }
        }
    }
    CAurNodeBase::UpdateAnimation(fDeltaTime);
}
