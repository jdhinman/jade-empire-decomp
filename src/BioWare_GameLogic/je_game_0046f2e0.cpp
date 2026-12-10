// Function: je_game_0046f2e0
// Address:  0x0046f2e0 (110 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:49:19.180Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f2e0
/*
 * Notes:
 * CCombatTargetTracker::SetMode updates the tracker's combat targeting mode, clearing the tracked object ID when set to 0 or validating faction standing against the controlled creature for modes 1 and 2.
 * 
 * Parameters: unsigned int nMode (requested targeting mode; ret 4).
 * 
 * Key globals and fields: CCombatTargetTracker::m_oidTarget (+0x0), m_nMode (+0x1C), m_pOwner (+0x28). Globals: g_oidInvalid (0x75B394, 0xFFFFFFFF), g_pAppManager->m_pClientExoApp (+0xA0, GetControlledCreature), and g_pFactionManager->m_cTable (+0x4, GetStanding(int, int) returning unsigned char). CNWSCreature exposes virtual GetFactionInfo() at vtable +0x7C with team ID at +0x8.
 * 
 * Algorithm: Returns immediately if m_nMode == nMode. If nMode == 0, resets m_oidTarget = g_oidInvalid and returns. If 0 < nMode <= 2, queries the team IDs of the controlled creature and m_pOwner, looks up their standing via GetStanding(ownerTeam, playerTeam), and sets m_nMode = (standing == 100) ? nMode : 0.
 * 
 * Compiler codegen details: MSVC 7.1 shrink-wraps push edi inside the (0, 2] branch and lowers (standing == 100) ? nMode : 0 into branchless sub al, 0x64 / neg al / sbb eax, eax / not eax / and eax, ebx.
 */

extern unsigned int g_oidInvalid;

struct CFactionInfo {
    int m_nPad0[2];
    int m_nTeamId;
};

class CNWSCreature {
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
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual CFactionInfo* GetFactionInfo();
};

class CClientExoApp {
public:
    CNWSCreature* GetControlledCreature();
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CFactionTable {
public:
    unsigned char GetStanding(int nTeamA, int nTeamB);
};

class CFactionManager {
public:
    int m_nPad0;
    CFactionTable m_cTable;
};

extern CFactionManager* g_pFactionManager;

class CCombatTargetTracker {
public:
    unsigned int m_oidTarget;
    int m_nPad0[6];
    unsigned int m_nMode;
    int m_nPad1[2];
    CNWSCreature* m_pOwner;

    void SetMode(unsigned int nMode);
};

void CCombatTargetTracker::SetMode(unsigned int nMode) {
    if (m_nMode == nMode) {
        return;
    }
    if (nMode != 0) {
        if (nMode > 0 && nMode <= 2) {
            int nPlayerTeam = g_pAppManager->GetClientExoApp()->GetControlledCreature()->GetFactionInfo()->m_nTeamId;
            int nOwnerTeam = m_pOwner->GetFactionInfo()->m_nTeamId;
            unsigned char nStanding = g_pFactionManager->m_cTable.GetStanding(nOwnerTeam, nPlayerTeam);
            m_nMode = (nStanding == 100) ? nMode : 0;
        }
    } else {
        m_oidTarget = g_oidInvalid;
    }
}
