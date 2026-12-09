// Function: je_crt_00561c10
// Address:  0x00561c10 (181 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:36:36.228Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00561c10
/*
 * Notes:
 * CGuiLoadAreaScreen::TickLoadScreen advances the area-loading screen each frame, triggering the actual area load after an initial render frame and dismissing the load screen once the minimum display duration and frame threshold have elapsed.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiLoadAreaScreen` (derived from `CGuiBaseScreen`), storing `int m_nFrameCounter` at `+0x2c4`, `unsigned char m_bLoadTriggered` at `+0x2c8`, `float m_fMinDisplayTime` at `+0x2cc`, and `CExoString m_sAreaResRef` at `+0x2d0`.
 * - Global `g_pClientApp` holds `CClientWorldManager*` at `+0xa0` and `CGuiPanelSystem*` at `+0xb4`.
 * - Stack argument (`__thiscall`, `ret 0x4`): `float fDeltaTime`.
 * 
 * Algorithm & Side Effects:
 * - Caches `pWorld = g_pClientApp->m_pWorldManager` and calls base `CGuiBaseScreen::OnUpdate(fDeltaTime)`.
 * - If `!m_bLoadTriggered && m_nFrameCounter > 1`, closes panel `0x2c`, invokes `BeginAreaLoadState()`, loads the pending area via `pWorld->LoadAreaByName(&m_sAreaResRef, 0)`, calls `EndAreaLoadState()`, and sets `m_bLoadTriggered = 1`.
 * - If `m_bLoadTriggered && m_nFrameCounter > 15 && m_fMinDisplayTime < 0.0f`, closes panel `0x1f`.
 * - Increments `m_nFrameCounter` and subtracts `fDeltaTime` from `m_fMinDisplayTime`.
 * 
 * Compiler Codegen:
 * - Zero-frame function using `esi`/`edi`; `m_fMinDisplayTime < 0.0f` lowers to `fcomp 0.0f; test ah, 0x5; jp` and `m_fMinDisplayTime -= fDeltaTime` interleaves `add DWORD PTR [esi+0x2c4], 1` (`45/45`).
 */

#include "je_common.h"

class CClientWorldManager {
public:
    void LoadAreaByName(CExoString* pAreaName, int bFlags);
};

class CGuiPanelSystem {
public:
    void ClosePanel(int nPanelId);
};

class CClientApp {
public:
    unsigned char m_padA[0xa0];
    CClientWorldManager* m_pWorldManager;
    unsigned char m_padB[0x10];
    CGuiPanelSystem* m_pPanelSystem;
};

extern CClientApp* g_pClientApp;

extern void BeginAreaLoadState();
extern void EndAreaLoadState();

class CGuiBaseScreen {
public:
    void OnUpdate(float fDeltaTime);
};

class CGuiLoadAreaScreen : public CGuiBaseScreen {
public:
    void TickLoadScreen(float fDeltaTime);

    unsigned char m_padA[0x2c4];
    int m_nFrameCounter;
    unsigned char m_bLoadTriggered;
    unsigned char m_padFlag[3];
    float m_fMinDisplayTime;
    CExoString m_sAreaResRef;
};

void CGuiLoadAreaScreen::TickLoadScreen(float fDeltaTime) {
    CClientWorldManager* pWorld = g_pClientApp->m_pWorldManager;
    CGuiBaseScreen::OnUpdate(fDeltaTime);

    if (!m_bLoadTriggered && m_nFrameCounter > 1) {
        g_pClientApp->m_pPanelSystem->ClosePanel(0x2c);
        BeginAreaLoadState();
        pWorld->LoadAreaByName(&m_sAreaResRef, 0);
        EndAreaLoadState();
        m_bLoadTriggered = 1;
    }

    if (m_bLoadTriggered && m_nFrameCounter > 15 && m_fMinDisplayTime < 0.0f) {
        g_pClientApp->m_pPanelSystem->ClosePanel(0x1f);
    }

    m_nFrameCounter += 1;
    m_fMinDisplayTime -= fDeltaTime;
}
