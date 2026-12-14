// Function: je_render_0059cb10
// Address:  0x0059cb10 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:30:03.927Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059cb10
/*
 * Notes:
 * PresentAndRestoreRenderMode (Aurora_Renderer_D3D9.cpp, VA 0x0059cb10, 32 bytes) conditionally flushes and resets the active D3D9 debug/overlay rendering pass and then restores the current render target mode.
 * 
 * Role & Subsystem:
 * Belongs to the Aurora Direct3D 9 renderer (`Aurora_Renderer_D3D9.cpp`). Acts as a frame/pass completion helper that ensures any enabled debug or auxiliary render pass is finalized before re-applying the renderer's global render target/state configuration.
 * 
 * Parameters & Key Globals:
 * - No parameters (cdecl void function returning void).
 * - `g_bRenderDebugOverlay` (0x0079e0fc): global 32-bit flag indicating whether the auxiliary/debug overlay pass is active.
 * - `g_nCurrentRenderTargetMode` (0x0075d060): global 32-bit render mode/state identifier passed to the state-application routine.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `g_bRenderDebugOverlay` (0x0079e0fc) against 0.
 * 2. When non-zero, calls `FlushRenderDebugOverlay` (0x005e4510) followed immediately by `ResetRenderDebugOverlay` (0x005e4480) to commit and clear the auxiliary overlay pass.
 * 3. Unconditionally loads `g_nCurrentRenderTargetMode` (0x0075d060) into EAX, pushes it onto the stack, and calls `ApplyRenderTargetMode` (0x0059bd40).
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. Emits a direct memory compare (`cmp DWORD PTR ds:0x79e0fc, 0`) with a short branch around the two zero-arg calls, loads `g_nCurrentRenderTargetMode` into EAX, pushes it, invokes `0x0059bd40`, and cleans the single 4-byte cdecl argument using `pop ecx` rather than `add esp, 4`.
 */

extern int g_bRenderDebugOverlay;
extern int g_nCurrentRenderTargetMode;

extern void FlushRenderDebugOverlay();
extern void ResetRenderDebugOverlay();
extern void ApplyRenderTargetMode(int nMode);

void PresentAndRestoreRenderMode() {
    if (g_bRenderDebugOverlay != 0) {
        FlushRenderDebugOverlay();
        ResetRenderDebugOverlay();
    }
    ApplyRenderTargetMode(g_nCurrentRenderTargetMode);
}
