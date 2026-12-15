// Function: je_crt_0051c2e0
// Address:  0x0051c2e0 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:25:54.635Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051c2e0
/*
 * Notes:
 * Role & Subsystem:
 * Win32 UI/input helper in the Jade Empire: Special Edition PC runtime (`Engine_Runtime_CRT.cpp`, VA 0x0051c2e0, 134 bytes). Called from window/display state transitions and UI screens to make the Win32 mouse pointer visible and select an appropriately sized pointer resource for the active screen resolution.
 * 
 * Parameters & Global State:
 * Takes no parameters (`__cdecl`, `void`) and returns nothing. Reads two 32-bit unsigned display resolution globals:
 * - `g_nScreenHeight` (VA 0x0076ea54): active backbuffer/window height in pixels.
 * - `g_nScreenWidth` (VA 0x0076ea50): active backbuffer/window width in pixels.
 * 
 * Algorithm & Side Effects:
 * 1. Loops `while (ShowCursor(TRUE) < 0) {}` to increment the Win32 internal pointer display count until it becomes non-negative, ensuring visibility regardless of how many prior `ShowCursor(FALSE)` calls were nested.
 * 2. Calls `GetModuleHandleA(NULL)` to retrieve the executable's `HMODULE` for resource loading.
 * 3. Selects a Win32 integer resource ID via `MAKEINTRESOURCEA` based on resolution tiers:
 *    - `g_nScreenHeight <= 480` (0x1e0): resource ID `131` (0x83, smallest pointer).
 *    - `g_nScreenHeight <= 600` (0x258): resource ID `130` (0x82).
 *    - `g_nScreenHeight <= 800` (0x320) and `g_nScreenWidth != 1152` (0x480): resource ID `112` (0x70).
 *    - All higher resolutions (or 1152x768/800): resource ID `2` (0x2, largest pointer).
 * 4. Calls `LoadCursorA(hModule, lpPointerName)` and immediately applies the returned handle with `SetCursor`.
 * 
 * Edge Cases & Codegen Details:
 * Unsigned comparisons (`ja`) are required for the height thresholds (`480`, `600`, `800`). MSVC 7.1 `/O2` caches the `ShowCursor` IAT address in `esi` across the loop, pops `esi` right before the first `ja`, tail-duplicates `LoadCursorA` + `SetCursor` + `ret` for the `<= 480` and `<= 600` branches, and merges the `112` / `2` branches into a single final tail.
 */

#include <windows.h>
#include "je_common.h"

extern uint32_t g_nScreenWidth;
extern uint32_t g_nScreenHeight;

void ShowResolutionScaledCursor() {
    while (ShowCursor(TRUE) < 0) {
    }

    HMODULE hModule = GetModuleHandleA(NULL);
    LPCSTR lpCursorName;

    if (g_nScreenHeight <= 480) {
        lpCursorName = MAKEINTRESOURCEA(131);
    } else if (g_nScreenHeight <= 600) {
        lpCursorName = MAKEINTRESOURCEA(130);
    } else if (g_nScreenHeight <= 800 && g_nScreenWidth != 1152) {
        lpCursorName = MAKEINTRESOURCEA(112);
    } else {
        lpCursorName = MAKEINTRESOURCEA(2);
    }

    SetCursor(LoadCursorA(hModule, lpCursorName));
}
