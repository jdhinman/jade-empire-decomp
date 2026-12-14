// Function: je_crt_0052d750
// Address:  0x0052d750 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:38:32.027Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052d750
/*
 * Notes:
 * Role & Subsystem: GUI button/control event callback in Engine_Runtime_CRT.cpp (VA 0x0052D750, 46 bytes), adjacent to sibling GUI callbacks (such as 0x0052D780) that share the same event-filtering prologue. Triggers opening a secondary GUI screen on the global GUI manager when activated.
 * 
 * Parameters & Globals: Uses __thiscall (ret 8, though `this` in ECX is unused) with two 32-bit stack arguments: an unused control/sender pointer at [esp+0x4] and a signed int32 event code nEventType at [esp+0x8]. Reads two globals: g_nModalState (at 0x0076C58C) and g_pAppManager (at 0x0076C924), dereferencing g_pAppManager->m_pGuiManager at offset +0xB4 to invoke CGuiManager::OpenSubScreen (0x0052D3F0, which allocates a 0x15C4-byte screen object, stores it at +0x7C, and pushes it onto the GUI manager).
 * 
 * Algorithm, Side Effects & Edge Cases: Filters out non-positive event codes inside the [-1, 1] range (specifically -1 and 0) by returning early without side effects. Any positive event code (1) or out-of-range event code (< -1 or > 1) proceeds to check g_nModalState != 1; if not blocked by that modal state, it dispatches OpenSubScreen().
 * 
 * Compiler Codegen: MSVC 7.1 /O2 preserves the two-stage range guard as cmp eax, -1 / jl, cmp eax, 1 / jg, and test eax, eax / jle, followed by direct memory comparison cmp DWORD PTR [g_nModalState], 1 / je and a non-tail call to OpenSubScreen before ret 8.
 */

#include "je_common.h"

class CGuiManager {
public:
    void OpenSubScreen();
};

struct CAppManager {
    uint8_t m_pad00[0xB4];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;
extern int32_t g_nModalState;

class CGuiEventHandler {
public:
    void HandleButtonEvent(void* pControl, int32_t nEventType);
};

void CGuiEventHandler::HandleButtonEvent(void* pControl, int32_t nEventType) {
    if (nEventType >= -1 && nEventType <= 1) {
        if (nEventType <= 0) {
            return;
        }
    }
    if (g_nModalState != 1) {
        g_pAppManager->m_pGuiManager->OpenSubScreen();
    }
}
