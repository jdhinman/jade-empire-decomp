// Function: je_game_00483ca0
// Address:  0x00483ca0 (226 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:23:36.289Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483ca0
/*
 * Notes:
 * NWScript virtual machine command handler (BioWare_GameLogic.cpp / CNWVirtualMachineCommands) that checks whether a given target creature is alive, hostile to the player, and can currently see/target the player when the player's state is non-positive, pushing 1 or 0 onto the VM stack.
 * 
 * Parameters and Globals (CNWVirtualMachineCommands::ExecuteCommandGetIsEnemyVisible, __thiscall, ret 0x8):
 * - nCommandId (int, unused), nNumParams (int, unused).
 * - g_pApp (0x0076c924): +0x9c CVirtualMachine* m_pVirtualMachine, +0xa0 CGameSession* m_pGameSession.
 * - g_pRules (0x0076c928): +0x4 CFactionManager m_factionManager.
 * - CNWSObject: vtable +0x28 IsInvalidOrDead(), vtable +0x7c GetFactionInfo() (returns CFactionInfo* with int m_nFactionId at +0x8).
 * 
 * Algorithm and Side Effects:
 * - Initializes bResult = 0 and pops an object ID via CVirtualMachine::StackPopObject (0x00694ca0); returns -100 (0xffffff9c) on stack underflow.
 * - Resolves pTarget via CGameSession::GetObjectByID (0x004611b0). If pTarget is non-null and IsInvalidOrDead() returns 0, fetches pPlayer via CGameSession::GetPlayerCreature (0x00424700).
 * - If pPlayer is non-null and pPlayer->GetAlertState() (0x004ec900) <= 0, retrieves both faction IDs, tests !g_pRules->m_factionManager.IsFactionFriendly(nTargetFaction, nPlayerFaction) (0x00455f40), and tests pTarget->CanSeeObject(pPlayer) (0x004bdce0); if both pass, sets bResult = 1.
 * - Pushes bResult via CVirtualMachine::StackPushInteger (0x00694940), returning 0 on success or -99 (0xffffff9d) on failure.
 * 
 * Compiler Codegen Notes:
 * - Routing both g_pApp->m_pGameSession lookups through an inline GetGameSession() accessor with nested if (pTarget != 0) / if (pTarget->IsInvalidOrDead() == 0) guards reproduces MSVC 7.1's exact EBP/EDI/ESI/EBX coloring, spilled bResult slot [esp+0x0], and branchless neg/sbb/and 0x63/add -0x63 return sequence.
 */

struct CObjectID {
    uint32_t m_nID;
};

struct CFactionInfo {
    unsigned char m_pad00[0x8];
    int m_nFactionId; // +0x8
};

struct CNWSObject {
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
    virtual int IsInvalidOrDead();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual CFactionInfo* GetFactionInfo();

    int GetAlertState();
    int CanSeeObject(CNWSObject* pOther);
};

struct CFactionManager {
    bool IsFactionFriendly(int nFactionA, int nFactionB);
};

struct CGameRules {
    unsigned char m_pad00[0x4];
    CFactionManager m_factionManager; // +0x4
};

struct CVirtualMachine {
    int StackPopObject(uint32_t* pOutObjectID);
    int StackPushInteger(int nValue);
};

struct CGameSession {
    CNWSObject* GetObjectByID(const CObjectID& rID);
    CNWSObject* GetPlayerCreature();
};

struct CGameApplication {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
    CGameSession* m_pGameSession;       // +0xa0

    CGameSession* GetGameSession() { return m_pGameSession; }
};

extern CGameApplication* g_pApp;
extern CGameRules* g_pRules;

struct CNWVirtualMachineCommands {
    int ExecuteCommandGetIsEnemyVisible(int nCommandId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandGetIsEnemyVisible(int nCommandId, int nNumParams)
{
    int bResult = 0;
    uint32_t nObjectId;
    CVirtualMachine* pVM = g_pApp->m_pVirtualMachine;
    if (!pVM->StackPopObject(&nObjectId)) {
        return -100;
    }

    CObjectID cObjectId;
    cObjectId.m_nID = nObjectId;
    CNWSObject* pTarget = g_pApp->GetGameSession()->GetObjectByID(cObjectId);
    if (pTarget != 0) {
        if (pTarget->IsInvalidOrDead() == 0) {
            CNWSObject* pPlayer = g_pApp->GetGameSession()->GetPlayerCreature();
            if (pPlayer != 0 && pPlayer->GetAlertState() <= 0) {
                int nPlayerFaction = pPlayer->GetFactionInfo()->m_nFactionId;
                int nTargetFaction = pTarget->GetFactionInfo()->m_nFactionId;
                if (!g_pRules->m_factionManager.IsFactionFriendly(nTargetFaction, nPlayerFaction)) {
                    if (pTarget->CanSeeObject(pPlayer) != 0) {
                        bResult = 1;
                    }
                }
            }
        }
    }

    if (!pVM->StackPushInteger(bResult)) {
        return -99;
    }
    return 0;
}
