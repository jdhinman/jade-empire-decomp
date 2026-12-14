// Function: je_render_0063ce90
// Address:  0x0063ce90 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:59:59.789Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063ce90
/*
 * Notes:
 * Post-render callback method (CAuroraRenderCallback::OnPostRender) in the BioWare Aurora D3D9 renderer subsystem (Aurora_Renderer_D3D9). Runs base render logic and conditionally draws an overlay via the enclosing/derived renderer object located 0x44 bytes before this (secondary base or embedded subobject layout).
 * 
 * Parameters & Calling Convention:
 * Uses __thiscall (this in ECX, 1 unused stack argument cleaned via ret 0x4, void return).
 * Globals & Callees:
 * - 0x0063e490: CAuroraRenderCallback::OnBaseRender() (__thiscall on this, reusing ECX without reload).
 * - 0x0070b210: g_bDebugOverlayEnabled (int32_t, initialized to 1) - global enable flag.
 * - 0x0075ed34: g_bDebugOverlayActive (int32_t, initialized to 1) - secondary runtime active flag.
 * - 0x00632260: BeginDebugOverlay() (zero-argument state setup helper).
 * - 0x0063cc20: CAuroraSceneRenderer::DrawDebugOverlay() (__thiscall on this - 0x44).
 * - 0x00632310: EndDebugOverlay() (zero-argument state teardown helper).
 * 
 * Algorithm & Codegen:
 * Saves this in ESI and calls OnBaseRender(). If both global flags are non-zero, calls BeginDebugOverlay(), adjusts the receiver pointer via lea ecx, [esi-0x44] to invoke DrawDebugOverlay() on the enclosing renderer object, and restores state with EndDebugOverlay(). Under MSVC 7.1 /O2 /Oy, the short-circuit && emits two direct cmp DWORD PTR ds:<addr>, 0 / je checks sharing the pop esi / ret 0x4 epilogue.
 */

extern int g_bDebugOverlayEnabled;
extern int g_bDebugOverlayActive;

extern "C" void BeginDebugOverlay();
extern "C" void EndDebugOverlay();

class CAuroraSceneRenderer {
public:
    void DrawDebugOverlay();
};

class CAuroraRenderCallback {
public:
    void OnBaseRender();
    void OnPostRender(int nUnusedParam);
};

void CAuroraRenderCallback::OnPostRender(int nUnusedParam) {
    (void)nUnusedParam;
    OnBaseRender();
    if (g_bDebugOverlayEnabled && g_bDebugOverlayActive) {
        BeginDebugOverlay();
        ((CAuroraSceneRenderer*)((char*)this - 0x44))->DrawDebugOverlay();
        EndDebugOverlay();
    }
}
