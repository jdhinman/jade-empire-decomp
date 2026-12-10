// Function: je_crt_004594a0
// Address:  0x004594a0 (266 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:47:56.776Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004594a0
/*
 * Notes:
 * CNotificationManager::Update ticks the front entry of the global HUD notification queue, manages the lifetime of panel `0x4c`, and triggers 0.75-second fade-in and fade-out transitions in the client GUI subsystem.
 * 
 * Parameters and struct layout:
 * - `fDeltaTime` (`float`, `[esp+0x4]`): elapsed frame time in seconds.
 * - `g_pClientExoApp` (`0x76c924`, `CClientExoApp*`): holds `CGuiManager* m_pGuiManager` at `+0xb4` with `GetPanel(int32_t)` (`0x55d9f0`), `ClosePanel(int32_t)` (`0x5613a0`), and `OpenPanel(int32_t, int32_t)` (`0x5653b0`).
 * - `g_aNotifications` (`0x76c624`, `CNotificationQueue`): dynamic array of `CNotificationEntry*` with `m_nCount` at `+0x00` and `m_pElements` at `+0x08` (`0x76c62c`).
 * - `CNotificationEntry`: `+0x00` (`uint32_t m_nStrRef`), `+0x04` (`float m_fTimeRemaining`), with non-trivial destructor (`0x4593a0`) that removes the entry from the queue before `operator delete` (`0x6b2306`).
 * - `CGuiNotificationPanel`: provides `SetMessage(uint32_t)` (`0x554500`) and `StartFade(int32_t bFadeIn, float fDuration)` (`0x554510`).
 * 
 * Algorithm and side effects:
 * Looks up active panel `0x4c`. If `g_aNotifications.m_nCount <= 0`, closes panel `0x4c` if it is currently open and returns. Otherwise retrieves `pEntry = g_aNotifications.m_pElements[0]`, saves `fPrevTime = pEntry->m_fTimeRemaining`, subtracts `fDeltaTime`, and writes back `fNewTime`. If `fNewTime < 0.0f`, deletes `pEntry` (destructor + `operator delete`) and returns. Otherwise opens panel `0x4c` with a 0.75-second fade-in if not already open, updates its text to `pEntry->m_nStrRef`, and when `fPrevTime > 0.75f && fNewTime < 0.75f && g_aNotifications.m_nCount == 1`, starts a 0.75-second fade-out.
 * 
 * Compiler codegen notes:
 * MSVC 7.1 `/O2` tail-call optimizes `ClosePanel(0x4c)` (`mov DWORD PTR [esp+0x4], 0x4c; jmp`), allocates a single local float slot for `fPrevTime` (`push ecx`), reuses the `fDeltaTime` stack slot (`[esp+0x10]`) for `fNewTime`, and emits exact `test ah, 0x5; jp` (`<`) and `test ah, 0x41; jne` (`>`) x87 checks across all 79 instructions.
 */

#include "je_common.h"

struct CGuiNotificationPanel {
    void SetMessage(uint32_t nStrRef);
    void StartFade(int32_t bFadeIn, float fDuration);
};

struct CGuiManager {
    CGuiNotificationPanel* GetPanel(int32_t nPanelID);
    void ClosePanel(int32_t nPanelID);
    void OpenPanel(int32_t nPanelID, int32_t nParam);
};

struct CClientExoApp {
    uint8_t m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
};

struct CNotificationEntry {
    uint32_t m_nStrRef;
    float m_fTimeRemaining;

    ~CNotificationEntry();
};

struct CNotificationQueue {
    int32_t m_nCount;
    int32_t m_nAllocated;
    CNotificationEntry** m_pElements;
};

extern CClientExoApp* g_pClientExoApp;
extern CNotificationQueue g_aNotifications;

struct CNotificationManager {
    void Update(float fDeltaTime);
};

void CNotificationManager::Update(float fDeltaTime) {
    CGuiNotificationPanel* pPanel = g_pClientExoApp->m_pGuiManager->GetPanel(0x4c);
    if (g_aNotifications.m_nCount <= 0) {
        if (pPanel) {
            g_pClientExoApp->m_pGuiManager->ClosePanel(0x4c);
        }
        return;
    }

    CNotificationEntry* pEntry = g_aNotifications.m_pElements[0];
    float fPrevTime = pEntry->m_fTimeRemaining;
    float fNewTime = fPrevTime - fDeltaTime;
    pEntry->m_fTimeRemaining = fNewTime;
    if (fNewTime < 0.0f) {
        delete pEntry;
        return;
    }

    if (!pPanel) {
        g_pClientExoApp->m_pGuiManager->OpenPanel(0x4c, 0);
        pPanel = g_pClientExoApp->m_pGuiManager->GetPanel(0x4c);
        pPanel->StartFade(1, 0.75f);
    }

    pPanel->SetMessage(pEntry->m_nStrRef);

    if (fPrevTime > 0.75f && fNewTime < 0.75f && g_aNotifications.m_nCount == 1) {
        pPanel->StartFade(0, 0.75f);
    }
}
