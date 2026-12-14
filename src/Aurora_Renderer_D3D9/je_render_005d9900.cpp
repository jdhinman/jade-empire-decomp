// Function: je_render_005d9900
// Address:  0x005d9900 (178 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:09:15.406Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d9900
/*
 * Notes:
 * PumpEngineWindowMessages (0x005d9900, Aurora_Renderer_D3D9.cpp) implements the main Win32 window message pump and per-frame presentation tick called from the engine's outer loop and loading/renderer update paths.
 * 
 * Parameters and Calling Convention:
 * - __cdecl free function taking no parameters and returning int (1 to continue running, 0 when WM_QUIT is received from GetMessageA).
 * - Called from 0x004a3a40, 0x0055a700, 0x00595e10, and 0x00595fe0.
 * 
 * Globals and Algorithm:
 * 1. Calls PollWindowInput (0x005d9210) to refresh input/device state.
 * 2. When g_bSuppressMessagePump (0x0079bb98) is zero, drains queued Win32 messages for g_hMainWindow (0x0079bdbc) using a PeekMessageA(&cMsg, g_hMainWindow, 0, 0, PM_NOREMOVE) loop: for each message, calls GetMessageA (returning 0 immediately on WM_QUIT), then TranslateMessage and DispatchMessageA.
 * 3. Calls UpdateWindowState (0x005d9830).
 * 4. If g_bWindowInactive (0x0079bdc8) is zero and g_bRenderPresentEnabled (0x0075ecdc) is non-zero, calls PresentPendingFrame (0x005d97b0).
 * 5. Returns 1.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) allocates a 0x1c-byte frameless stack slot for MSG, hoists the four User32 IAT pointers (PeekMessageA, GetMessageA, TranslateMessage, DispatchMessageA) into ESI, EBP, EDI, and EBX across the loop, and emits dual epilogues for the return-1 and return-0 exit paths.
 */

#include <windows.h>
#include "je_common.h"

extern int g_bSuppressMessagePump;
extern HWND g_hMainWindow;
extern int g_bWindowInactive;
extern int g_bRenderPresentEnabled;

extern void PollWindowInput();
extern void UpdateWindowState();
extern void PresentPendingFrame();

int PumpEngineWindowMessages() {
    MSG cMsg;
    PollWindowInput();
    if (!g_bSuppressMessagePump) {
        while (PeekMessageA(&cMsg, g_hMainWindow, 0, 0, PM_NOREMOVE)) {
            if (!GetMessageA(&cMsg, g_hMainWindow, 0, 0)) {
                return 0;
            }
            TranslateMessage(&cMsg);
            DispatchMessageA(&cMsg);
        }
    }
    UpdateWindowState();
    if (!g_bWindowInactive && g_bRenderPresentEnabled) {
        PresentPendingFrame();
    }
    return 1;
}
