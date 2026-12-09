// Function: je_crt_00541990
// Address:  0x00541990 (197 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:40:23.756Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00541990
/*
 * Notes:
 * CGuiCombatPanel::OnUpdate (0x00541990, 197 bytes) drives per-frame updates for the combat HUD panel, handling deferred refreshes, queued player actions, and elapsed/cooldown timers before delegating to the base panel update.
 * 
 * Parameters:
 * - this (ecx): CGuiCombatPanel with m_bNeedsRefresh (+0x182c), m_nPendingActionIndex (+0x1830), m_fElapsedTimer (+0x1834), m_fCooldownTimer (+0x1838), and m_bTimerActive (+0x183c).
 * - float fDeltaTime ([esp+0x4]): Elapsed frame time in seconds.
 * 
 * Algorithm and side effects:
 * 1. Fetches pPlayer = g_pGameApp->m_pWorld->GetActivePlayer() (0x0076c924 -> +0xa0 -> 0x00424700). If non-null and pPlayer->CheckStateFlag(0x36) (0x004b81f0) returns non-zero, aborts immediately without updating the panel.
 * 2. If m_bNeedsRefresh is non-zero, calls virtual RefreshPanelState(1) (vtable +0x68) and clears m_bNeedsRefresh to 0.
 * 3. If m_nPendingActionIndex >= 0 and GetActivePlayer() is non-null, calls TriggerPendingAction(m_nPendingActionIndex) (0x00540f70) and resets m_nPendingActionIndex to -1.
 * 4. If m_bTimerActive is non-zero, accumulates m_fElapsedTimer += fDeltaTime.
 * 5. If m_fCooldownTimer > 0.0f (x87 fcomp 0.0f / test ah, 0x41 / jne), decrements m_fCooldownTimer -= fDeltaTime.
 * 6. Calls base CGuiPanelBase::UpdatePanel(fDeltaTime) (0x0051c9c0).
 * 
 * Compiler notes:
 * Matches all 50 instructions on the first compile with zero stack delta and exact x87 float-comparison flag mask (0x41) and float argument forwarding.
 */

class CGamePlayer {
public:
    int CheckStateFlag(int nFlagId);
};

class CGameWorld {
public:
    CGamePlayer* GetActivePlayer();
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pWorld;
};

extern CGameApp* g_pGameApp;

class CGuiPanelBase {
public:
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void RefreshPanelState(int bForce);

    void UpdatePanel(float fDeltaTime);
};

class CGuiCombatPanel : public CGuiPanelBase {
public:
    unsigned char m_pad04[0x1828];
    int m_bNeedsRefresh;
    int m_nPendingActionIndex;
    float m_fElapsedTimer;
    float m_fCooldownTimer;
    int m_bTimerActive;

    void TriggerPendingAction(int nActionIndex);
    void OnUpdate(float fDeltaTime);
};

void CGuiCombatPanel::OnUpdate(float fDeltaTime) {
    CGamePlayer* pPlayer = g_pGameApp->m_pWorld->GetActivePlayer();
    if (pPlayer && pPlayer->CheckStateFlag(0x36)) {
        return;
    }

    if (m_bNeedsRefresh) {
        RefreshPanelState(1);
        m_bNeedsRefresh = 0;
    }

    if (m_nPendingActionIndex >= 0 && g_pGameApp->m_pWorld->GetActivePlayer()) {
        TriggerPendingAction(m_nPendingActionIndex);
        m_nPendingActionIndex = -1;
    }

    if (m_bTimerActive) {
        m_fElapsedTimer += fDeltaTime;
    }

    if (m_fCooldownTimer > 0.0f) {
        m_fCooldownTimer -= fDeltaTime;
    }

    UpdatePanel(fDeltaTime);
}
