// Function: je_render_00613f20
// Address:  0x00613f20 (119 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:21:14.272Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613f20
/*
 * Notes:
 * Resets the Aurora D3D9 renderer's per-frame render pool state slots and diagnostic/profiling counters (`CAurRenderStats::ResetFrameCounters`, `0x00613f20`).
 * 
 * Parameters & Globals:
 * - `this` (`ECX`, `CAurRenderStats*`): Renderer statistics/pool manager (unused in body; `__thiscall` with 1 stack parameter `ret 0x4`).
 * - `bUseDynamicLimit` (`int`): When non-zero, queries `GetActiveRenderPoolLimit()` (`__cdecl`) for the upper inclusive slot index; when zero, clears the full static capacity up to index `4999` (`5000` slots).
 * - `g_nActiveRenderCount`: Reset to `0` at entry.
 * - `g_aRenderPoolSlots[5000]`: Array of 12-byte `CRenderPoolSlot` entries whose `m_nState` field (`+0x00`) is cleared in a stride-12 loop.
 * - `g_nStatCounterA..K`: Eleven global per-frame integer statistics counters cleared to `0` after the pool reset loop.
 * 
 * Algorithm & Codegen Notes:
 * Clears `g_nActiveRenderCount`, determines the inclusive upper bound `nMaxIndex` via ternary/conditional call to `GetActiveRenderPoolLimit()` vs `4999`, iterates `i = 0..nMaxIndex` clearing `g_aRenderPoolSlots[i].m_nState`, and finally zeroes all eleven frame statistics counters. Modders increasing scene/batch limits should note the hardcoded `4999` fallback ceiling matching the 5000-slot global pool table.
 */

#include "je_common.h"

struct CRenderPoolSlot {
    int m_nState;
    int m_nReservedA;
    int m_nReservedB;
};

extern "C" int __cdecl GetActiveRenderPoolLimit();

extern int g_nActiveRenderCount;
extern CRenderPoolSlot g_aRenderPoolSlots[5000];
extern int g_nStatCounterA;
extern int g_nStatCounterB;
extern int g_nStatCounterC;
extern int g_nStatCounterD;
extern int g_nStatCounterE;
extern int g_nStatCounterF;
extern int g_nStatCounterG;
extern int g_nStatCounterH;
extern int g_nStatCounterI;
extern int g_nStatCounterJ;
extern int g_nStatCounterK;

class CAurRenderStats {
public:
    void ResetFrameCounters(int bUseDynamicLimit);
};

void CAurRenderStats::ResetFrameCounters(int bUseDynamicLimit) {
    g_nActiveRenderCount = 0;
    int nMaxIndex = bUseDynamicLimit ? GetActiveRenderPoolLimit() : 4999;
    for (int i = 0; i <= nMaxIndex; ++i) {
        g_aRenderPoolSlots[i].m_nState = 0;
    }
    g_nStatCounterA = 0;
    g_nStatCounterB = 0;
    g_nStatCounterC = 0;
    g_nStatCounterD = 0;
    g_nStatCounterE = 0;
    g_nStatCounterF = 0;
    g_nStatCounterG = 0;
    g_nStatCounterH = 0;
    g_nStatCounterI = 0;
    g_nStatCounterJ = 0;
    g_nStatCounterK = 0;
}
