// Function: je_game_00508a20
// Address:  0x00508a20 (245 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:09:06.577Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00508a20
/*
 * Notes:
 * CEffectHandler::OnApply (0x00508a20, 245 bytes) is a __thiscall effect application handler (ret 0x8) taking a target CGameObject* and a CEffect*. If pObj is non-null, its virtual AsCreature() cast at vtable +0x18 succeeds, and pEff is non-null, it reads the 2DA row index from pEff->m_nRowD8 (+0xd8), constructs a block-scoped 12-byte CExoString column name (EH state 0), and reads an integer flag from 2DA table 0x34 via g_p2DARoot->m_pMgr->Get2DA(0x34)->GetINTEntry(nRow, sCol, &nVal). When nVal > 0 and the creature does not already have state 9 (HasState(9) at 0x004b81f0 returns 0), it calls ResetState() (0x004c91c0) and invokes the creature virtual method at vtable +0xb0 with argument 0. All paths return the global effect status integer g_nEffectResult. Modders editing 2DA table 0x34 can toggle this creature state reset per effect row via that integer column.
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString(const char* szVal);
    ~CExoString();
};

struct C2DA {
    void GetINTEntry(int32_t nRow, const CExoString& sCol, int32_t* pOut);
};

struct C2DAMgr {
    C2DA* Get2DA(int32_t nIndex);
};

struct C2DARoot {
    C2DAMgr* m_pMgr;
};

extern C2DARoot* g_p2DARoot;
extern int32_t g_nEffectResult;

struct CCreature {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void VFuncB0(int32_t nArg);

    int32_t HasState(int32_t nState);
    void ResetState();
};

struct CGameObject {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual CCreature* AsCreature();
};

struct CEffect {
    char m_pad0[0xd8];
    int32_t m_nRowD8;
};

struct CEffectHandler {
    int32_t OnApply(CGameObject* pObj, CEffect* pEff);
};

int32_t CEffectHandler::OnApply(CGameObject* pObj, CEffect* pEff) {
    if (pObj != 0 && pObj->AsCreature() != 0) {
        if (pEff != 0) {
            CCreature* pCreature = pObj->AsCreature();
            int32_t nRow = pEff->m_nRowD8;
            int32_t nVal = 0;
            {
                CExoString sCol("col");
                C2DAMgr* pMgr = g_p2DARoot->m_pMgr;
                pMgr->Get2DA(0x34)->GetINTEntry(nRow, sCol, &nVal);
            }
            if (nVal > 0 && !pCreature->HasState(9)) {
                pCreature->ResetState();
                pCreature->VFuncB0(0);
            }
        }
    }
    return g_nEffectResult;
}
