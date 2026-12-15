// Function: je_render_0059584f
// Address:  0x0059584f (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:23:40.892Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059584f
/*
 * Notes:
 * SetActiveRenderSurface(void* pSurface) is a state-tracking helper in Aurora_Renderer_D3D9.cpp that binds or clears a global render surface pointer and maintains a reference/active count across null-to-non-null and non-null-to-null transitions.
 * 
 * Parameters & Globals:
 * - pSurface ([esp+0x4]): New pointer value to store (may be null to clear the active surface).
 * - Global g_pActiveRenderSurface (0x76DA18): Current bound surface/resource pointer.
 * - Global g_nActiveSurfaceCount (0x76DA20): Signed integer tracking the number of currently active bindings.
 * 
 * Algorithm & Side Effects:
 * 1. Captures whether g_pActiveRenderSurface was previously non-null (bWasActive).
 * 2. Stores pSurface into g_pActiveRenderSurface and checks whether pSurface is non-null (bIsActive).
 * 3. If the active state changed (bWasActive != bIsActive):
 *    - On transition from non-null to null (bWasActive == true), decrements g_nActiveSurfaceCount only if it is strictly greater than 0 (clamping at 0).
 *    - On transition from null to non-null (bWasActive == false), increments g_nActiveSurfaceCount by 1.
 * 4. When both old and new pointers are null or both are non-null, g_nActiveSurfaceCount is left unchanged.
 * 
 * Edge Cases & Codegen:
 * The > 0 guard prevents g_nActiveSurfaceCount from underflowing below zero. Under MSVC 7.1 /O2 /Oy, this frameless __cdecl leaf uses setne al and setne cl to materialize both boolean flags, compares al against cl, and emits add/sub DWORD PTR ds:<addr>, 1 with an inline ret after the decrement path.
 */

extern void* g_pActiveRenderSurface;
extern int g_nActiveSurfaceCount;

void SetActiveRenderSurface(void* pSurface)
{
    bool bWasActive = (g_pActiveRenderSurface != 0);
    g_pActiveRenderSurface = pSurface;
    bool bIsActive = (pSurface != 0);
    if (bWasActive != bIsActive) {
        if (bWasActive) {
            if (g_nActiveSurfaceCount > 0) {
                --g_nActiveSurfaceCount;
            }
        } else {
            ++g_nActiveSurfaceCount;
        }
    }
}
