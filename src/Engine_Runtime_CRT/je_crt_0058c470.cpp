// Function: je_crt_0058c470
// Address:  0x0058c470 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:12:16.878Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058c470
/*
 * Notes:
 * CGuiModalController::OpenScreenModal (VA 0x0058c470, 109 bytes, Engine_Runtime_CRT.cpp) initializes and displays modal GUI screen ID 7 through the BioWare Aurora GUI manager subsystem.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in EDI): Controller instance passed as the callback context object to event registrations.
 * - `unusedParam` (stack +0x04, `ret 0x4`): Unused 32-bit parameter retained by the virtual or callback handler signature.
 * - `g_pAppManager->m_pGuiManager` (+0xB4): Pointer to the active `CGuiManager` singleton.
 * - `CGuiScreen::m_eventDispatcher` (+0x2C4): Embedded event dispatcher subobject handling screen-level GUI notifications.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `CGuiManager::LoadScreen(7, 0)` (0x5653b0) to ensure screen ID 7 is loaded into memory without forcing reload.
 * 2. Fetches the `CGuiScreen*` via `CGuiManager::GetScreen(7)` (0x55d9f0) and applies screen flags `0x1F90` (8080) via `SetScreenFlags` (0x533b10).
 * 3. Registers the shared callback `OnGuiScreenEvent` (0x5562f0) on `m_eventDispatcher` for event IDs `5` and `0x29` (41), binding `this` as the listener target.
 * 4. Activates the screen by calling `ShowScreen(1)` (0x533c00).
 * 
 * Modding & Codegen Notes:
 * Hooking this function or altering screen ID `7` / flags `0x1F90` lets UI mods customize modal screen behavior or intercept events 5 and 41. MSVC 7.1 caches `&pScreen->m_eventDispatcher` in EBX across both `RegisterCallback` calls and reloads `g_pAppManager` between `LoadScreen` and `GetScreen` due to call-boundary aliasing.
 */

#include "je_common.h"

class CGuiEventDispatcher {
public:
    void RegisterCallback(int eventType, void* pTarget, void (*pCallback)());
};

class CGuiScreen {
public:
    unsigned char m_pad00[0x2C4];
    CGuiEventDispatcher m_eventDispatcher;

    void SetScreenFlags(int flags);
    void ShowScreen(int bShow);
};

class CGuiManager {
public:
    void LoadScreen(int screenId, int bUnknown);
    CGuiScreen* GetScreen(int screenId);
};

class CAppManager {
public:
    unsigned char m_pad00[0xB4];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;
extern void OnGuiScreenEvent();

class CGuiModalController {
public:
    void OpenScreenModal(int unusedParam);
};

void CGuiModalController::OpenScreenModal(int unusedParam) {
    g_pAppManager->m_pGuiManager->LoadScreen(7, 0);
    CGuiScreen* pScreen = g_pAppManager->m_pGuiManager->GetScreen(7);
    pScreen->SetScreenFlags(0x1F90);
    pScreen->m_eventDispatcher.RegisterCallback(5, this, OnGuiScreenEvent);
    pScreen->m_eventDispatcher.RegisterCallback(0x29, this, OnGuiScreenEvent);
    pScreen->ShowScreen(1);
}
