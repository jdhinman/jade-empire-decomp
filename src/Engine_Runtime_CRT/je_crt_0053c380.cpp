// Function: je_crt_0053c380
// Address:  0x0053c380 (274 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:28:28.775Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053c380
/*
 * Notes:
 * CMenuTransitionHandler::OnControlEvent handles UI control confirmation events (`nEventId == 1 || nEventId == (uint32_t)&g_kConfirmEventToken`, `ret 0x8`, ignoring the first `nSenderId` parameter) and transitions the front-end GUI state to panel 2.
 * 
 * When the event matches, it enables GUI input via `g_pAppManager->m_pGuiManager->SetInputEnabled(1)` (`m_pGuiManager` at `+0xb4` on `g_pAppManager` 0x0076c924, callee 0x0051bf00). It then obtains the owning manager via virtual `m_pOwner->GetGuiManager()` (`m_pOwner` at `+0x28`, vtable slot +0x00), looks up panel `0x6a` (`GetPanel` at 0x0055d9f0), and starts a fade transition on its embedded `CUIFadeWidget` at `+0x80` (`StartFade(1.0f, 0.0f, 0.05f, 0.5f, 0, 1)`, callee 0x0052a640).
 * 
 * Next, it switches the GUI manager's active group to 5 (0x005613a0), shows panel 2 non-modally (`ShowPanel(2, 0)` at 0x005653b0), sets panel 2 visible via virtual `SetVisible(1)` (vtable +0x3c), and refreshes it (0x00569e60). Finally, depending on global flag `g_bAlternateMenuMode` (0x0076c58c), it either shows panel `0x4a` non-modally and calls `ApplyPrimaryState(0)` (0x00569ac0) on panel 2, or calls `ApplySecondaryState(1, 0)` (0x0056a090) on panel 2.
 * 
 * Under MSVC 7.1 `/O2`, storing `pGui` and `pFadePanel` in locals prevents `push 0x6a` hoisting before the virtual call and produces `lea ecx, [eax+0x80]`, while the `if`/`else` branches naturally hoist the shared `push 0` argument above the branch to match all 73 instructions identically.
 */

#include "je_common.h"

struct CUIFadeWidget {
    void StartFade(float fFrom, float fTo, float fDelay, float fDuration, int32_t nMode, int32_t bActive);
};

class CUIPanel {
public:
    virtual void VFunc00() {}
    virtual void VFunc04() {}
    virtual void VFunc08() {}
    virtual void VFunc0C() {}
    virtual void VFunc10() {}
    virtual void VFunc14() {}
    virtual void VFunc18() {}
    virtual void VFunc1C() {}
    virtual void VFunc20() {}
    virtual void VFunc24() {}
    virtual void VFunc28() {}
    virtual void VFunc2C() {}
    virtual void VFunc30() {}
    virtual void VFunc34() {}
    virtual void VFunc38() {}
    virtual void SetVisible(int32_t bVisible) {}

    uint8_t m_pad04[0x7C];
    CUIFadeWidget m_fadeWidget;

    void RefreshMainView();
    void ApplyPrimaryState(int32_t nMode);
    void ApplySecondaryState(int32_t nMode, int32_t nSubMode);
};

class CGuiManager {
public:
    void SetInputEnabled(int32_t bEnabled);
    CUIPanel* GetPanel(int32_t nPanelId);
    void SetActiveGroup(int32_t nGroupId);
    void ShowPanel(int32_t nPanelId, int32_t bModal);
};

class CUIPanelOwner {
public:
    virtual CGuiManager* GetGuiManager() = 0;
};

struct CAppManager {
    uint8_t m_pad00[0xB4];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;
extern int32_t g_bAlternateMenuMode;
extern int32_t g_kConfirmEventToken;

class CMenuTransitionHandler {
public:
    uint8_t m_pad00[0x28];
    CUIPanelOwner* m_pOwner;

    void OnControlEvent(int32_t nSenderId, uint32_t nEventId);
};

void CMenuTransitionHandler::OnControlEvent(int32_t nSenderId, uint32_t nEventId) {
    if (nEventId == 1 || nEventId == (uint32_t)&g_kConfirmEventToken) {
        g_pAppManager->m_pGuiManager->SetInputEnabled(1);
        CGuiManager* pGui = m_pOwner->GetGuiManager();
        CUIPanel* pFadePanel = pGui->GetPanel(0x6A);
        pFadePanel->m_fadeWidget.StartFade(1.0f, 0.0f, 0.05f, 0.5f, 0, 1);
        g_pAppManager->m_pGuiManager->SetActiveGroup(5);
        g_pAppManager->m_pGuiManager->ShowPanel(2, 0);
        g_pAppManager->m_pGuiManager->GetPanel(2)->SetVisible(1);
        g_pAppManager->m_pGuiManager->GetPanel(2)->RefreshMainView();

        if (g_bAlternateMenuMode) {
            g_pAppManager->m_pGuiManager->ShowPanel(0x4A, 0);
            g_pAppManager->m_pGuiManager->GetPanel(2)->ApplyPrimaryState(0);
        } else {
            g_pAppManager->m_pGuiManager->GetPanel(2)->ApplySecondaryState(1, 0);
        }
    }
}
