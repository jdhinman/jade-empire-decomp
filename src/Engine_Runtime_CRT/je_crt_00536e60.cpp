// Function: je_crt_00536e60
// Address:  0x00536e60 (225 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:13:58.164Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00536e60
/*
 * Notes:
 * Handles a menu confirmation command event on a GUI menu handler (Engine_Runtime_CRT.cpp / UI event dispatch), opening confirmation dialog panel 7 and configuring either interactive confirmation callbacks or a blocked-action notice depending on current party/session state.
 * 
 * Parameters and Struct Layout (CConfirmMenuHandler, __thiscall, ret 0x8):
 * - this (+0x28): CGuiOwner* m_pGuiOwner (vtable slot 0 returns CGuiManager*).
 * - pSender ([esp+0x4], unused): originating control/widget pointer.
 * - pEventTag ([esp+0x8]): event tag checked against sentinel value (void*)1 or global tag address &g_nConfirmButtonTag (0x0075b528).
 * - CGuiDialogPanel (+0x2c4): embedded CGuiEventDispatcher m_eventDispatcher.
 * - Global g_pApp (0x0076c924) -> m_pGameSession (+0xa0) -> GetPartyState() (0x00424700) -> IsActionBlocked() (0x004eb950).
 * 
 * Algorithm and Side Effects:
 * - Returns immediately if pEventTag matches neither (void*)1 nor &g_nConfirmButtonTag.
 * - Displays panel 7 via m_pGuiOwner->GetGuiManager()->ShowPanel(7, 0) (0x005653b0).
 * - Queries g_pApp->m_pGameSession->GetPartyState()->IsActionBlocked():
 *   - When zero (action allowed): fetches dialog panel 7 via CGuiManager::GetDialogPanel(7) (0x0055d9f0), registers callback OnConfirmDialogResult (0x00536e10) on m_eventDispatcher (0x00521f30) for event IDs 5 and 0x29, and sets message string ref 0x1f97e via SetMessageStrRef (0x00533b10).
 *   - When non-zero (action blocked): sets dialog mode 1 via SetDialogMode (0x00533c00) and sets message string ref 0x1b217 via SetMessageStrRef.
 * 
 * Compiler Codegen Notes:
 * - Capturing CGuiManager* pMgr = m_pGuiOwner->GetGuiManager() and CGuiDialogPanel* pPanel = pMgr->GetDialogPanel(7) in locals before RegisterHandler/SetMessageStrRef forces MSVC 7.1 (/O2 /G7) to emit call DWORD PTR [edx/eax] before argument pushes, use lea ecx, [eax+0x2c4] instead of add ecx, 0x2c4, and keep both SetMessageStrRef epilogues separate without tail-merging.
 */

struct CGuiEventDispatcher {
    void RegisterHandler(int nEventId, void* pListener, void (*pfnCallback)(void*, void*));
};

struct CGuiDialogPanel {
    unsigned char m_pad00[0x2c4];
    CGuiEventDispatcher m_eventDispatcher; // +0x2c4

    void SetMessageStrRef(int nStrRef);
    void SetDialogMode(int nMode);
};

struct CGuiManager {
    void ShowPanel(int nPanelId, int bModal);
    CGuiDialogPanel* GetDialogPanel(int nPanelId);
};

struct CGuiOwner {
    virtual CGuiManager* GetGuiManager();
};

struct CPartyState {
    int IsActionBlocked();
};

struct CGameSession {
    CPartyState* GetPartyState();
};

struct CGameApplication {
    unsigned char m_pad00[0xa0];
    CGameSession* m_pGameSession; // +0xa0
};

extern CGameApplication* g_pApp;
extern int g_nConfirmButtonTag;
extern void OnConfirmDialogResult(void* pContext, void* pEvent);

struct CConfirmMenuHandler {
    unsigned char m_pad00[0x28];
    CGuiOwner* m_pGuiOwner; // +0x28

    void OnMenuCommand(void* pSender, void* pEventTag);
};

void CConfirmMenuHandler::OnMenuCommand(void* pSender, void* pEventTag)
{
    if (pEventTag == (void*)1 || pEventTag == &g_nConfirmButtonTag) {
        m_pGuiOwner->GetGuiManager()->ShowPanel(7, 0);
        if (g_pApp->m_pGameSession->GetPartyState()->IsActionBlocked() == 0) {
            CGuiManager* pMgr = m_pGuiOwner->GetGuiManager();
            CGuiDialogPanel* pPanel = pMgr->GetDialogPanel(7);
            pPanel->m_eventDispatcher.RegisterHandler(5, this, OnConfirmDialogResult);
            pMgr = m_pGuiOwner->GetGuiManager();
            pPanel = pMgr->GetDialogPanel(7);
            pPanel->m_eventDispatcher.RegisterHandler(0x29, this, OnConfirmDialogResult);
            pMgr = m_pGuiOwner->GetGuiManager();
            pMgr->GetDialogPanel(7)->SetMessageStrRef(0x1f97e);
        } else {
            CGuiManager* pMgr = m_pGuiOwner->GetGuiManager();
            pMgr->GetDialogPanel(7)->SetDialogMode(1);
            pMgr = m_pGuiOwner->GetGuiManager();
            pMgr->GetDialogPanel(7)->SetMessageStrRef(0x1b217);
        }
    }
}
