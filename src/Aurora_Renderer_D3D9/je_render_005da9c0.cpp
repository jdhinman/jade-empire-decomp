// Function: je_render_005da9c0
// Address:  0x005da9c0 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:53:24.473Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005da9c0
/*
 * Notes:
 * Subsystem & Role:
 * Deferred D3D9 render state flush helper in Aurora_Renderer_D3D9.cpp. Clears the global dirty flag (`g_bViewportDirty`) and commits the four cached 32-bit viewport/scissor parameters stored in `g_CachedViewport` by invoking the underlying `__cdecl` apply routine.
 * 
 * Parameters & Layout:
 * - No parameters (`void __cdecl`).
 * - Globals:
 *   - `g_CachedViewport` (`CRenderViewportRect`, 16 bytes at contiguous globals): Four 32-bit values (`m_nX`, `m_nY`, `m_nWidth`, `m_nHeight`).
 *   - `g_bViewportDirty` (`unsigned char`): Dirty flag cleared to `0` prior to calling `ApplyRenderViewport`.
 * 
 * Algorithm & Side Effects:
 * 1. Clears `g_bViewportDirty = 0`.
 * 2. Loads all four 32-bit fields of `g_CachedViewport` into registers (`eax`, `ecx`, `edx`, `eax`) and pushes them right-to-left onto the stack.
 * 3. Calls `ApplyRenderViewport(m_nX, m_nY, m_nWidth, m_nHeight)` and cleans the 16-byte `__cdecl` argument block (`add esp, 0x10`).
 * 
 * Edge Cases & Codegen Details:
 * - Because `ApplyRenderViewport` is `__cdecl` taking four 4-byte arguments, MSVC 7.1 (/O2) hoists the four global loads ahead of the `push` sequence and schedules the `mov BYTE PTR [g_bViewportDirty], 0` write right before the `call`, producing a zero-frame 12-instruction match.
 */

struct CRenderViewportRect {
    int m_nX;
    int m_nY;
    int m_nWidth;
    int m_nHeight;
};

extern CRenderViewportRect g_CachedViewport;
extern unsigned char g_bViewportDirty;

extern "C" void ApplyRenderViewport(int nX, int nY, int nWidth, int nHeight);

void FlushRenderViewport() {
    g_bViewportDirty = 0;
    ApplyRenderViewport(
        g_CachedViewport.m_nX,
        g_CachedViewport.m_nY,
        g_CachedViewport.m_nWidth,
        g_CachedViewport.m_nHeight
    );
}
