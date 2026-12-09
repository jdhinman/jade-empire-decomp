// Function: je_game_004954b0
// Address:  0x004954b0 (211 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:10:37.274Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004954b0
/*
 * Notes:
 * CNWScriptCommandHandler::ExecuteSetCreatureImmobilized implements a NWScript engine command that updates an NPC creature's immobilization flag (+0x64c) and clears its active combat/movement action.
 * 
 * It pops an object ID (StackPopObject) and an integer flag nFlag (initialized to 0, StackPopInteger) from g_pGameApp->m_pScriptVM (+0x9c), returning -100 (0xffffff9c) immediately if either stack pop fails. It resolves nObjId via g_pGameApp->GetWorld()->GetObjectById(SObjectId(nObjId)) and checks that the object is a non-player creature (virtual slot 6 AsCreature() at +0x18 returns non-null and virtual slot 10 AsPlayer() at +0x28 returns null). When satisfied, it writes (unsigned char)nFlag to AsCreature()->m_bImmobilized (+0x64c), invokes m_pController->ClearTargetAction(nObjId, 0, 0) (+0x620, passing two SObjectId arguments by value via SObjectId's non-trivial copy constructor), and calls m_pController->CancelCurrentAction(). Always returns 0 on valid stack pops.
 */

struct SObjectId {
    int m_nId;
    SObjectId() {}
    SObjectId(int nId) { m_nId = nId; }
    SObjectId(const SObjectId& rhs) { m_nId = rhs.m_nId; }
};

class CVirtualMachine {
public:
    int StackPopObject(int* pObjId);
    int StackPopInteger(int* pValue);
};

class CActionController {
public:
    void ClearTargetAction(SObjectId selfId, SObjectId targetId, int nFlags);
    void CancelCurrentAction();
};

struct CCreatureData {
    unsigned char m_pad00[0x620];
    CActionController* m_pController;
    unsigned char m_pad624[0x28];
    int m_bImmobilized;
};

class CGameObject {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5();
    virtual CCreatureData* AsCreature();
    virtual void V7(); virtual void V8(); virtual void V9();
    virtual void* AsPlayer();
};

class CGameWorld {
public:
    CGameObject* GetObjectById(const SObjectId& id);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pScriptVM;
    CGameWorld* m_pWorld;
    CGameWorld* GetWorld() { return m_pWorld; }
};

extern CGameApp* g_pGameApp;

class CNWScriptCommandHandler {
public:
    int ExecuteSetCreatureImmobilized(int nCommandId, int nNumParams);
};

int CNWScriptCommandHandler::ExecuteSetCreatureImmobilized(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pGameApp->m_pScriptVM;
    int nFlag = 0;
    int nObjId;

    if (!pVM->StackPopObject(&nObjId)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nFlag)) {
        return -100;
    }

    CGameObject* pObj = g_pGameApp->GetWorld()->GetObjectById(SObjectId(nObjId));
    if (pObj && pObj->AsCreature() && !pObj->AsPlayer()) {
        pObj->AsCreature()->m_bImmobilized = (unsigned char)nFlag;
        pObj->AsCreature()->m_pController->ClearTargetAction(nObjId, 0, 0);
        pObj->AsCreature()->m_pController->CancelCurrentAction();
    }

    return 0;
}
