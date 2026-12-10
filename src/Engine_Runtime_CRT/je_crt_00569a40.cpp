// Function: je_crt_00569a40
// Address:  0x00569a40 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:39:49.813Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00569a40
/*
 * Notes:
 * CModalPromptHandler::OpenPrompt (0x00569a40, 115 B) in Engine_Runtime_CRT.cpp opens GUI modal screen 7 when the GUI manager is initialized, configures its prompt state, and binds event callbacks for confirm/cancel results (falling back to immediate completion if GUI is unavailable).
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> EDI): CModalPromptHandler* instance receiving prompt callbacks via OnPromptResult (0x00569940).
 * - g_pAppManager (0x0076c924) -> m_pGuiManager (+0xb4): CGuiManager* (+0x88 int m_bInitialized).
 * - CGuiManager methods: ShowScreen(7, 0) (0x005653b0), GetScreen(7) (0x0055d9f0).
 * - CGuiScreen: SetScreenState(0x7a) (0x00533b10); +0x2c4 embedded CGuiEventHub m_eventHub with RegisterCallback (0x00521f30).
 * 
 * Algorithm & Side Effects:
 * - Fetches pGui = g_pAppManager->GetGuiManager() and checks pGui->m_bInitialized != 0.
 * - If initialized: shows screen 7 via ShowScreen(7, 0), retrieves pScreen = GetScreen(7), calls pScreen->SetScreenState(0x7a), and registers (this, &CModalPromptHandler::OnPromptResult) on pScreen->m_eventHub for both event ID 5 and event ID 9.
 * - If not initialized: invokes this->OnPromptResult(0, 1) directly as a default fallback.
 * 
 * Compiler Codegen & Modding Notes:
 * - Passing a single-inheritance pointer-to-member (&CModalPromptHandler::OnPromptResult) directly into CGuiEventHub::RegisterCallback emits clean 4-byte immediate function address pushes (push 0x569940) and matches all 38 instructions byte-for-byte.
 * - Modders bypassing confirmation prompts or remapping modal GUI screen IDs can patch screen ID 7, state 0x7a, or force the fallback call to OnPromptResult(0, 1).
 */

class CModalPromptHandler;

class CGuiEventHub {
public:
    void RegisterCallback(int nEventId, CModalPromptHandler* pTarget, void (CModalPromptHandler::*pfnCallback)(int, int));
};

class CGuiScreen {
public:
    unsigned char m_pad00[0x2c4];
    CGuiEventHub m_eventHub;

    void SetScreenState(int nState);
};

class CGuiManager {
public:
    unsigned char m_pad00[0x88];
    int m_bInitialized;

    void ShowScreen(int nScreenId, int nArg1);
    CGuiScreen* GetScreen(int nScreenId);
};

struct CAppManager {
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager;

    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CAppManager* g_pAppManager;

class CModalPromptHandler {
public:
    void OnPromptResult(int nParam0, int nParam1);
    void OpenPrompt();
};

void CModalPromptHandler::OpenPrompt() {
    CGuiManager* pGui = g_pAppManager->GetGuiManager();
    if (pGui->m_bInitialized != 0) {
        pGui->ShowScreen(7, 0);
        CGuiScreen* pScreen = g_pAppManager->GetGuiManager()->GetScreen(7);
        pScreen->SetScreenState(0x7a);
        pScreen->m_eventHub.RegisterCallback(5, this, &CModalPromptHandler::OnPromptResult);
        pScreen->m_eventHub.RegisterCallback(9, this, &CModalPromptHandler::OnPromptResult);
    } else {
        OnPromptResult(0, 1);
    }
}
