// Function: je_game_0048a640
// Address:  0x0048a640 (208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:50:18.061Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048a640
/*
 * Notes:
 * CNWScriptCommandHandler::ExecuteSetCombatStyle implements a NWScript engine command that changes a creature's active combat style and updates its animation blend and combat visuals. It pops three parameters from g_pGameApp->m_pScriptVM (+0x9c): an object ID (StackPopObject), an integer style index nStyle (StackPopInteger), and an integer flag bForce (StackPopInteger), returning -100 (VM error code 0xffffff9c) immediately if any stack pop fails.
 * 
 * If nStyle >= 0, it resolves nObjId via g_pGameApp->GetWorld()->GetObjectById(SObjectId(nObjId)). When a valid CGameObject is returned, it checks virtual slot 10 (AsCreature() at vtable +0x28); if non-null, it updates CCreatureExtra::m_nCombatStyle (+0x12e8) via an inline setter. It then invokes virtual slot 65 (SetCombatStyle(nStyle, bForce) at vtable +0x104), triggers m_AnimBlend.SetBlendState(8, 1.0f, 0, 0, 0) on the embedded animation blender at +0x528, and calls RefreshCombatVisuals(). It always returns 0 on valid stack pops. Splitting the three pop guards keeps the -100 epilogue inline, GetWorld() aligns edx/eax, and the inline setter reproduces the pre-call edi load of nStyle.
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

struct CCreatureExtra {
    unsigned char m_pad00[0x12e8];
    int m_nCombatStyle;
    void SetStyleField(int nVal) { m_nCombatStyle = nVal; }
};

class CAnimationBlend {
public:
    void SetBlendState(int nMode, float fWeight, int nArg3, int nArg4, int nArg5);
};

class CGameObject {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9();
    virtual CCreatureExtra* AsCreature();
    virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18();
    virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22();
    virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26();
    virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30();
    virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38();
    virtual void V39(); virtual void V40(); virtual void V41(); virtual void V42();
    virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46();
    virtual void V47(); virtual void V48(); virtual void V49(); virtual void V50();
    virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58();
    virtual void V59(); virtual void V60(); virtual void V61(); virtual void V62();
    virtual void V63(); virtual void V64();
    virtual void SetCombatStyle(int nStyle, int bForce);

    unsigned char m_pad04[0x524];
    CAnimationBlend m_AnimBlend;

    void RefreshCombatVisuals();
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
    int ExecuteSetCombatStyle(int nCommandId, int nNumParams);
};

int CNWScriptCommandHandler::ExecuteSetCombatStyle(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pGameApp->m_pScriptVM;
    int nObjId;
    int nStyle;
    int bForce;

    if (!pVM->StackPopObject(&nObjId)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nStyle)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&bForce)) {
        return -100;
    }

    if (nStyle >= 0) {
        CGameObject* pObj = g_pGameApp->GetWorld()->GetObjectById(SObjectId(nObjId));
        if (pObj) {
            if (pObj->AsCreature()) {
                pObj->AsCreature()->SetStyleField(nStyle);
            }
            pObj->SetCombatStyle(nStyle, bForce);
            pObj->m_AnimBlend.SetBlendState(8, 1.0f, 0, 0, 0);
            pObj->RefreshCombatVisuals();
        }
    }

    return 0;
}
