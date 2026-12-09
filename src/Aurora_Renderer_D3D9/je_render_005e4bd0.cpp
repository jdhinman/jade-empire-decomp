// Function: je_render_005e4bd0
// Address:  0x005e4bd0 (203 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:29:04.175Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e4bd0
/*
 * Notes:
 * Free function RenderScreenOverlays() in the 2D screen-space overlay/render pass subsystem (0x005e4bd0, 203 bytes, __cdecl, 0x30-byte argument push for 6 doubles).
 * 
 * Role and Algorithm:
 * Renders all queued screen-space overlay items in reverse order under a unit orthographic projection when g_bEnableOverlayPass (0x0075b520) is non-zero.
 * 1. Switches g_nMatrixMode (0x0075d3c8) to 0 (projection), pushes/prepares the matrix stack via BeginOverlayMatrix (0x005c8f20), resets via LoadIdentityMatrix (0x00598cd0), and sets unit orthographic projection SetOrthoProjection(0.0, 1.0, 0.0, 1.0, -1.0, 1.0) (0x005c8fa0).
 * 2. Switches g_nMatrixMode to 2 (modelview), loads identity, and binds g_nOverlayShaderHandle (0x0076f4f8) with enable=1 via BindShaderPass (0x006404d0).
 * 3. Iterates backwards over g_ppOverlayItems[0..g_nOverlayItemCount-1] (0x0079e114, count at 0x0079e118), calling Render() (0x005e4860) on each item.
 * 4. Unbinds g_nOverlayShaderHandle (0x00640670), calls FlushOverlayBatch (0x005f5800), restores g_nMatrixMode = 0, and tail-calls EndOverlayMatrix (0x005cbb20).
 * 
 * Compiler Codegen Notes:
 * Using while (i != 0) { g_ppOverlayItems[--i]->Render(); } places sub esi, 1 before the Render() call and emits test esi, esi / jne afterward, with MSVC combining the 0x30-byte double-argument cleanup and 8-byte BindShaderPass cleanup into a single add esp, 0x38.
 */

class CScreenOverlayItem {
public:
    void Render();
};

extern int g_bEnableOverlayPass;
extern int g_nMatrixMode;
extern int g_nOverlayShaderHandle;
extern CScreenOverlayItem** g_ppOverlayItems;
extern int g_nOverlayItemCount;

extern void BeginOverlayMatrix();
extern void LoadIdentityMatrix();
extern void SetOrthoProjection(double dLeft, double dRight, double dBottom, double dTop, double dNear, double dFar);
extern void BindShaderPass(int nHandle, int bEnable);
extern void UnbindShaderPass(int nHandle);
extern void FlushOverlayBatch();
extern void EndOverlayMatrix();

void RenderScreenOverlays() {
    if (!g_bEnableOverlayPass) {
        return;
    }

    g_nMatrixMode = 0;
    BeginOverlayMatrix();
    LoadIdentityMatrix();
    SetOrthoProjection(0.0, 1.0, 0.0, 1.0, -1.0, 1.0);
    g_nMatrixMode = 2;
    LoadIdentityMatrix();
    BindShaderPass(g_nOverlayShaderHandle, 1);

    int i = g_nOverlayItemCount;
    while (i != 0) {
        g_ppOverlayItems[--i]->Render();
    }

    UnbindShaderPass(g_nOverlayShaderHandle);
    FlushOverlayBatch();
    g_nMatrixMode = 0;
    EndOverlayMatrix();
}
