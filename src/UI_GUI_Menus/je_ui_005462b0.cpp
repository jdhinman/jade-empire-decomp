// Function: je_ui_005462b0
// Address:  0x005462b0 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:14:14.558Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005462b0
/*
 * Notes:
 * Menu event callback (`CGuiMenuScreen::HandleActionEvent`) that responds to activation events when the screen is in state `0` or `1`, notifies the global GUI subsystem, and closes an open sub-panel if present.
 * 
 * Signature & ABI (`__thiscall`, `this` in ECX, callee cleans 8 bytes via `ret 0x8`):
 * - `nControlId` (`[esp+0x4]`): originating GUI control identifier (unused).
 * - `nEventType` (`[esp+0x8]`): event code; the handler only runs when `nEventType == 1` and exits early otherwise.
 * 
 * Struct layout & algorithm:
 * - Reads `m_nMenuState` at `this+0x6038` and verifies `m_nMenuState == 1 || m_nMenuState == 0` (`cmp eax, 1; je; test eax, eax; jne`).
 * - Loads `g_pAppManager` (`0x0076c924`), fetches the GUI subsystem pointer at `+0xb4` (`m_pGuiSubsystem`), and calls `SetInputLockState(1)` (`0x0051bf00`).
 * - Checks `m_bSubPanelOpen` at `this+0x6028`; if non-zero, calls `this->CloseSubPanel(0, 0)` (`0x005457d0`).
 * 
 * Codegen note: MSVC 7.1 (`/O2 /Oy`) hoists `cmp DWORD PTR [esp+0x8], 1` ahead of `push esi; mov esi, ecx` so the early-exit path avoids unnecessary work while keeping `esi` live across both member calls.
 */

#include "je_common.h"

class CGuiSubsystem {
public:
    void SetInputLockState(int32_t bLocked);
};

class CAppManager {
public:
    uint8_t m_pad00[0xb4];
    CGuiSubsystem* m_pGuiSubsystem;
};

extern CAppManager* g_pAppManager;

class CGuiMenuScreen {
public:
    uint8_t m_pad0000[0x6028];
    int32_t m_bSubPanelOpen;
    uint8_t m_pad602C[0x6038 - 0x602c];
    int32_t m_nMenuState;

    void CloseSubPanel(int32_t nParam1, int32_t nParam2);
    void HandleActionEvent(int32_t nControlId, int32_t nEventType);
};

void CGuiMenuScreen::HandleActionEvent(int32_t nControlId, int32_t nEventType) {
    if (nEventType == 1) {
        if (m_nMenuState == 1 || m_nMenuState == 0) {
            g_pAppManager->m_pGuiSubsystem->SetInputLockState(1);
            if (m_bSubPanelOpen) {
                CloseSubPanel(0, 0);
            }
        }
    }
}
