// Function: je_render_005e7330
// Address:  0x005e7330 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:38:52.546Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7330
/*
 * Notes:
 * CAuroraRenderer::EndFrame() (0x005e7330, 62 B) finalizes per-frame renderer bookkeeping and advances scene animation timing in the Aurora D3D9 rendering subsystem.
 * 
 * Parameters & Key Struct Offsets (`CAuroraRenderer`, `this` in ECX via `__thiscall`, 0 stack args):
 * - `+0x404` (`uint32_t m_nFrameCount`): Monotonic rendered frame counter, incremented by 1 each call.
 * - `+0x444` (`CAuroraScene* m_pActiveScene`): Active scene/animation controller updated at frame end.
 * - `+0x4b0` (`float m_fDeltaTime`): Elapsed frame delta time used to step scene animation.
 * - `+0x4b8` (`uint32_t m_nPrimitiveCounter`) and `+0x4bc` (`uint32_t m_nBatchCounter`): Per-frame render counters reset to 0 before the next frame.
 * 
 * Globals & Side Effects:
 * - `g_fAnimTimeScale` (0x75ecd0, mutable `.data` float initialized to 0.1f): Global time-scale multiplier applied to `m_fDeltaTime`.
 * - `CAuroraScene::AdvanceAnimationTime(float)` (0x5f3a50): Adds the scaled delta to two scene time accumulators (`+0x854` and `+0x858`) with wrap-around at `+0x85c`.
 * - `g_bFrameRenderPending` (0x79e12c, `bool` in `.data`): Cleared to `false` (0) once frame finalization completes.
 * 
 * Compiler Codegen:
 * - Compiled with MSVC 7.1 `/O2 /G7`: P4 tuning emits `add DWORD PTR [ecx+0x404], 0x1` rather than `inc`.
 * - Because `0x75ecd0` is a mutable `.data` global rather than an `.rdata` literal constant, MSVC preserves the left-to-right load order `fld ds:<addr>; fmul [ecx+0x4b0]` instead of canonicalizing the constant to the right operand.
 * - Uses `push ecx` + `fstp DWORD PTR [esp]` to allocate and store the single float argument on the stack with 0 stack delta and no callee-saved spills.
 */

#include "je_common.h"

extern bool g_bFrameRenderPending;
extern float g_fAnimTimeScale;

class CAuroraScene {
public:
    void AdvanceAnimationTime(float fScaledDelta);
};

class CAuroraRenderer {
public:
    uint8_t m_pad000[0x404];
    uint32_t m_nFrameCount;
    uint8_t m_pad408[0x3C];
    CAuroraScene* m_pActiveScene;
    uint8_t m_pad448[0x68];
    float m_fDeltaTime;
    uint32_t m_pad4B4;
    uint32_t m_nPrimitiveCounter;
    uint32_t m_nBatchCounter;

    void EndFrame();
};

void CAuroraRenderer::EndFrame() {
    m_nFrameCount++;
    m_nBatchCounter = 0;
    m_nPrimitiveCounter = 0;
    m_pActiveScene->AdvanceAnimationTime(g_fAnimTimeScale * m_fDeltaTime);
    g_bFrameRenderPending = false;
}
