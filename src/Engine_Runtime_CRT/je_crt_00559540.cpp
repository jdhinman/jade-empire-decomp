// Function: je_crt_00559540
// Address:  0x00559540 (226 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:20:11.359Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00559540
/*
 * Notes:
 * Handles a delete-save command in the save/load GUI menu panel (Engine_Runtime_CRT.cpp / UI_GUI_Menus), resolving the target save-slot widget and presenting confirmation dialog panel 7 populated with the slot's label text.
 * 
 * Parameters and Struct Layout (CSaveMenuPanel::OnDeleteCommand, __thiscall, ret 0x8):
 * - pSender (void*, [esp+0x4] -> cast to CGuiWidget*): originating button or slot widget; vtable +0x48 IsEnabled(), +0x28c CExoString m_sLabel, +0x2c4 CGuiEventDispatcher m_eventDispatcher.
 * - pEventTag (void*, [esp+0x8]): event tag checked against (void*)1 or global &g_nConfirmButtonTag (0x0075b528).
 * - CSaveMenuPanel: +0xd4 CGuiListBox m_listSecondary, +0x620 CGuiListBox m_listPrimary (+0x658 flag bit 0x2 indicates active/visible primary list), +0x1f5c CGuiWidget m_btnDelete, +0x2acc CGuiEventDispatcher* m_pPendingTarget.
 * - Globals: g_nPlatformMode (0x0076c58c), g_pApp (0x0076c924, +0xb4 CGuiManager*), g_pExoBase (0x0076c588, +0x10 CTlkTable*).
 * 
 * Algorithm and Side Effects:
 * - Returns immediately if g_nPlatformMode == 1, if pEventTag matches neither 1 nor &g_nConfirmButtonTag, or if pWidget->IsEnabled() returns 0.
 * - If pWidget == &m_btnDelete, replaces pWidget with the selected item from m_listPrimary (when flag bit 0x2 is set) or m_listSecondary via CGuiListBox::GetSelectedWidget (0x00521c00).
 * - If pWidget is non-null, stores &pWidget->m_eventDispatcher in m_pPendingTarget, shows panel 7 (0x005653b0), retrieves panel 7 (0x0055d9f0), sets custom TLK token 0 to pWidget->m_sLabel (0x0065b170), sets prompt strref 0x77 (0x00533b10), and registers OnDeleteConfirmCallback (0x00559450) for events 5 and 0x29 (0x00521f30).
 * 
 * Compiler Codegen Notes:
 * - Accepting void* pSender and casting CGuiWidget* pWidget = (CGuiWidget*)pSender inside the body causes MSVC 7.1 (/O2) to allocate EBX for pWidget and EDI for pDialog (reusing EDI via add edi, 0x2c4 for the two RegisterHandler calls) instead of swapping EBX and EDI.
 */

#include "je_common.h"

struct CGuiEventDispatcher {
    void RegisterHandler(int nEventId, void* pListener, void (*pfnCallback)(void*, void*));
};

struct CGuiWidget {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual int IsEnabled();

    unsigned char m_pad04[0x288];
    CExoString m_sLabel;                   // +0x28c
    unsigned char m_pad294[0x30];
    CGuiEventDispatcher m_eventDispatcher; // +0x2c4
};

struct CGuiListBox {
    unsigned char m_pad00[0x38];
    unsigned char m_nFlags; // +0x38
    unsigned char m_pad39[0x513];

    CGuiWidget* GetSelectedWidget();
};

struct CGuiDialogPanel {
    unsigned char m_pad00[0x2c4];
    CGuiEventDispatcher m_eventDispatcher; // +0x2c4

    void SetMessageStrRef(int nStrRef);
};

struct CGuiManager {
    void ShowPanel(int nPanelId, int bModal);
    CGuiDialogPanel* GetDialogPanel(int nPanelId);
};

struct CGameApplication {
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager; // +0xb4
};

struct CTlkTable {
    void SetCustomToken(int nTokenId, const CExoString& sValue);
};

struct CExoBase {
    unsigned char m_pad00[0x10];
    CTlkTable* m_pTlkTable; // +0x10
};

extern int g_nPlatformMode;
extern int g_nConfirmButtonTag;
extern CGameApplication* g_pApp;
extern CExoBase* g_pExoBase;
extern void OnDeleteConfirmCallback(void* pContext, void* pEvent);

struct CSaveMenuPanel {
    unsigned char m_pad00[0xd4];
    CGuiListBox m_listSecondary;               // +0xd4 (size 0x54c -> +0x620)
    CGuiListBox m_listPrimary;                 // +0x620 (+0x38 = +0x658)
    unsigned char m_padB6C[0x13f0];
    CGuiWidget m_btnDelete;                    // +0x1f5c
    unsigned char m_pad2224[0x8a8];
    CGuiEventDispatcher* m_pPendingTarget;     // +0x2acc

    void OnDeleteCommand(void* pSender, void* pEventTag);
};

void CSaveMenuPanel::OnDeleteCommand(void* pSender, void* pEventTag)
{
    if (g_nPlatformMode == 1) {
        return;
    }
    if (pEventTag != (void*)1 && pEventTag != &g_nConfirmButtonTag) {
        return;
    }
    CGuiWidget* pWidget = (CGuiWidget*)pSender;
    if (pWidget->IsEnabled() == 0) {
        return;
    }
    if (pWidget == &m_btnDelete) {
        if ((m_listPrimary.m_nFlags & 0x2) != 0) {
            pWidget = m_listPrimary.GetSelectedWidget();
        } else {
            pWidget = m_listSecondary.GetSelectedWidget();
        }
    }
    if (pWidget != 0) {
        m_pPendingTarget = &pWidget->m_eventDispatcher;
        g_pApp->m_pGuiManager->ShowPanel(7, 0);
        CGuiDialogPanel* pDialog = g_pApp->m_pGuiManager->GetDialogPanel(7);
        g_pExoBase->m_pTlkTable->SetCustomToken(0, pWidget->m_sLabel);
        pDialog->SetMessageStrRef(0x77);
        pDialog->m_eventDispatcher.RegisterHandler(5, this, OnDeleteConfirmCallback);
        pDialog->m_eventDispatcher.RegisterHandler(0x29, this, OnDeleteConfirmCallback);
    }
}
