// Function: je_game_006893d0
// Address:  0x006893d0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:45:29.919Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006893d0
/*
 * Notes:
 * Updates score and threshold-meter state in the flyer/shooter minigame (`CMinigameScoreTracker::AddScore`, `__thiscall` taking one `int` argument), invoked from the minigame scoring/collision handler at `0x006903C0`.
 * 
 * Parameters and object layout:
 * - `this` (`ecx`): `CMinigameScoreTracker*` instance.
 * - `int nPoints` (`[esp+0x4]`): score delta awarded for the hit or kill event.
 * - `+0x158`: `int m_nTotalScore` — unbounded cumulative minigame score.
 * - `+0x168`: `int m_nHitCount` — cumulative count of scored hits/events.
 * - `+0x28C`: `int m_nBonusMeter` — progress accumulator gated at threshold `1000` (`0x3E8`).
 * 
 * Algorithm and edge cases:
 * 1. Increments `m_nHitCount` (`+0x168`) by `1`.
 * 2. Adds `nPoints` to `m_nTotalScore` (`+0x158`).
 * 3. If `m_nBonusMeter` (`+0x28C`) is strictly less than `1000` (`0x3E8`), adds `nPoints` to `m_nBonusMeter`. Note that there is no post-addition clamp, so a single award can overshoot `1000`, after which further calls leave `m_nBonusMeter` unchanged until reset externally.
 * 
 * Compiler codegen notes:
 * - MSVC .NET 2003 (`/O2`) pre-loads `nPoints` into `edx` and `m_nBonusMeter` into `eax` before the two direct memory adds (`add DWORD PTR [ecx+0x168], 1` and `add DWORD PTR [ecx+0x158], edx`), then reuses `eax` for `cmp eax, 0x3E8`, `add eax, edx`, and the conditional store back to `[ecx+0x28C]`.
 */

#include "je_common.h"

class CMinigameScoreTracker {
public:
    unsigned char m_pad000[0x158];
    int m_nTotalScore;
    unsigned char m_pad15c[0xc];
    int m_nHitCount;
    unsigned char m_pad16c[0x120];
    int m_nBonusMeter;

    void AddScore(int nPoints);
};

void CMinigameScoreTracker::AddScore(int nPoints) {
    ++m_nHitCount;
    m_nTotalScore += nPoints;
    if (m_nBonusMeter < 1000) {
        m_nBonusMeter += nPoints;
    }
}
