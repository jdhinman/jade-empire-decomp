// Function: je_render_005df7a0
// Address:  0x005df7a0 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:09:18.622Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005df7a0
/*
 * Notes:
 * CAurRenderContext::ExecutePass (Aurora_Renderer_D3D9.cpp, VA 0x005df7a0, 72 bytes) wraps a D3D9 render pass invocation by temporarily binding the active render context pointer and render mode flag in global state, invoking the core pass dispatcher with pass type 2, and restoring the prior global state upon return.
 * 
 * Parameters and key globals (this in ECX, ret 0x10):
 * - pTarget ([esp+0x4], void*): render target / scene object forwarded as arg 1.
 * - nWidth ([esp+0x8], uint32_t): pass parameter forwarded as arg 2.
 * - nHeight ([esp+0xc], uint32_t): pass parameter forwarded as arg 3.
 * - bOverrideMode ([esp+0x10], bool): when true, clears g_bUseDefaultRenderMode to 0; when false, sets it to 1.
 * - g_bUseDefaultRenderMode (0x0075f200): global render mode flag saved across the call in ESI.
 * - g_pActiveRenderContext (0x0079e0e0): global active context pointer set to this during the pass and cleared to NULL afterward.
 * 
 * Algorithm and side effects:
 * Saves g_bUseDefaultRenderMode into ESI, sets g_pActiveRenderContext = this and g_bUseDefaultRenderMode = !bOverrideMode, calls AurSubmitRenderPass(pTarget, nWidth, nHeight, 2) (cdecl at 0x005d05f0), then restores g_bUseDefaultRenderMode and zeroes g_pActiveRenderContext.
 * 
 * Edge cases and codegen notes:
 * Non-reentrant with respect to g_pActiveRenderContext since it unconditionally clears the global to NULL on exit. Under MSVC 7.1 /O2, !bOverrideMode compiles to xor eax, eax / cmp BYTE PTR [esp+0x10], al / sete al interleaved with the ESI save and global context store.
 */

#include "je_common.h"

class CAurRenderContext;

extern int g_bUseDefaultRenderMode;
extern CAurRenderContext* g_pActiveRenderContext;

extern "C" void AurSubmitRenderPass(void* pTarget, uint32_t nWidth, uint32_t nHeight, uint32_t nPassType);

class CAurRenderContext {
public:
    void ExecutePass(void* pTarget, uint32_t nWidth, uint32_t nHeight, bool bOverrideMode);
};

void CAurRenderContext::ExecutePass(void* pTarget, uint32_t nWidth, uint32_t nHeight, bool bOverrideMode) {
    int nSavedMode = g_bUseDefaultRenderMode;
    g_pActiveRenderContext = this;
    g_bUseDefaultRenderMode = !bOverrideMode;
    AurSubmitRenderPass(pTarget, nWidth, nHeight, 2);
    g_bUseDefaultRenderMode = nSavedMode;
    g_pActiveRenderContext = 0;
}
