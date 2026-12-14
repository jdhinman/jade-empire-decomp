// Function: je_crt_0051c0f0
// Address:  0x0051c0f0 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:27:30.139Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051c0f0
/*
 * Notes:
 * Role and Subsystem:
 * ReleaseMouse is a __cdecl input/GUI mouse-capture helper in the Jade Empire GUI subsystem (located near cgui.cpp / 0x0051C0F0, called from 0x00513F30). It releases exclusive mouse capture held by a GUI object in the global g_pMouseCaptureObject pointer (at 0x0076CB08) and logs a diagnostic warning via Win32 OutputDebugStringA if an unexpected caller attempts to release capture.
 * 
 * Parameters and Globals:
 * - pObject ([esp+0x4]): pointer to the GUI control or object requesting mouse release, or NULL to force-clear capture after logging the warning.
 * - g_pMouseCaptureObject (global void* at 0x0076CB08): currently active mouse-capture owner pointer (NULL when no object has captured the mouse).
 * - KERNEL32!OutputDebugStringA (IAT slot 0x006E10BC): Win32 diagnostic output API invoked with the string literal "ReleaseMouse() called for object that doesn't have it captured!\n" (at 0x006F6B98).
 * 
 * Algorithm and Side Effects:
 * 1. Compares pObject against g_pMouseCaptureObject.
 * 2. If they match, immediately clears g_pMouseCaptureObject = NULL and returns.
 * 3. If they differ, emits the mismatch warning via OutputDebugStringA, then checks whether pObject is NULL: if non-null, preserves the current capture owner and returns; if NULL, falls through to clear g_pMouseCaptureObject = NULL.
 * 
 * Edge Cases and Compiler Codegen:
 * Passing NULL when g_pMouseCaptureObject is non-null intentionally logs the warning AND forcibly resets capture, whereas passing NULL when capture is already NULL takes the fast equality path without logging. Under MSVC .NET 2003 (/O2 /Ob2 /Oy), pObject is preserved across the __stdcall OutputDebugStringA call in callee-saved ESI, producing a single shared `mov ds:<addr>, 0` store and epilogue `pop esi; ret`.
 */

#include <windows.h>
#include "je_common.h"

extern void* g_pMouseCaptureObject;

void ReleaseMouse(void* pObject) {
    if (pObject != g_pMouseCaptureObject) {
        OutputDebugStringA("ReleaseMouse() called for object that doesn't have it captured!\n");
        if (pObject != 0) {
            return;
        }
    }
    g_pMouseCaptureObject = 0;
}
