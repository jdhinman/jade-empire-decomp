// Function: je_render_005d5250
// Address:  0x005d5250 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:22:35.676Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d5250
/*
 * Notes:
 * Behavior: a zero-argument frame-step wrapper in Aurora_Renderer_D3D9.cpp. It first calls a tiny helper (target VA 0x005996d0) whose whole body increments a global counter at 0x0076ec5c and returns, discarding nothing because the wrapper takes no inputs and produces no output. It then tail-calls the queue-processing routine at VA 0x005d5120, which the compiler emits as a jmp rather than call+ret because the wrapper is void, takes no stack arguments, owns no locals, and has no cleanup after the final call. The callee at 0x5d5120 selects one of several pending pointer queues using the global index at 0x0079bb58 (computed as 1 minus that index), iterates the stored pointers invoking a per-item callback (0x00599690), compacts the surviving entries, frees the old buffer with the runtime free helper, and stores the selected index back. Callers (for example the frame entry at 0x004a34d0) invoke the wrapper with no arguments and ignore any register result, consistent with a plain void __cdecl signature. Edge cases: none local to the wrapper itself; all behavior is sequencing of the counter bump before the queue flush, with the flush guaranteed to run second because the jmp follows the first call unconditionally.
 */

void BumpRenderCounter();
void FlushRenderQueue();

void RenderFrameStep()
{
    BumpRenderCounter();
    FlushRenderQueue();
}
