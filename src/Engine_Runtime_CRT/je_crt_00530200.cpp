// Function: je_crt_00530200
// Address:  0x00530200 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:13:19.178Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00530200
/*
 * Notes:
 * CGuiConfirmDialog::OnCancelPressed handles cancellation of a confirmation dialog by closing screen 7, firing an optional member-function callback, closing screen 18 on the global GUI root, and hiding/clearing any active modal overlay.
 * 
 * Parameters: int nControlId and int nEvent (standard 8-byte __thiscall UI event callback signature returning with ret 8).
 * 
 * Key globals and fields: CGuiConfirmDialog::m_pGuiManager (+0x28, vtable +0x0 returns screen controller), embedded callback context m_cCallback at +0xE3E4 (with target pointer m_pTarget at +0xE400 and member function pointer m_pfnCallback at +0xE40C), and g_pAppManager->m_pGuiRoot (+0xB4, storing modal overlay pointer m_pModalOverlay at +0x54 with SetVisible(int) at vtable +0x44).
 * 
 * Algorithm: Calls m_pGuiManager->GetScreen()->CloseScreen(7). If both m_cCallback.m_pTarget and m_cCallback.m_pfnCallback are non-null, invokes (target->*fn)(&m_cCallback). Calls g_pAppManager->m_pGuiRoot->CloseScreen(18), then if m_pModalOverlay is non-null calls SetVisible(0) and nulls m_pModalOverlay.
 * 
 * Compiler codegen details: MSVC 7.1 pushes constant 7 early before the 0-argument virtual GetScreen() call and emits direct __thiscall member-pointer dispatch via call eax with ecx = m_pTarget.
 */

class CGuiScreen {
public:
    void CloseScreen(int nScreenId);
};

class CGuiManager {
public:
    virtual CGuiScreen* GetScreen();
};

class CGuiModalControl {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void SetVisible(int bVisible);
};

class CClientGuiRoot {
public:
    int m_nPad0[21];
    CGuiModalControl* m_pModalOverlay;

    void CloseScreen(int nScreenId);
};

class CAppManager {
public:
    int m_nPad0[45];
    CClientGuiRoot* m_pGuiRoot;
};

extern CAppManager* g_pAppManager;

class CCallbackTarget {
public:
    int m_nDummy;
};

struct SCallbackContext {
    int m_nPad0[7];
    CCallbackTarget* m_pTarget;
    int m_nPad1[2];
    void (CCallbackTarget::*m_pfnCallback)(SCallbackContext*);
};

class CGuiConfirmDialog {
public:
    int m_nPad0[10];
    CGuiManager* m_pGuiManager;
    int m_nPad1[14574];
    SCallbackContext m_cCallback;

    void OnCancelPressed(int nControlId, int nEvent);
};

void CGuiConfirmDialog::OnCancelPressed(int nControlId, int nEvent) {
    m_pGuiManager->GetScreen()->CloseScreen(7);
    if (m_cCallback.m_pTarget && m_cCallback.m_pfnCallback) {
        (m_cCallback.m_pTarget->*m_cCallback.m_pfnCallback)(&m_cCallback);
    }
    g_pAppManager->m_pGuiRoot->CloseScreen(18);
    CClientGuiRoot* pRoot = g_pAppManager->m_pGuiRoot;
    if (pRoot->m_pModalOverlay) {
        pRoot->m_pModalOverlay->SetVisible(0);
        pRoot->m_pModalOverlay = 0;
    }
}
