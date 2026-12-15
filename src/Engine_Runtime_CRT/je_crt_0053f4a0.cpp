// Function: je_crt_0053f4a0
// Address:  0x0053f4a0 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:00:54.750Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053f4a0
/*
 * Notes:
 * Role and Subsystem:
 * GUI panel render override `CGuiScreenPanel::Render` in the Aurora UI/runtime layer (`Engine_Runtime_CRT.cpp`). Wraps the base GUI panel draw call (`CGuiPanelBase::RenderPanel`) with special-case handling for a specific global UI mode and temporary suppression of a global GUI highlight/focus state flag during rendering.
 * 
 * Parameters and Global State:
 * - `this` (`CGuiScreenPanel*`, passed in ECX via `__thiscall` and forwarded unmodified to either `HandleScreenEvent` or `CGuiPanelBase::RenderPanel`).
 * - `pRenderContext` (`void*`, stack arg 1 at `[esp+0x4]`): Rendering context parameter passed through to `CGuiPanelBase::RenderPanel`.
 * - Global flags:
 *   - `g_nGuiMode` (`int32_t` at `0x76c58c`): Checked for equality with `1`.
 *   - `g_bPendingGuiAction` (`int32_t` at `0x75b860`): One-shot pending action flag; when non-zero in mode `1`, cleared to `0` before dispatching `HandleScreenEvent(0, 1)`.
 *   - `g_bGuiHighlightEnabled` (`int32_t` at `0x75ec20`): Saved across the base render call, forced to `0` during `CGuiPanelBase::RenderPanel(pRenderContext)`, and restored afterward.
 * 
 * Algorithm and Edge Cases:
 * When `g_nGuiMode == 1`, normal panel rendering is bypassed: if `g_bPendingGuiAction != 0`, it resets `g_bPendingGuiAction` to `0` and invokes `this->HandleScreenEvent(0, 1)`, then returns immediately. In all other modes, it saves `g_bGuiHighlightEnabled` into a callee-saved register, sets it to `0`, calls `CGuiPanelBase::RenderPanel(pRenderContext)`, and restores the saved value.
 * 
 * Compiler Codegen Notes:
 * Compiled with MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy`) as a `__thiscall` method (`ret 0x4`). The compiler keeps `ESI` unpushed on the early-return `g_nGuiMode == 1` path (saving `ESI` only in the `RenderPanel` branch), schedules the zero-stores to `g_bPendingGuiAction` and `g_bGuiHighlightEnabled` between the argument pushes and the direct `call` instructions, and preserves `this` in `ECX` throughout both paths.
 */

#include "je_common.h"

extern int32_t g_nGuiMode;
extern int32_t g_bPendingGuiAction;
extern int32_t g_bGuiHighlightEnabled;

class CGuiPanelBase {
public:
    void RenderPanel(void* pRenderContext);
};

class CGuiScreenPanel : public CGuiPanelBase {
public:
    void HandleScreenEvent(int32_t nEventType, int32_t nEventParam);
    void Render(void* pRenderContext);
};

void CGuiScreenPanel::Render(void* pRenderContext) {
    if (g_nGuiMode == 1) {
        if (g_bPendingGuiAction != 0) {
            g_bPendingGuiAction = 0;
            HandleScreenEvent(0, 1);
        }
        return;
    }

    int32_t bSavedHighlight = g_bGuiHighlightEnabled;
    g_bGuiHighlightEnabled = 0;
    CGuiPanelBase::RenderPanel(pRenderContext);
    g_bGuiHighlightEnabled = bSavedHighlight;
}
