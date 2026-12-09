// Function: je_game_0048fb70
// Address:  0x0048fb70 (209 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:14:19.458Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048fb70
/*
 * Notes:
 * CNWScriptCommandHandler::ExecuteModifyActorSkill handles BioWare NWScript actor skill query/update commands (including command ID 0x17b) inside the Aurora script command dispatcher. It retrieves the global virtual machine pointer at g_pGameApp+0x9c and pops three script parameters in sequence: an object identifier via CVirtualMachine::StackPopObject, a skill/style identifier integer, and an integer parameter via CVirtualMachine::StackPopInteger. If any parameter pop fails, the handler returns the standard NWScript stack-underflow error code -100 (0xffffff9c).
 * 
 * Next, it wraps the object ID in an SObjectId temporary and looks up the target entity through g_pGameApp->GetWorld()->GetObjectById (m_pWorld at +0xa0). If the object exists and its virtual AsActor() cast (vtable slot 16, offset +0x40) succeeds, it calls AsActor() again and chains into virtual GetSkillList() (vtable slot 30, offset +0x78, zero arguments) followed by CSkillList::FindSkill((unsigned short)nSkillId, &nOutIndex). When FindSkill succeeds and nCommandId equals 0x17b, it fetches panel 0x30 from g_pGameApp->m_pGui (+0xb4) via CGuiManager::GetPanel(0x30) and invokes CGuiPanel::RefreshSkillPanel(). Otherwise it performs no UI refresh and returns 0.
 * 
 * MSVC 7.1 allocates a 0x10-byte stack frame and reuses the dead SObjectId temporary slot at [esp+0x8] for the inner-scope nOutIndex output variable. Because GetSkillList() takes zero arguments and FindSkill() takes two, the compiler pushes &nOutIndex and nSkillId before invoking the virtual GetSkillList() receiver and forwarding its return value in ecx to FindSkill().
 */

struct SObjectId {
    int m_nId;
    SObjectId() {}
    SObjectId(int nId) : m_nId(nId) {}
};

class CVirtualMachine {
public:
    int StackPopObject(int* pObjId);
    int StackPopInteger(int* pValue);
};

class CSkillList {
public:
    int FindSkill(unsigned short nSkillId, int* pOutIndex);
};

class CActorStats {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29();
    virtual CSkillList* GetSkillList();
};

class CGameObject {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual CActorStats* AsActor();
};

class CGameWorld {
public:
    CGameObject* GetObjectById(const SObjectId& id);
};

class CGuiPanel {
public:
    void RefreshSkillPanel();
};

class CGuiManager {
public:
    CGuiPanel* GetPanel(int nPanelId);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pScriptVM;
    CGameWorld* m_pWorld;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGui;

    CGameWorld* GetWorld() { return m_pWorld; }
};

extern CGameApp* g_pGameApp;

class CNWScriptCommandHandler {
public:
    int ExecuteModifyActorSkill(int nCommandId, int nNumParams);
};

int CNWScriptCommandHandler::ExecuteModifyActorSkill(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pGameApp->m_pScriptVM;
    int nObjId;
    int nSkillId;
    int nDelta;

    if (!pVM->StackPopObject(&nObjId) ||
        !pVM->StackPopInteger(&nSkillId) ||
        !pVM->StackPopInteger(&nDelta)) {
        return -100;
    }

    CGameObject* pObj = g_pGameApp->GetWorld()->GetObjectById(SObjectId(nObjId));
    if (pObj && pObj->AsActor()) {
        int nOutIndex;
        if (pObj->AsActor()->GetSkillList()->FindSkill((unsigned short)nSkillId, &nOutIndex) && nCommandId == 0x17b) {
            g_pGameApp->m_pGui->GetPanel(0x30)->RefreshSkillPanel();
        }
    }

    return 0;
}
