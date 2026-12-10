// Function: je_render_005da940
// Address:  0x005da940 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:06:25.483Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005da940
/*
 * Notes:
 * Subsystem: 2D / UI Scissor Clipping Stack (Aurora_Renderer_D3D9.cpp).
 * Role: Validates the top clipping rectangle on the global scissor stack against the current viewport bounds; if visible (not fully culled outside the viewport), marks clip state dirty, flushes pending batched geometry, applies the hardware scissor rectangle, and returns `true`.
 * 
 * Globals & Key Struct Layout:
 * - `g_nActiveClipIndex` (`short` at `0x79bf60`): current stack index into `g_aClipRectStack`.
 * - `g_aClipRectStack` (`0x79df68`): array of 2-byte-packed 10-byte `CClipRectEntry` structs (`short m_nLeft, m_nTop, m_nWidth, m_nHeight, m_nFlags`, indexed via `eax * 5 * 2`).
 * - `g_nViewportWidth` (`0x75b3b0`, default `640` / `0x280`), `g_nViewportHeight` (`0x75b3b4`, default `480` / `0x1e0`): active viewport extents.
 * - `g_bClipStateDirty` (`0x79dfd9`): dirty flag set to `1` before flushing.
 * - `g_renderStateContext` (`0x79bf50`): render-state struct passed to `FlushRenderContext` (`0x598c70`).
 * 
 * Algorithm & Side Effects:
 * Sign-extends the active `CClipRectEntry`'s `short` fields into `int` (`nLeft`, `nTop`, `nWidth`, `nHeight`). Rejects and returns `false` if `nLeft > g_nViewportWidth || nTop > g_nViewportHeight || nLeft + nWidth < 0 || nTop + nHeight < 0`. Otherwise sets `g_bClipStateDirty = 1`, flushes queued immediate-mode draws via `FlushRenderContext(&g_renderStateContext)` (`0x598c70`), applies the scissor bounds via `ApplyHardwareScissor(nLeft, nTop, nWidth, nHeight)` (`0x5da140`), and returns `true`. Modders fixing widescreen UI clipping should verify `g_nViewportWidth`/`g_nViewportHeight` (`0x75b3b0`/`0x75b3b4`) match the scaled UI coordinate space.
 */

#pragma pack(push, 2)
struct CClipRectEntry {
    short m_nLeft;
    short m_nTop;
    short m_nWidth;
    short m_nHeight;
    short m_nFlags;
};
#pragma pack(pop)

extern short g_nActiveClipIndex;
extern CClipRectEntry g_aClipRectStack[64];
extern int g_nViewportWidth;
extern int g_nViewportHeight;
extern unsigned char g_bClipStateDirty;
extern int g_renderStateContext;

extern "C" void __cdecl FlushRenderContext(void* pContext);
extern "C" void __cdecl ApplyHardwareScissor(int nLeft, int nTop, int nWidth, int nHeight);

bool __cdecl ApplyActiveClipRect() {
    CClipRectEntry& rect = g_aClipRectStack[g_nActiveClipIndex];
    int nLeft = rect.m_nLeft;
    int nTop = rect.m_nTop;
    int nWidth = rect.m_nWidth;
    int nHeight = rect.m_nHeight;

    if (nLeft > g_nViewportWidth || nTop > g_nViewportHeight || nWidth + nLeft < 0 || nTop + nHeight < 0) {
        return false;
    }

    g_bClipStateDirty = 1;
    FlushRenderContext(&g_renderStateContext);
    ApplyHardwareScissor(nLeft, nTop, nWidth, nHeight);
    return true;
}
