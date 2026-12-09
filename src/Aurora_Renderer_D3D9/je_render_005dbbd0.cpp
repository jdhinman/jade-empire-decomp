// Function: je_render_005dbbd0
// Address:  0x005dbbd0 (189 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:44:00.236Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbbd0
/*
 * Notes:
 * Flushes any queued batched render primitives to the renderer in either solid mode (6 vertices per primitive) or translucent mode (5 vertices per primitive with computed ARGB opacity) and resets the queued vertex counter.
 * 
 * Subsystem & Role:
 * Part of the rendering batch/UI/particle primitive submission subsystem (`FlushBatchedPrimitives`). Converts accumulated batch vertices in global buffer `g_aBatchVertexBuffer` (`0x79bf68`) into a draw call via `SubmitBatchPrimitives` (`0x5ced70`) and clears `g_nBatchVertexCount` (`0x79dfcc`).
 * 
 * Parameters & Globals:
 * - `fOpacityScale` (`float`): opacity multiplier applied in translucent mode.
 * - Globals: `g_nBatchVertexCount` (`0x79dfcc`), `g_pBatchTexture` (`0x79dfd4`), `g_bSolidBatchMode` (`0x79dfd8`), `g_aBatchVertexBuffer` (`0x79bf68`).
 * 
 * Algorithm & Side Effects:
 * 1. If `g_nBatchVertexCount > 0`:
 *    - Calls `PrepareBatchRenderState()` (`0x59be10`).
 *    - If `g_bSolidBatchMode != 0`: submits with `bSolidMode = 1`, `nPrimitiveCount = g_nBatchVertexCount / 6`, `g_pBatchTexture`, and `nColorArg = 0`.
 *    - Otherwise: queries `GetBatchBaseAlpha()` (`0x5da1e0`), computes `(((int)((alpha * fOpacityScale) * 255.0f)) << 24) | 0x00ffffff`, and submits with `bSolidMode = 0`, `nPrimitiveCount = g_nBatchVertexCount / 5`, `g_pBatchTexture`, and that ARGB color.
 * 2. Unconditionally resets `g_nBatchVertexCount = 0`.
 * 
 * Edge Cases & Invariants:
 * - When `g_nBatchVertexCount <= 0`, skips state preparation and submission while still zeroing `g_nBatchVertexCount`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 hoists the shared 7th argument `push 0` before the `g_bSolidBatchMode` branch, lowers `/ 6` and `/ 5` to signed magic-multiplier `imul` sequences (`0x2aaaaaab` and `0x66666667`), and emits inline x87 `fnstcw/or ah,0xc/fldcw/fistp/fldcw` float-to-int truncation.
 */

extern int g_nBatchVertexCount;
extern void* g_pBatchTexture;
extern unsigned char g_bSolidBatchMode;
extern unsigned char g_aBatchVertexBuffer[];

extern "C" {
    void PrepareBatchRenderState();
    float GetBatchBaseAlpha();
    void SubmitBatchPrimitives(
        int bSolidMode,
        void* pVertexBuffer,
        int nPrimitiveCount,
        void* pTexture,
        int nReserved,
        unsigned int nColorArg,
        int nFlags);
}

void FlushBatchedPrimitives(float fOpacityScale) {
    if (g_nBatchVertexCount > 0) {
        PrepareBatchRenderState();
        if (g_bSolidBatchMode) {
            SubmitBatchPrimitives(1, g_aBatchVertexBuffer, g_nBatchVertexCount / 6, g_pBatchTexture, 0, 0, 0);
        } else {
            SubmitBatchPrimitives(
                0,
                g_aBatchVertexBuffer,
                g_nBatchVertexCount / 5,
                g_pBatchTexture,
                0,
                (((int)((GetBatchBaseAlpha() * fOpacityScale) * 255.0f)) << 24) | 0x00ffffff,
                0);
        }
    }
    g_nBatchVertexCount = 0;
}
