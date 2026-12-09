// Function: je_ui_005713b0
// Address:  0x005713b0 (242 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:29:49.237Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005713b0
/*
 * Notes:
 * CPanelOptions::OnBackPressed (VA 0x005713b0, UI_GUI_Menus.cpp / cpaneloptions.cpp) handles backing out of the options menu, prompting the user with a confirmation dialog if display/gamma settings have unsaved changes, or playing a UI sound and returning to the parent panel otherwise.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelOptions instance (no stack arguments).
 * - g_pAppManager (0x0076c924): +0xB4 CGuiManager* (+0x88 int32_t m_nActiveOverlay), +0xB8 CRenderSystem* (+0xAC float m_fSavedGamma).
 * - CGuiConfirmDialog: +0x2C4 CGuiEventRouter m_eventRouter, +0x550 CGuiButton m_btnYes (size 0x2C4), +0x814 CGuiButton m_btnNo (size 0x2C4).
 * 
 * Algorithm & Side Effects:
 * 1. Reads CRenderSystem::m_fSavedGamma and compares it against CRenderSystem::GetCurrentGamma() (0x005d4e50) via x87 fucompp.
 * 2. When they differ, opens panel ID 7 via CGuiManager::OpenPanel(7, 0) (0x005653b0), retrieves the dialog via GetPanel(7) (0x0055d9f0, asserting at ".\\cpaneloptions.cpp" line 0x9A9 if null), sets prompt StrRef 0x1FCB7 (0x00533b10), Yes/No labels 0x8980 and 0x8981 (0x005292f0), and registers OnOptionsDiscardConfirm (0x0056f6b0) for events 5 and 0x29 (0x00521f30).
 * 3. Otherwise plays UI sound 10 (0x005613a0) and, if m_nActiveOverlay == 0, opens panel 0x69 (0x005653b0).
 * 
 * Compiler Codegen Notes:
 * Saving m_fSavedGamma into a local float before calling GetCurrentGamma() preserves the spill to [esp+0x4] and x87 fucompp; MSVC 7.1 (/O2) hoists g_pAppManager->m_pGuiManager into ECX before the jnp branch because both paths invoke a method on m_pGuiManager first.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CPanelOptions;
typedef void (*GuiEventCallback)(int32_t nEventId, CPanelOptions* pTarget);
extern void OnOptionsDiscardConfirm(int32_t nEventId, CPanelOptions* pTarget);

class CGuiEventRouter {
public:
    void RegisterCallback(int32_t nEventId, CPanelOptions* pTarget, GuiEventCallback pfnCallback);
};

class CGuiButton {
public:
    uint8_t m_pad00[0x2C4];

    void SetLabelStrRef(uint32_t nStrRef);
};

class CGuiConfirmDialog {
public:
    uint8_t m_pad00[0x2C4];
    CGuiEventRouter m_eventRouter;
    uint8_t m_pad2C5[0x28B];
    CGuiButton m_btnYes;
    CGuiButton m_btnNo;

    void SetPromptStrRef(uint32_t nStrRef);
};

class CGuiManager {
public:
    uint8_t m_pad00[0x88];
    int32_t m_nActiveOverlay;

    void PlayUISound(int32_t nSoundId);
    void OpenPanel(int32_t nPanelId, int32_t bModal);
    CGuiConfirmDialog* GetPanel(int32_t nPanelId);
};

class CRenderSystem {
public:
    uint8_t m_pad00[0xAC];
    float m_fSavedGamma;

    float GetCurrentGamma();
};

class CAppManager {
public:
    uint8_t m_pad00[0xB4];
    CGuiManager* m_pGuiManager;
    CRenderSystem* m_pRenderSystem;
};

extern CAppManager* g_pAppManager;

class CPanelOptions {
public:
    void OnBackPressed();
};

void CPanelOptions::OnBackPressed() {
    CRenderSystem* pRenderer = g_pAppManager->m_pRenderSystem;
    float fSavedGamma = pRenderer->m_fSavedGamma;
    if (pRenderer->GetCurrentGamma() != fSavedGamma) {
        g_pAppManager->m_pGuiManager->OpenPanel(7, 0);
        CGuiConfirmDialog* pDlg = g_pAppManager->m_pGuiManager->GetPanel(7);
        if (!pDlg) {
            g_pExoBase->m_pDebug->Assert(0x9A9, ".\\cpaneloptions.cpp", 0);
        }
        pDlg->SetPromptStrRef(0x1FCB7);
        pDlg->m_btnYes.SetLabelStrRef(0x8980);
        pDlg->m_btnNo.SetLabelStrRef(0x8981);
        pDlg->m_eventRouter.RegisterCallback(5, this, &OnOptionsDiscardConfirm);
        pDlg->m_eventRouter.RegisterCallback(0x29, this, &OnOptionsDiscardConfirm);
    } else {
        g_pAppManager->m_pGuiManager->PlayUISound(10);
        if (g_pAppManager->m_pGuiManager->m_nActiveOverlay == 0) {
            g_pAppManager->m_pGuiManager->OpenPanel(0x69, 0);
        }
    }
}
