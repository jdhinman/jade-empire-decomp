// Function: je_crt_0055c030
// Address:  0x0055c030 (394 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:06:56.144Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055c030
/*
 * Notes:
 * CGuiInteractionPanel::HandleConfirmAction (0x0055c030, 394 bytes) processes a positive confirmation event for an active GUI interaction panel, coordinating object lookup, audio feedback, interaction start/stop/reset transitions, and panel dismissal.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx, CGuiInteractionPanel*): panel object with m_cTimer at +0x80, m_bCancelMode at +0xa00, m_oidTarget (CObjectId) at +0xa04, m_nInteractionMode at +0xa0c, and m_bDismissPending at +0xa10.
 * - pSubject ([esp+0x4], CActionSubject*): subject queried via virtual slot +0x44 (GetCreatureData) for a record containing m_nActionId at +0x2b4.
 * - nCount ([esp+0x8], int): event count; non-positive values return immediately.
 * 
 * Algorithm & Side Effects:
 * Returns early if nCount <= 0, m_cTimer.IsLocked() is non-zero, or pSubject->GetCreatureData() returns null. In cancel mode (m_bCancelMode != 0), resolves m_oidTarget through CClientExoApp::GetGameObject; if found, verifies IsReady() and !IsBusy(), stops the interaction via StopInteraction(0, -1), fires UI notification 0x14b, and returns immediately; if missing, marks m_bDismissPending = 1. In normal mode, reads nActionId from pSubject->GetCreatureData()->m_nActionId. If m_bDismissPending is clear, resolves m_oidTarget and either plays UI sound 0x14b at volume 1.0f and calls StartInteraction(1, nActionId, 0, m_nInteractionMode) or marks m_bDismissPending = 1 if missing; if already pending dismissal, resolves m_oidTarget and invokes ResetState(). Finally, if m_bDismissPending is set, calls RequestPanelClose(1, 0, 1).
 */

struct CObjectId {
    unsigned int m_nId;
};

class CNWSCreatureData {
public:
    int m_nPad0[173];
    int m_nActionId;
};

class CActionSubject {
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
    virtual CNWSCreatureData* GetCreatureData();
};

class CInteractiveObject {
public:
    int IsReady();
    int IsBusy();
    void ResetState();
    void StopInteraction(int nParam, int nFlags);
    void StartInteraction(int bEnable, int nActionId, int nFlags, int nMode);
};

class CAudioSystem {
public:
    void PlayUiSound(int nSoundId, float fVolume, int nArg2, int nArg3, int nArg4);
};

class CClientExoApp {
public:
    CAudioSystem* GetAudioSystem();
    CInteractiveObject* GetGameObject(CObjectId* pOid);
    void SendUiNotification(int nEventId);
    void RequestPanelClose(int nArg0, int nArg1, int nArg2);
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CPanelTimer {
public:
    int m_nState;
    int IsLocked();
};

class CGuiInteractionPanel {
public:
    int m_nPad0[32];
    CPanelTimer m_cTimer;
    int m_nPad1[607];
    int m_bCancelMode;
    CObjectId m_oidTarget;
    int m_nPad2;
    int m_nInteractionMode;
    int m_bDismissPending;

    void HandleConfirmAction(CActionSubject* pSubject, int nCount);
};

void CGuiInteractionPanel::HandleConfirmAction(CActionSubject* pSubject, int nCount) {
    if (nCount <= 0) {
        return;
    }
    if (m_cTimer.IsLocked()) {
        return;
    }
    if (!pSubject->GetCreatureData()) {
        return;
    }

    if (m_bCancelMode) {
        CObjectId oidTarget = m_oidTarget;
        CInteractiveObject* pObj = g_pAppManager->GetClientExoApp()->GetGameObject(&oidTarget);
        if (pObj) {
            if (!pObj->IsReady()) {
                return;
            }
            if (pObj->IsBusy()) {
                return;
            }
            pObj->StopInteraction(0, -1);
            g_pAppManager->GetClientExoApp()->SendUiNotification(0x14b);
            return;
        }
        m_bDismissPending = 1;
    } else {
        int nActionId = pSubject->GetCreatureData()->m_nActionId;
        if (!m_bDismissPending) {
            CObjectId oidTarget = m_oidTarget;
            CInteractiveObject* pObj = g_pAppManager->GetClientExoApp()->GetGameObject(&oidTarget);
            if (pObj) {
                CAudioSystem* pAudio = g_pAppManager->GetClientExoApp()->GetAudioSystem();
                pAudio->PlayUiSound(0x14b, 1.0f, 0, 0, 0);
                pObj->StartInteraction(1, nActionId, 0, m_nInteractionMode);
            } else {
                m_bDismissPending = 1;
            }
        } else {
            CObjectId oidTarget = m_oidTarget;
            CInteractiveObject* pObj = g_pAppManager->GetClientExoApp()->GetGameObject(&oidTarget);
            if (pObj) {
                pObj->ResetState();
            }
        }
    }

    if (m_bDismissPending) {
        g_pAppManager->GetClientExoApp()->RequestPanelClose(1, 0, 1);
    }
}
