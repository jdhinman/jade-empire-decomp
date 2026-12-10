// Function: je_game_004eeae0
// Address:  0x004eeae0 (338 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:15:02.257Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004eeae0
/*
 * Notes:
 * CPlayerCreature::HandleHenchmanResurrection checks whether the player's active follower can be restored or resurrected after combat and either refreshes the follower's recovery state or applies the resurrection game effect.
 * 
 * Signature & Parameters:
 * - this (ECX): CPlayerCreature* (derived from CCreature) accessing m_bInCombat (+0x588), m_aHenchmen (+0xaa8, stride 0x8c / 140 bytes per entry, m_bNeedsResurrect at entry +0x00), m_nActiveHenchmanIndex (+0x1144, unsigned char, 0xFF if invalid), and m_pCombatState (+0x117c, m_bCanResurrect at +0x50).
 * - pHenchman (esp+0x04): CCreature* pointer to the active henchman/follower creature.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes bSuccess = 0. Only proceeds if the player is either out of combat or m_pCombatState->m_bCanResurrect is non-zero, and the player does not have creature states 9 (dead) or 8 (dying).
 * 2. If m_nActiveHenchmanIndex == 0xFF, fires CExoDebug::Assert at cplayercreature.cpp line 0x8a3 ("Bad henchman index in HandleHenchmanResurrection") and leaves bSuccess = 0.
 * 3. If the henchman entry's m_bNeedsResurrect flag is clear and pHenchman does not have state 9: checks whether pHenchman->GetCurrentHitPoints() < pHenchman->GetMaxHitPoints() (vtable +0xe0) and !pHenchman->IsActionBlocked(); if so, calls RefreshHenchmanUI(m_nActiveHenchmanIndex) and sets bSuccess = 1.
 * 4. Otherwise (henchman needs resurrection or has state 9): clears pHenchman's combat state via SetInCombat(0) if set, creates effect type 0x23 via g_pAppManager->m_pServerInternal->CreateEffect(0x23, 0), sets integer parameter 0 to 1, applies the effect via ApplyEffect(pEffect, 0, 0), calls RefreshHenchmanUI, clears m_bNeedsResurrect, and sets bSuccess = 1.
 * 
 * Codegen Details:
 * Single-exit control flow (int bSuccess = 0; nested if/else-if/else; return bSuccess;) causes MSVC 7.1 to allocate bSuccess into edi at prologue (xor edi, edi), reuse edi for both combat comparisons and both return-0 epilogues, push ebp for GetMaxHitPoints, and tail-duplicate return-1 epilogues on both success paths.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CGameEffect {
public:
    void SetInteger(int nIndex, int nValue);
};

class CServerExoAppInternal {
public:
    CGameEffect* CreateEffect(int nEffectType, int bFlag);
};

class CAppManager {
public:
    int m_nPad0[40];
    CServerExoAppInternal* m_pServerInternal;
};

extern CAppManager* g_pAppManager;

struct SCombatState {
    int m_nPad0[20];
    int m_bCanResurrect;
};

struct SHenchmanInfo {
    int m_bNeedsResurrect;
    int m_nPad4[34];
};

class CCreature {
public:
    virtual void Method00();
    virtual void Method04();
    virtual void Method08();
    virtual void Method0c();
    virtual void Method10();
    virtual void Method14();
    virtual void Method18();
    virtual void Method1c();
    virtual void Method20();
    virtual void Method24();
    virtual void Method28();
    virtual void Method2c();
    virtual void Method30();
    virtual void Method34();
    virtual void Method38();
    virtual void Method3c();
    virtual void Method40();
    virtual void Method44();
    virtual void Method48();
    virtual void Method4c();
    virtual void Method50();
    virtual void Method54();
    virtual void Method58();
    virtual void Method5c();
    virtual void Method60();
    virtual void Method64();
    virtual void Method68();
    virtual void Method6c();
    virtual void Method70();
    virtual void Method74();
    virtual void Method78();
    virtual void Method7c();
    virtual void Method80();
    virtual void Method84();
    virtual void Method88();
    virtual void Method8c();
    virtual void Method90();
    virtual void Method94();
    virtual void Method98();
    virtual void Method9c();
    virtual void Methoda0();
    virtual void Methoda4();
    virtual void Methoda8();
    virtual void Methodac();
    virtual void Methodb0();
    virtual void Methodb4();
    virtual void Methodb8();
    virtual void Methodbc();
    virtual void Methodc0();
    virtual void Methodc4();
    virtual void Methodc8();
    virtual void Methodcc();
    virtual void Methodd0();
    virtual void Methodd4();
    virtual void Methodd8();
    virtual void Methoddc();
    virtual int GetMaxHitPoints();

    int m_nPad4[353];
    int m_bInCombat;

    int HasState(int nState);
    int GetCurrentHitPoints();
    int IsActionBlocked();
    void SetInCombat(int bInCombat);
    void ApplyEffect(CGameEffect* pEffect, int nParam1, int nParam2);
};

class CPlayerCreature : public CCreature {
public:
    int m_nPad58c[327];
    SHenchmanInfo m_aHenchmen[12];
    int m_nPad1138[3];
    unsigned char m_nActiveHenchmanIndex;
    unsigned char m_nPad1145[3];
    int m_nPad1148[13];
    SCombatState* m_pCombatState;

    void RefreshHenchmanUI(int nHenchmanIndex);
    int HandleHenchmanResurrection(CCreature* pHenchman);
};

int CPlayerCreature::HandleHenchmanResurrection(CCreature* pHenchman) {
    int bSuccess = 0;
    if ((!m_bInCombat || m_pCombatState->m_bCanResurrect) && !HasState(9) && !HasState(8)) {
        if (m_nActiveHenchmanIndex == 0xFF) {
            g_pExoBase->m_pDebug->Assert(0x8a3, ".\\cplayercreature.cpp", "Bad henchman index in HandleHenchmanResurrection");
        } else if (m_aHenchmen[m_nActiveHenchmanIndex].m_bNeedsResurrect == 0 && pHenchman->HasState(9) == 0) {
            if (pHenchman->GetCurrentHitPoints() < pHenchman->GetMaxHitPoints() && pHenchman->IsActionBlocked() == 0) {
                RefreshHenchmanUI(m_nActiveHenchmanIndex);
                bSuccess = 1;
            }
        } else {
            if (pHenchman->m_bInCombat != 0) {
                pHenchman->SetInCombat(0);
            }
            CGameEffect* pEffect = g_pAppManager->m_pServerInternal->CreateEffect(0x23, 0);
            pEffect->SetInteger(0, 1);
            pHenchman->ApplyEffect(pEffect, 0, 0);
            RefreshHenchmanUI(m_nActiveHenchmanIndex);
            m_aHenchmen[m_nActiveHenchmanIndex].m_bNeedsResurrect = 0;
            bSuccess = 1;
        }
    }
    return bSuccess;
}
