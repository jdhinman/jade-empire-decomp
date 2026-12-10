// Function: je_crt_004567c0
// Address:  0x004567c0 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:24:26.968Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004567c0
/*
 * Notes:
 * Role & Subsystem:
 * CHealthBarComponent::AdjustHealthAndNotify applies a floating-point delta to a character resource/health gauge in the Aurora Engine runtime (Engine_Runtime_CRT / character HUD linkage) and flags the HUD status panel (panel ID 39 / 0x27) as dirty whenever the owning object is player-controlled.
 * 
 * Parameters & Key Struct Layout:
 * - this (CHealthBarComponent*, ecx): Resource gauge object holding m_fValue at +0x04 and m_oidOwner (unsigned long) at +0x14.
 * - fDelta (float): Floating-point adjustment forwarded to same-TU member ApplyDelta(float).
 * - Global g_pAppManager (CAppManager*): Provides CClientExoApp* at +0xa0 and CGuiManager* at +0xb4.
 * - CGuiPanel: +0x1938 m_bDirty flag set to 1 to trigger a HUD redraw.
 * 
 * Algorithm & Side Effects:
 * 1. Calls ApplyDelta(fDelta) on this.
 * 2. Looks up the owner object via g_pAppManager->m_pClientApp->FindObject(&m_oidOwner).
 * 3. If the owner exists and virtual IsPlayerControlled() (+0x28) returns non-zero, checks g_pAppManager->m_pGuiManager->GetPanel(39) != 0 and sets panel->m_bDirty = 1.
 * 
 * Compiler Codegen Details:
 * Defining ApplyDelta out-of-line as __declspec(noinline) in the same translation unit enables MSVC 7.1 (/O2) interprocedural register-clobber analysis: because ApplyDelta clobbers ecx while preserving edx, the compiler saves this in edx across the call (mov edx, ecx) and passes &m_oidOwner via add edx, 0x14; push edx without spilling esi, matching all 28 instructions with stack_delta == 0.
 */

class CGuiPanel {
public:
    int m_nPad0[1614];
    int m_bDirty;
};

class CGuiManager {
public:
    CGuiPanel* GetPanel(int nPanelId);
};

class CGameObject {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual int IsPlayerControlled();
};

class CClientExoApp {
public:
    CGameObject* FindObject(unsigned long* pOid);
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientApp;
    int m_nPadA4[4];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

class CHealthBarComponent {
public:
    int m_nPad0;
    float m_fValue;
    int m_nPad8[3];
    unsigned long m_oidOwner;

    __declspec(noinline) void ApplyDelta(float fDelta);

    void AdjustHealthAndNotify(float fDelta);
};

void CHealthBarComponent::AdjustHealthAndNotify(float fDelta) {
    ApplyDelta(fDelta);
    CGameObject* pObj = g_pAppManager->m_pClientApp->FindObject(&m_oidOwner);
    if (pObj != 0 && pObj->IsPlayerControlled() != 0) {
        if (g_pAppManager->m_pGuiManager->GetPanel(39) != 0) {
            g_pAppManager->m_pGuiManager->GetPanel(39)->m_bDirty = 1;
        }
    }
}

extern int g_nDeltaScratch;

__declspec(noinline) void CHealthBarComponent::ApplyDelta(float fDelta) {
    float fNew = fDelta - m_fValue;
    if (fDelta > 0.0f) {
        m_fValue = fNew;
    }
    g_nDeltaScratch = 1 << g_nDeltaScratch;
}
