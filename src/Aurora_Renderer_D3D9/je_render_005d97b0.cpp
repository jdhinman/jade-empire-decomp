// Function: je_render_005d97b0
// Address:  0x005d97b0 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:28:10.272Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d97b0
/*
 * Notes:
 * Polls the global list of registered debug hotkeys in the renderer/input debug layer using Win32 GetAsyncKeyState, resetting a global debug state flag when a newly pressed or repeat-enabled hotkey triggers.
 * 
 * Parameters & Struct Layout:
 * - Takes no parameters (cdecl void function).
 * - g_aDebugHotkeys (global CDebugHotkeyArray): SDebugHotkey** m_pElements and int m_nCount.
 * - SDebugHotkey: char m_cVirtualKey at +0x0 (sign-extended to int when passed to GetAsyncKeyState), int m_bAllowRepeat at +0x104, and int m_bIsDown at +0x108.
 * - g_nDebugStateFlag (global int): cleared to 0 whenever an active hotkey fires.
 * 
 * Algorithm & Side Effects:
 * - Loops i from 0 to g_aDebugHotkeys.m_nCount - 1.
 * - Calls GetAsyncKeyState(m_cVirtualKey) once to discard any latched state, then calls GetAsyncKeyState(m_cVirtualKey) a second time and tests the 16-bit return value against zero.
 * - If non-zero, clears g_nDebugStateFlag to 0 when either m_bAllowRepeat != 0 or m_bIsDown == 0 (rising edge), then sets m_bIsDown = 1.
 * - If zero, clears m_bIsDown = 0.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2 /G7) hoists the IAT pointer for GetAsyncKeyState into EBX, keeps zero in EDI, uses ESI as the loop index with add esi, 1, and re-fetches g_aDebugHotkeys.m_pElements around the Win32 calls due to potential aliasing.
 */

#include "je_common.h"
#include <windows.h>

struct SDebugHotkey {
    char m_cVirtualKey;
    unsigned char m_pad01[0x103];
    int m_bAllowRepeat;
    int m_bIsDown;
};

struct CDebugHotkeyArray {
    SDebugHotkey** m_pElements;
    int m_nCount;
};

extern CDebugHotkeyArray g_aDebugHotkeys;
extern int g_nDebugStateFlag;

void PollDebugHotkeys() {
    for (int i = 0; i < g_aDebugHotkeys.m_nCount; i++) {
        GetAsyncKeyState(g_aDebugHotkeys.m_pElements[i]->m_cVirtualKey);
        if (GetAsyncKeyState(g_aDebugHotkeys.m_pElements[i]->m_cVirtualKey) != 0) {
            if (g_aDebugHotkeys.m_pElements[i]->m_bAllowRepeat != 0 ||
                g_aDebugHotkeys.m_pElements[i]->m_bIsDown == 0) {
                g_nDebugStateFlag = 0;
            }
            g_aDebugHotkeys.m_pElements[i]->m_bIsDown = 1;
        } else {
            g_aDebugHotkeys.m_pElements[i]->m_bIsDown = 0;
        }
    }
}
