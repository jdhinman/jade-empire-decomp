// Function: je_crt_0055d3d0
// Address:  0x0055d3d0 (366 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:58:29.297Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055d3d0
/*
 * Notes:
 * CLevelUpScreen::ApplyStatChanges commits the player's pending Body, Spirit, and Mind attribute allocations from the level-up screen onto the primary player creature returned by g_pAppManager->m_pServerExoApp->GetPrimaryPlayer(). When a player object exists, it writes the updated attributes into m_nBody (+0x93c), m_nSpirit (+0x940), and m_nMind (+0x944) by summing base values (+0x4d4c..+0x4d54) with pending deltas (+0x4d64..+0x4d6c). It updates maximum Health (vtable +0xf0) and maximum Focus (vtable +0xf4) by adding 10 points per allocated Body/Mind point via subtraction of (int)(delta * -10.0f), refills current Health and Focus from unsigned GetMaxHealth (+0xe0) and GetMaxFocus (+0xe4) (emitting MSVC's unsigned-to-float 4294967296.0f bias), expands and refills the embedded CChiPool (+0x484) by +10.0f per Spirit point, and copies m_nRemainingPoints (+0x4d70) to pPlayer+0x958.
 */

struct CChiPool {
    unsigned int m_pad00;
    float m_fMaxChi;

    void SetMaxChi(float fMaxChi, int bClamp);
    void SetCurrentChi(float fChi);
};

struct CPlayerCreature {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB4() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC4() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncCC() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD4() = 0;
    virtual void VFuncD8() = 0;
    virtual void VFuncDC() = 0;
    virtual unsigned int GetMaxHealth() = 0;
    virtual unsigned int GetMaxFocus() = 0;
    virtual void VFuncE8() = 0;
    virtual void VFuncEC() = 0;
    virtual void SetMaxHealth(int nHealth) = 0;
    virtual void SetMaxFocus(int nFocus) = 0;

    unsigned int m_pad04[288];
    CChiPool m_cChiPool;
    unsigned int m_pad48C[300];
    int m_nBody;
    int m_nSpirit;
    int m_nMind;
    unsigned int m_pad948[4];
    int m_nRemainingPoints;

    void SetCurrentHealth(float fHealth, int bNotify);
    void SetCurrentFocus(float fFocus, int bNotify);
};

struct CServerExoApp {
    CPlayerCreature* GetPrimaryPlayer();
};

struct CAppManager {
    unsigned int m_pad00[40];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

struct CLevelUpScreen {
    unsigned int m_pad00[4947];
    int m_nBaseBody;
    int m_nBaseSpirit;
    int m_nBaseMind;
    int m_nBaseHealth;
    int m_nBaseChi;
    int m_nBaseFocus;
    int m_nAddedBody;
    int m_nAddedSpirit;
    int m_nAddedMind;
    int m_nRemainingPoints;

    void ApplyStatChanges();
};

void CLevelUpScreen::ApplyStatChanges() {
    CPlayerCreature* pPlayer = g_pAppManager->m_pServerExoApp->GetPrimaryPlayer();
    if (pPlayer != 0) {
        pPlayer->m_nBody = m_nBaseBody + m_nAddedBody;
        pPlayer->m_nSpirit = m_nBaseSpirit + m_nAddedSpirit;
        pPlayer->m_nMind = m_nBaseMind + m_nAddedMind;
        pPlayer->SetMaxHealth(m_nBaseHealth - (int)((float)m_nAddedBody * -10.0f));
        pPlayer->SetMaxFocus(m_nBaseFocus - (int)((float)m_nAddedMind * -10.0f));
        unsigned int nMaxH = pPlayer->GetMaxHealth();
        pPlayer->SetCurrentHealth((float)nMaxH, 0);
        unsigned int nMaxF = pPlayer->GetMaxFocus();
        pPlayer->SetCurrentFocus((float)nMaxF, 0);
        pPlayer->m_cChiPool.SetMaxChi((float)m_nAddedSpirit * 10.0f + pPlayer->m_cChiPool.m_fMaxChi, 1);
        pPlayer->m_cChiPool.SetCurrentChi(pPlayer->m_cChiPool.m_fMaxChi);
        pPlayer->m_nRemainingPoints = m_nRemainingPoints;
    }
}
